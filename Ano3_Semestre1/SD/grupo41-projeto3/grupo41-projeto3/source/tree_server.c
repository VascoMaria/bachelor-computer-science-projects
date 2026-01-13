/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/
#include "network_server.h"
#include "tree_skel.h"
#include <pthread.h>

int main(int argc, char* argv[]) {

    if (argc != 3)
    {
        printf("Erro: os argumentos devem ser ./tree_server <port> <N>\n");
        return 1;
    }

    int servidor_socket = network_server_init(atoi(argv[1]));

    tree_skel_init(atoi(argv[2]));
    network_main_loop(servidor_socket);
    network_server_close();

}