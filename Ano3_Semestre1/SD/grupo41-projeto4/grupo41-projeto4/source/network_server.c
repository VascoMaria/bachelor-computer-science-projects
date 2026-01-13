/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/
#include "tree_skel.h"
#include "message-private.h"
#include "network_server.h"
#include "sdmessage.pb-c.h"
#include "client_stub.h"
#include "client_stub-private.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "inet.h"
#include <pthread.h>
#include <poll.h>
#include "ifaddrs.h"

#define NFDS 2 // numero de sockets (uma para o listening)
#define TIMEOUT 0 // tempo em milisegundos

/* Função para preparar uma socket de receção de pedidos de ligação
 * num determinado porto.
 * Retornar descritor do socket (OK) ou -1 (erro).
 */

struct sockaddr_in server;

int sockfd;
int connsockfd;

int network_server_init(short port){

    
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        printf("Erro ao criar socket server\n");
        return -1;
    }

    int sp = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR,&sp,sizeof(int));

    struct ifaddrs ** ifaddrs = malloc(sizeof(struct ifaddrs));
    if (getifaddrs(ifaddrs)){
      printf("Failed to get the address\n");
      free(ifaddrs);
      return -1;
    }
    memcpy(&(server), ifaddrs[0]->ifa_addr,  sizeof(struct sockaddr_in));
    printf("----------------\n");

    server.sin_port = htons(port);

    if ((bind(sockfd, (struct sockaddr *) &server, sizeof(server))) < 0){
        perror("Erro ao fazer bind");
        close(sockfd);
        return -1;
    };

    if (listen(sockfd, 0) < 0){
        perror("Erro ao executar listen");
        close(sockfd);
        return -1;
    };

    printf("Servidor ativo\n");
    
    return sockfd;
};

/* Esta função deve:
 * - Aceitar uma conexão de um cliente;
 * - Receber uma mensagem usando a função network_receive;
 * - Entregar a mensagem de-serializada ao skeleton para ser processada;
 * - Esperar a resposta do skeleton;
 * - Enviar a resposta ao cliente usando a função network_send.
 */
int network_main_loop(int listening_socket){

    printf("Servidor a espera de cliente\n");
    
    struct pollfd* conexoes = malloc(sizeof(struct pollfd) * NFDS);

    if (conexoes == NULL){
        perror("criacao do conexoes\n");
        return -1;
    }

    memset(conexoes, 0, NFDS * sizeof(struct pollfd));

    conexoes[0].fd = listening_socket;
    conexoes[0].events = POLLIN;

    int nfds = 1; //numero de file descriptors inicial

    

    while ((poll(conexoes, nfds, TIMEOUT)>=0)){
        if((nfds < NFDS)&&(conexoes[0].revents & POLLIN)){
            socklen_t size_client = sizeof(struct sockaddr);
            struct sockaddr* client = malloc(size_client);

            if (client == NULL)
            {
                perror("Erro ao criar socket client\n");
            }

            if ((conexoes[nfds].fd = accept(listening_socket, client, &size_client)) != -1){   
                conexoes[nfds].events = POLLIN; // vamos querer esperar dados nesta socket
                printf("Cliente %d conectado\n",nfds);
                nfds++;
            
            }

           
            // Limpa o array para novas conexoes
        }
        for (int i = 1; i < nfds; i++)
        {
            if (conexoes[i].revents & POLLIN)
            {

                struct message_t *msg = network_receive(conexoes[i].fd);
                if (msg == NULL)
                {
                    printf("Cliente desconectado\n");
                    close(conexoes[i].fd);
                    conexoes[i].fd = -1;
                }
                else
                {
                    msg->message.value = (ProtobufCBinaryData *)malloc(sizeof(ProtobufCBinaryData));
                    if (msg->message.value == NULL)
                    {
                        printf("Cliente desconectado\n");
                        close(conexoes[i].fd);
                    }
                    else
                    {
                        invoke(msg);
                        int envio;

                        if ((envio = network_send(conexoes[i].fd, msg)) == -1)
                        {
                            printf("Erro ao enviar a mensagem ao cliente\n");
                            close(conexoes[i].fd);
                            return -1;
                        }
                    }
                }
            }

            if (conexoes[i].revents & POLLHUP)
            {
                close(conexoes[i].fd);
                for (int j = i; j < nfds - 1; i++){
                    conexoes[j].fd = conexoes[j + 1].fd;
                    conexoes[j].events = conexoes[j + 1].events;
                    conexoes[j].revents = conexoes[j + 1].revents;
                }
                nfds--;
                conexoes[nfds].fd = 0;
                conexoes[nfds].events = 0;
                conexoes[nfds].revents = 0;
                i--;
            }
        }
    }
    close(conexoes[0].fd);

    return 0;
};

/* Esta função deve:
 * - Ler os bytes da rede, a partir do client_socket indicado;
 * - De-serializar estes bytes e construir a mensagem com o pedido,
 *   reservando a memória necessária para a estrutura message_t.
 */
struct message_t *network_receive(int client_socket){
    struct message_t* msg = create_message();

    if (msg == NULL)
    {
        return NULL;
    }

    int len;
    if (read(client_socket, &len, sizeof(int)) == 0)
    {
        printf("Nada para ler\n");
        return NULL;
    }

    len = ntohl(len);
    uint8_t conteudo[len];
    int readed = 0;
    int bytes_count;

    while (readed < len)
    {
        bytes_count = read(client_socket, conteudo + readed, len - readed);
        if (bytes_count < 1)
        {
            printf("Erro ao ler a mensagem do cliente\n");
            return NULL;
        } 
        readed+= bytes_count;
    }

    conteudo[len] = '\0';

    struct _MessageT* unpacked = message_t__unpack(NULL,len,conteudo);

    msg->message = *unpacked;

    return msg;
};

/* Esta função deve:
 * - Serializar a mensagem de resposta contida em msg;
 * - Libertar a memória ocupada por esta mensagem;
 * - Enviar a mensagem serializada, através do client_socket.
 */
int network_send(int client_socket, struct message_t *msg){

    int len = message_t__get_packed_size(&msg->message);
    int len_conv = htonl(len);

    uint8_t* conteudo = malloc(len);
    message_t__pack(&msg->message, conteudo);

    write(client_socket, &len_conv, sizeof(int));

    while (len > 0) {
        int written =  write(client_socket, conteudo, len);
        if (written < 0) 
        {
            printf("Erro ao escrever a mensagem\n");
            return -1;
        }
        conteudo+= written;
        len -= written;
    }

    return 0;
};

/* A função network_server_close() liberta os recursos alocados por
 * network_server_init().
 */
int network_server_close(){

    tree_skel_destroy();

    close(sockfd);
    return 0;
};