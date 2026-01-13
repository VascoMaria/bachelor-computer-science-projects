/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/
#ifndef _NETWORK_CLIENT_H
#define _NETWORK_CLIENT_H

#include "client_stub.h"
#include "sdmessage.pb-c.h"
#include "client_stub-private.h"
#include "message-private.h"

/* Esta função deve:
 * - Obter o endereço do servidor (struct sockaddr_in) a base da
 *   informação guardada na estrutura rtree;
 * - Estabelecer a ligação com o servidor;
 * - Guardar toda a informação necessária (e.g., descritor do socket)
 *   na estrutura rtree;
 * - Retornar 0 (OK) ou -1 (erro).
 */
int network_connect(struct rtree_t *rtree){
    
  rtree->socket_used = socket(AF_INET, SOCK_STREAM,0);
  if(rtree->socket_used < 0){
    perror(" Socket não foi criada.\n");
    return -1;
  }
  
  if(connect(rtree->socket_used, (struct sockaddr *) &(rtree->socket),sizeof(struct sockaddr)) < 0){
    perror("Erro ao conectar-se ao servidor\n");
    close(rtree->socket_used);
    return -1;
  }
  printf("Conexão estabilizada \n");

  return 0;
};

/* Esta função deve:
 * - Obter o descritor da ligação (socket) da estrutura rtree_t;
 * - Serializar a mensagem contida em msg;
 * - Enviar a mensagem serializada para o servidor;
 * - Esperar a resposta do servidor;
 * - De-serializar a mensagem de resposta;
 * - Retornar a mensagem de-serializada ou NULL em caso de erro.
 */
struct message_t *network_send_receive(struct rtree_t * rtree, struct message_t *msg){
   
  int tamanho = message_t__get_packed_size(&msg->message);
  int tamanho_network = htonl(tamanho);


  uint8_t *buf = malloc(tamanho);
  message_t__pack(&msg->message,buf);


  write(rtree->socket_used,&tamanho_network,sizeof(int));

  while (tamanho > 0) {
        int written =  write(rtree->socket_used, buf, tamanho);
        if (written < 0) 
        {
            printf("Erro ao escrever a mensagem\n");
            return NULL;
        }
        buf+= written;
        tamanho -= written;
    }
  
  int tamanho_recebido;
  read(rtree->socket_used,&tamanho_recebido,sizeof(int));
  tamanho_recebido = ntohl(tamanho_recebido);

  uint8_t str[tamanho_recebido];

  int read_byte = 0;
  int bit_count;

  while(read_byte < tamanho_recebido){
    bit_count = read(rtree->socket_used, str + read_byte, tamanho_recebido - read_byte);
    if(bit_count < 1){
      return NULL;
    }
    read_byte += bit_count;
  }

  str[tamanho_recebido] = '\0';

  MessageT *aux = message_t__unpack(NULL,tamanho_recebido, str);

  msg->message = *aux;
   
  if(msg->message.opcode != MESSAGE_T__OPCODE__OP_ERROR){ 
    return msg;
  }
  return NULL;
};

/* A função network_close() fecha a ligação estabelecida por
 * network_connect().
 */
int network_close(struct rtree_t * rtree){
   
   return close(rtree->socket_used);

};

#endif
