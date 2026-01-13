/* Bruno Raimundo 56322
*  Vasco Maria 56374
*  Diogo Chambel
*  Grupo 41
*/
#include "data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Esta estrutura define o par {chave, valor} para a árvore
 */
struct entry_t {
	char *key;	/* string, cadeia de caracteres terminada por '\0' */
	struct data_t *value; /* Bloco de dados */
};

/* Função que cria uma entry, reservando a memória necessária para a
 * estrutura e inicializando os campos key e value, respetivamente, com a
 * string e o bloco de dados passados como parâmetros, sem reservar
 * memória para estes campos.
 
 */
struct entry_t *entry_create(char *key, struct data_t *data){
    struct entry_t * newentrada = (struct entry_t *) malloc(sizeof(struct entry_t));
    if (newentrada == NULL)
        return NULL;
    newentrada->key=key;
    newentrada->value=data;
    return newentrada;
};

/* Função que elimina uma entry, libertando a memória por ela ocupada
 */
void entry_destroy(struct entry_t *entry){
    if (entry != NULL){
        if(entry->key != NULL ){
            free(entry->key);
        }
        if(entry->value != NULL){
            data_destroy(entry->value);
        }
        free(entry);
    }
};

/* Função que duplica uma entry, reservando a memória necessária para a
 * nova estrutura.
 */
struct entry_t *entry_dup(struct entry_t *entry){
    char* n_key = malloc(strlen(entry->key)+1);

    if (n_key == NULL){
        return NULL;
    }

    strcpy(n_key, entry->key);

    struct data_t* n_data = data_dup(entry->value);

    if (n_data == NULL){
        return NULL;
    }
    return entry_create(n_key, n_data);
};

/* Função que substitui o conteúdo de uma entrada entry_t.
*  Deve assegurar que destroi o conteúdo antigo da mesma.
*/
void entry_replace(struct entry_t *entry, char *new_key, struct data_t *new_value){

    if (entry != NULL || entry->value != NULL || entry-> key != NULL){
    data_destroy(entry->value);
    free(entry->key);
    entry->value=new_value;
    entry->key=new_key;
    }
};

/* Função que compara duas entradas e retorna a ordem das mesmas.
*  Ordem das entradas é definida pela ordem das suas chaves.
*  A função devolve 0 se forem iguais, -1 se entry1<entry2, e 1 caso contrário.
*/
int entry_compare(struct entry_t *entry1, struct entry_t *entry2){
    int result = strcmp(entry1->key,entry2->key);

    
    if(result > 0){
        return 1;
    }

    else if(result < 0){
        return -1;
    }
    
    else{
        return 0;
    }

};
