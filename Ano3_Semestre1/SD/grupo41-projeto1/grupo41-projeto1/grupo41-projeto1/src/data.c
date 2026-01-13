/* Bruno Raimundo 56322
*  Vasco Maria 56374
*  Diogo Chambel
*  Grupo 41
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/* Estrutura que define os dados.
 */
struct data_t {
	int datasize; /* Tamanho do bloco de dados */
	void *data;   /* Conteúdo arbitrário */
};

/* Função que cria um novo elemento de dados data_t, reservando a memória
 * necessária para armazenar os dados, especificada pelo parâmetro size 
 */
struct data_t *data_create(int size){
    struct data_t *ndata;

    ndata = (struct data_t*) malloc (sizeof(struct data_t));
    if (ndata == NULL)
        return NULL;
    if (size > 0){
        ndata->datasize = size;
    }else {    
        free(ndata);
        return NULL;
    }

 
    ndata-> data = malloc (size);
    if(ndata->data == NULL){
        free(ndata);
        return NULL;
    }
    return ndata;
};

/* Função que cria um novo elemento de dados data_t, inicializando o campo
 * data com o valor passado no parâmetro data, sem necessidade de reservar
 * memória para os dados.
 */
struct data_t *data_create2(int size, void *data){
    struct data_t *ndata;
    
    ndata = (struct data_t*) malloc (sizeof(struct data_t));
    if (ndata == NULL)
        return NULL;

    if (size > 0){
        ndata->datasize = size;
    }else {
        free(ndata);
        return NULL;
    }
    
    if(data == NULL){
        free(ndata);
        return NULL;
    }
    ndata->data= data;
    return ndata;
};
/* Função que elimina um bloco de dados, apontado pelo parâmetro data,
 * libertando toda a memória por ele ocupada.
 */
void data_destroy(struct data_t *data){
    if (data != NULL){
        if (data->data != NULL){
            free(data->data);
        }
        free(data);
    }
};

/* Função que duplica uma estrutura data_t, reservando toda a memória
 * necessária para a nova estrutura, inclusivamente dados.
 */
struct data_t *data_dup(struct data_t *data){
    if (data == NULL){
        return NULL;
    }
    if (data->datasize < 0 || data->data == NULL){
        return NULL;
    }
    void* ndata = malloc (data->datasize);
    if (ndata == NULL){
        return NULL;
    }
    memcpy (ndata, data->data, data->datasize);
    return data_create2 (data->datasize, ndata);
};

/* Função que substitui o conteúdo de um elemento de dados data_t.
*  Deve assegurar que destroi o conteúdo antigo do mesmo.
*/
void data_replace(struct data_t *data, int new_size, void *new_data){
    if (data != NULL || data -> datasize > 0 || data -> data != NULL){
        free(data->data);
        data->datasize=new_size;
        data->data=new_data;
    }
};