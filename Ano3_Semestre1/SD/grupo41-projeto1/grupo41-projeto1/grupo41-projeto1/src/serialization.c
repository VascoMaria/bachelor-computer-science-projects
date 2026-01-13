/* Bruno Raimundo 56322
*  Vasco Maria 56374
*  Diogo Chambel
*  Grupo 41
*/
#ifndef _SERIALIZATION_H
#define _SERIALIZATION_H

#include "data.h"
#include "entry.h"
#include "tree.h"

/* Serializa todas as keys presentes no array de strings keys
 * para o buffer keys_buf que será alocado dentro da função.
 * O array de keys a passar em argumento pode ser obtido através 
 * da função tree_get_keys. Para além disso, retorna o tamanho do
 * buffer alocado ou -1 em caso de erro.
 */
int keyArray_to_buffer(char **keys, char **keys_buf){



    int array_key_size = htonl(sizeof(*keys));
    int buffer_size = sizeof(int) + array_key_size;
    *keys_buf = malloc(buffer_size);
    if (keys_buf == NULL){
        return (-1);
    }

    memcpy(*keys_buf, &buffer_size, sizeof(int));
    memcpy(*keys_buf + sizeof(int), *keys, sizeof(*keys));

    return buffer_size;
};

/* De-serializa a mensagem contida em keys_buf, com tamanho
 * keys_buf_size, colocando-a e retornando-a num array char**,
 * cujo espaco em memória deve ser reservado. Devolve NULL
 * em caso de erro.
 */
char** buffer_to_keyArray(char *keys_buf, int keys_buf_size){

    char** array_keys = malloc(sizeof(char**));
    if (array_keys == NULL){
        return NULL;
    }

    char* array_keys = malloc (keys_buf_size);
    if (*array_keys == NULL){
        return NULL;
    }

    memcpy(*array_keys , *keys_buf + sizeof(int), keys_buf_size);

    return array_keys;
};

#endif