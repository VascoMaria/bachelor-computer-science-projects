/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/
#include "network_server.h"
#include "tree_skel.h"

int main(int argc, char* argv[]) {

    if (argc != 2)
    {
        printf("Erro: os argumentos devem ser ./tree_server <port>\n");
        return 1;
    }

    int servidor_socket = network_server_init(atoi(argv[1]));

    tree_skel_init();
    network_main_loop(servidor_socket);
    network_server_close();

}