/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/
#include "network_server.h"
#include "tree_skel.h"
#include "zookeeper-private.h"
#include <pthread.h>

int main(int argc, char* argv[]) {

    if (argc != 3)
    {
        printf("Erro: os argumentos devem ser ./tree_server <port> <ip>:<port>\n");
        return 1;
    }


    int servidor_socket = network_server_init(atoi(argv[1]));

    if (servidor_socket == -1){
        perror("Erro ao iniciar o servidor\n");
    }

    if (zookeeper_conection_start(argv[2], argv[1]) == -1){
        perror("Erro ao iniciar o zookeper\n");
    }
    
    if (tree_skel_init(1) == -1){
        perror("Erro ao iniciar o zookeper\n");
    }

    if (network_main_loop(servidor_socket) == -1){
        perror("Erro ao iniciar o zookeper\n");
    }
    
    network_server_close();

}