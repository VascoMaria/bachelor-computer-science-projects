/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/
#include "sdmessage.pb-c.h"
#include "message-private.h"
#include "tree.h"
#include "tree_skel.h"

struct tree_t* tree;

/* Inicia o skeleton da árvore.
 * O main() do servidor deve chamar esta função antes de poder usar a
 * função invoke(). 
 * Retorna 0 (OK) ou -1 (erro, por exemplo OUT OF MEMORY)
 */
int tree_skel_init()
{
    tree = tree_create();

    if(tree == NULL){
        return -1;
    }
    return 0;
};

/* Liberta toda a memória e recursos alocados pela função tree_skel_init.
 */
void tree_skel_destroy()
{
     tree_destroy(tree);
};

/* Executa uma operação na árvore (indicada pelo opcode contido em msg)
 * e utiliza a mesma estrutura message_t para devolver o resultado.
 * Retorna 0 (OK) ou -1 (erro, por exemplo, árvore nao incializada)
*/
int invoke(struct message_t* msg)
{
    MessageT__Opcode code = msg->message.opcode;

    int size;
    char* key;
    void* data_;
    struct data_t* data;
    switch(code)
    {

        case MESSAGE_T__OPCODE__OP_PUT:

        size = msg->message.entry->data->datasize;
        key = msg->message.entry->key;
        data_ = msg->message.entry->data->data;

        data = data_create2(size, data_);

        if (tree_put(tree, key, data) == -1)
        {
            msg->message.opcode = MESSAGE_T__OPCODE__OP_ERROR;
            msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
            return -1;
        }

        msg->message.opcode = MESSAGE_T__OPCODE__OP_PUT + 1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;

        printf("servidor -- Elemento adicionado\n");
        
        return 0;
        break;

        case MESSAGE_T__OPCODE__OP_GET:

        data = tree_get(tree, msg->message.entry->key);
        if (data == NULL)
        {
            printf("entrou\n");
            msg->message.opcode = MESSAGE_T__OPCODE__OP_ERROR;
            msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;

            msg->message.entry->data->data = NULL;
            msg->message.entry->data->datasize = 0;
            return -1;
        }

        msg->message.opcode = MESSAGE_T__OPCODE__OP_GET + 1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_VALUE;

        msg->message.entry->data->data = data->data;
        msg->message.entry->data->datasize = data->datasize;

        printf("servidor -- Elemento entregue\n");

        return 0;

        break;

        case MESSAGE_T__OPCODE__OP_DEL:

        if (tree_del(tree, msg->message.entry->key))
        {
            msg->message.opcode = MESSAGE_T__OPCODE__OP_ERROR;
            msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
            return -1;
        }

        msg->message.opcode = MESSAGE_T__OPCODE__OP_DEL + 1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;

        return 0;

        break;

        case MESSAGE_T__OPCODE__OP_SIZE:

        size = tree_size(tree);
        msg->message.opcode = MESSAGE_T__OPCODE__OP_SIZE +1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
        msg->message.size = size;

        return 0;

        break;

        case MESSAGE_T__OPCODE__OP_HEIGHT:

        msg->message.size = tree_height(tree);
        msg->message.opcode = MESSAGE_T__OPCODE__OP_HEIGHT + 1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_RESULT;

        return 0;
    
        break;

        case MESSAGE_T__OPCODE__OP_GETKEYS:

        if(tree_get_keys(tree) == NULL){
        
            msg->message.opcode = MESSAGE_T__OPCODE__OP_BAD;
            return -1;
        }

        msg->message.n_data = tree_size(tree);
        msg->message.data = tree_get_keys(tree);

       

        msg->message.opcode = MESSAGE_T__OPCODE__OP_GETKEYS + 1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_KEYS;


        return 0;
        break;

        case MESSAGE_T__OPCODE__OP_GETVALUES:

        
        if(tree_get_values(tree) == NULL){
        
            msg->message.opcode = MESSAGE_T__OPCODE__OP_BAD;
            return -1;
        }

        msg->message.n_value = tree_size(tree);
        void** values;
        values = tree_get_values(tree);

        for (int i = 0; i < msg->message.n_value; i++)
        {
            msg->message.value[i].data = values[i];
        }

       

        msg->message.opcode = MESSAGE_T__OPCODE__OP_GETVALUES + 1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_VALUES;

        return 0;
        break;


        default:
        return -1;

    }
    return 0;
};