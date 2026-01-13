/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entry.h"
#include "data.h"
#include "client_stub-private.h"
#include "client_stub.h"

int main(int argc, char* argv[]) {

    printf("===BEM VINDO===\n");
    
    if (argc != 2){
        printf("Uso: ./client <porto_servidor>\n");
        return -1;
    }

    struct rtree_t* tree = malloc (sizeof(struct rtree_t));
    if (tree == NULL)
    {
        perror("Erro ao criar tree\n");
        return -1;
    }

    zookeeper_conection_start((char *)argv[1], tree);

    if (tree->head != NULL)
    {
        printf ("--------------39\n");
        int exit = 0;
        while (exit != 1){
            char* command;
            printf("\n=======================\n");
            printf("escolha o comando:\n");
            printf(" - put <key> <data>\n");
            printf(" - get <key>\n");
            printf(" - del <key>\n");
            printf(" - size\n");
            printf(" - height\n");
            printf(" - getkeys\n");
            printf(" - getvalues\n");
            printf(" - verify <op_n>\n");
            printf(" - quit\n");
            printf("\n=======================\n");
            char request[256];
            fgets(request, sizeof(request), stdin);
            command = strtok(request, " \n");
            if (strcmp(command, "put") == 0)
            {
                char* key_input = strtok(NULL, " ");
                void* data_input = strtok(NULL, " ");
                void *data_temp = strtok(data_input,"\n");
                char *data_ = malloc(strlen(data_temp)+1);
                strcpy(data_,data_input);

                struct data_t* data = data_create2(strlen(data_) +1, data_);
                if (data == NULL)
                {
                    printf("Erro ao inicializar data\n");
                }
                struct entry_t* entry = entry_create(key_input, data);
                if (entry == NULL)
                {
                    printf("Erro ao incializar entry\n");
                }
                int result = rtree_put(tree->head, entry);
                if (result == -1)
                {
                    printf("Erro ao adicionar/substituir um elemento a tree\n");
                }
                else
                {
                    printf("Elemento adicionado com sucesso");
                } 


                printf("\n=======================\n");
            }
            else if (strcmp(command, "get") == 0)
            {
                char* key_input = strtok(NULL, " \n");
                struct data_t* data = rtree_get(tree->tail, key_input);
                if (data == NULL)
                {
                    printf("Erro ao obter um elemento da tree");
                }
                else 
                {
                    printf("Elemento obtido com sucesso: %s\n", (char*) data->data); 
                }
                printf("\n=======================\n");
            }
            else if (strcmp(command, "del") == 0)
            {
                char* key_input = strtok(NULL, " \n");
                char* key = malloc(strlen(key_input) + 1);
                strcpy (key, key_input);
                rtree_del(tree->head, key);
                free(key);
                printf("=======================\n");
            } 
            else if (strcmp(command, "size") == 0)
            {
                int size = rtree_size(tree->tail);
                if (size < 0){
                    printf("Erro, o tamanho da tree encontra-se indisponível\n");
                } else {
                    printf("Tamanho da tree: %d\n", size);
                }
                printf("=======================\n");

            }
            else if (strcmp(command, "height") == 0)
            {
                int height = rtree_height(tree->tail);
                if (height < 0)
                {
                    printf("Erro, a altura da tree encontra-se indisponível\n");
                }
                else 
                {
                    printf("Altura da tree: %d\n", height);
                }

                printf("=======================\n");
            }
            else if (strcmp(command, "getkeys") == 0)
            {
                char** keys = rtree_get_keys(tree->tail);
                if (keys != NULL)
                {
                    for (int i = 0; keys[i] != NULL; i++)
                    {
                        printf("%s\n", keys[i]);
                    }
                }
                else 
                {
                    printf("Erro ao obter o array com as keys\n");
                }
                printf("=======================\n");
            }
            else if (strcmp(command, "getvalues") == 0)
            {
                void** values = rtree_get_values(tree->tail);
                if (values != NULL)
                {
                    for (int i = 0; values[i] != NULL; i++)
                    {
                        printf("%s \n", (char*) (values[i]));
                    }
                }
                else 
                {
                    printf("Erro ao obter o array com os valores\n");
                }
                printf("=======================\n");
            }
            else if (strcmp(command, "verify") == 0)
            {
                int op_n = atoi(strtok(NULL, " \n"));
                if(rtree_verify(tree->tail, op_n)== 0){
                    printf("Verifica-se\n");
                }
                printf("=======================\n");
            }
            else if (strcmp(command, "quit") == 0)
            {
                int result = rtree_disconnect(tree);
                if (result == -1)
                {
                    printf("Erro desconectar com o servidor\n");
                } else 
                {
                    exit = 1;
                }
                printf("=======================\n");
            }
            else 
            {
                printf("Comando não reconhecido\n");
            }

        }
        return 0;
    }

    return -1;
};