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

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = htonl(INADDR_ANY);

    printf("Servidor ativo\n");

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

    printf("Servidor a espera de clinete\n");

    struct sockaddr_in client;
    socklen_t size_client;

    while ((connsockfd = accept(listening_socket,(struct sockaddr *) &client, &size_client)) != -1)
    {
        printf("Cliente conectado\n");
        int desconectado = 0;

        while(desconectado != 1)
        {

            struct message_t* msg = network_receive(connsockfd);
            if (msg == NULL)
            {
                printf("Cliente desconectado\n");
                close(connsockfd);
                desconectado = 1;
                continue;
            }
            invoke(msg);

            int envio;

            if ((envio = network_send(connsockfd, msg)) == -1)
            {
                printf("Erro ao enviar a mensagem ao cliente\n");
                close(connsockfd);
                return -1;
            }
        }

    }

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