/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/


#define _CLIENT_STUB_H

#include "data.h"
#include "entry.h"
#include "client_stub-private.h"
#include "sdmessage.pb-c.h"
#include "message-private.h"
#include <pthread.h>
#include "network_client.h"
#include "zookeeper/zookeeper.h"



/* Remote tree. A definir pelo grupo em client_stub-private.h
 */
struct rtree_t* tree;
static zhandle_t* zh;
static char* watcher_ctx = "Zookeeper watcher";
typedef struct String_vector zoo_string;
zoo_string *children_list; //lista de filhos
int is_connected;
char* z_root = "/chain";

struct message_t* message_init()
{
    struct message_t* msg = create_message();

    if(msg == NULL){
        return NULL;
    }

    msg->message.entry = (EntryT *) malloc (sizeof(EntryT));
    entry_t__init(msg->message.entry);

    if(msg->message.entry == NULL){
        message_t__free_unpacked(&msg->message, NULL);
        return NULL;
    }

    msg->message.entry->data = malloc (sizeof(DataT));
    data_t__init(msg->message.entry->data);

    if(msg->message.entry->data == NULL){
        message_t__free_unpacked(&msg->message, NULL);
        return NULL;
    }
    return msg;
}

/* Função para estabelecer uma associação entre o cliente e o servidor, 
 * em que address_port é uma string no formato <hostname>:<port>.
 * Retorna NULL em caso de erro.
 */
struct rtree_t *rtree_connect(const char *address_port){

    char *hostname = strtok((char *)address_port, ":");
    int port = atoi(strtok(NULL,":"));

    
    tree->socket.sin_port = htons(port);
    tree->socket.sin_family = AF_INET;

    if (inet_pton(AF_INET, hostname, &tree->socket.sin_addr) < 1) {
        printf("Erro ao converter IP\n");
        close(tree->socket_used);
        return NULL;
    }

    int  endereco_servidor = network_connect(tree);

    if(endereco_servidor == -1){
        free(tree);
        return NULL;
    }

    return(tree);


}

/* Termina a associação entre o cliente e o servidor, fechando a 
 * ligação com o servidor e libertando toda a memória local.
 * Retorna 0 se tudo correr bem e -1 em caso de erro.
 */
int rtree_disconnect(struct rtree_t *rtree){

    if (network_close(rtree) != 0){
        return -1;
    }

    free(rtree);
    return 0;

};

/* Função para adicionar um elemento na árvore.
 * Se a key já existe, vai substituir essa entrada pelos novos dados.
 * Devolve 0 (ok, em adição/substituição) ou -1 (problemas).
 */
int rtree_put(struct rtree_t *rtree, struct entry_t *entry){

    struct message_t* msg = message_init();

    if(msg == NULL) {
        return -1;
    }
    msg->message.entry->key = entry->key;

    msg->message.entry->data->datasize = entry->value->datasize;
    msg->message.entry->data->data = entry->value->data;

    msg->message.opcode = MESSAGE_T__OPCODE__OP_PUT;
    msg->message.c_type = MESSAGE_T__C_TYPE__CT_ENTRY;

    msg = network_send_receive(rtree,msg);

    if (msg == NULL){
        printf("Erro ao inserir o elemento na arvore\n");
        return -1;
    }

    printf("-chave: %s\n-dados: %s\n",entry->key,(char *)entry->value->data);
    printf("Identificação para verificar o seu pedido de put : %d\n",msg->message.op_number);

    message_t__free_unpacked(&msg->message, NULL);

    return 0;

};

/* Função para obter um elemento da árvore.
 * Em caso de erro, devolve NULL.
 */
struct data_t *rtree_get(struct rtree_t *rtree, char *key)
{
    struct message_t *msg = create_message();
    if(msg == NULL){

        message_t__free_unpacked(&msg->message, NULL);
        return NULL;
    }

    msg->message.entry = (EntryT *) malloc (sizeof(EntryT));
    entry_t__init(msg->message.entry);
    msg->message.entry->data = (DataT *) malloc(sizeof(DataT));
    data_t__init(msg->message.entry->data);
    if(msg->message.entry == NULL){

        message_t__free_unpacked(&msg->message, NULL);
        printf("Entry a null\n");
        return NULL;
    }
    msg->message.entry->key = key;

    msg->message.opcode = MESSAGE_T__OPCODE__OP_GET;
    msg->message.c_type = MESSAGE_T__C_TYPE__CT_KEY;
    network_send_receive(rtree,msg);

    if(msg->message.c_type == MESSAGE_T__C_TYPE__CT_NONE){
        printf("Chave inexistente.\n" );
        return NULL;
    }
    int size = msg->message.entry->data->datasize;
    struct data_t *data = data_create2(size,msg->message.entry->data->data);

    message_t__free_unpacked(&msg->message, NULL);
    return data;
};

/* Função para remover um elemento da árvore. Vai libertar 
 * toda a memoria alocada na respetiva operação rtree_put().
 * Devolve: 0 (ok), -1 (key not found ou problemas).
 */
int rtree_del(struct rtree_t *rtree, char *key)
{
    struct message_t* msg = create_message();

    if(msg == NULL){
        return -1;
    }

    msg->message.entry = (EntryT *) malloc (sizeof(EntryT));
    entry_t__init(msg->message.entry);

    if(msg->message.entry == NULL){
        return -1;
    }

    msg->message.entry->key = key;

    msg->message.opcode = MESSAGE_T__OPCODE__OP_DEL;
    msg->message.c_type = MESSAGE_T__C_TYPE__CT_KEY;
    msg = network_send_receive(rtree, msg);

    if (msg == NULL){
        printf("Erro ao eliminar o elemento da arvore\n");
        return -1;
    }

    printf("Identificação para verificar o seu pedido de del : %d\n",msg->message.op_number);

    return 0;
};

/* Devolve o número de elementos contidos na árvore.
 */
int rtree_size(struct rtree_t *rtree)
{
    struct message_t *msg = create_message();
    if(msg == NULL){
        return -1;
    }

    msg->message.opcode = MESSAGE_T__OPCODE__OP_SIZE;
    msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
    msg = network_send_receive(rtree, msg);

    if (msg == NULL){
        printf("Erro ao obter o numero de elementos na arvore\n");
        return -1;
    }
    return msg->message.size;
};

/* Função que devolve a altura da árvore.
 */
int rtree_height(struct rtree_t *rtree)
{
    struct message_t* msg = message_init();
    if(msg == NULL) {
        return -1;
    }

    msg->message.opcode = MESSAGE_T__OPCODE__OP_HEIGHT;
    msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
    msg = network_send_receive(rtree, msg);

    if (msg == NULL){
        printf("Erro ao obter o numero de elementos na arvore\n");
        return -1;
    }
    return msg->message.size;
};

/* Devolve um array de char* com a cópia de todas as keys da árvore,
 * colocando um último elemento a NULL.
 */
char **rtree_get_keys(struct rtree_t *rtree)
{
    struct message_t* msg = message_init();
    if(msg == NULL) {
        return NULL;
    }

    msg->message.opcode = MESSAGE_T__OPCODE__OP_GETKEYS;
    msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
    msg->message.n_data = 0;
    msg->message.data = NULL;

    msg = network_send_receive(rtree,msg);
    if (msg == NULL){
        printf("Erro ao obter o array de char* com a cópia de todas as keys da arvore\n");
        return NULL;
    }

    if(msg->message.opcode == MESSAGE_T__OPCODE__OP_BAD){
        printf("Nao há keys no servidor\n" );
        return NULL;
    }

    char **keys;
    keys = malloc(( msg->message.n_data + 1)*sizeof(char*)+1);

    if (keys == NULL){
        printf("Erro na alocação de memoria do array de char*");
        return NULL;
    }

    for(int i = 0; i <  msg->message.n_data ; i++ ){
        keys[i] = strdup(msg->message.data[i]);
    }

    keys[msg->message.n_data] = NULL;

    return keys;
};

/* Devolve um array de void* com a cópia de todas os values da árvore,
 * colocando um último elemento a NULL.
 */
void **rtree_get_values(struct rtree_t *rtree)
{
    struct message_t* msg = message_init();
    if(msg == NULL) {
        return NULL;
    }

    msg->message.opcode = MESSAGE_T__OPCODE__OP_GETVALUES;
    msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
    msg->message.n_value = 0;
    msg->message.value = NULL;

    msg = network_send_receive(rtree,msg);
    if (msg == NULL){
        printf("Erro ao obter o array de void* com a cópia de todas os values da arvore\n");
        return NULL;
    }

    if(msg->message.opcode == MESSAGE_T__OPCODE__OP_BAD){
        printf("Nao há values no servidor\n" );
        return NULL;
    }

    void **values;
    values = malloc(( msg->message.n_value + 1)*sizeof(void*)+1);

    if (values == NULL){
        printf("Erro na alocação de memoria do array de void*");
        return NULL;
    }

    for(int i = 0; i <  msg->message.n_value ; i++ ){
        values[i] =  msg->message.value[i].data;
    }

    values[msg->message.n_value] = NULL;

    return values;
};

/* Verifica se a operação identificada por op_n foi executada.
*/
int rtree_verify(struct rtree_t *rtree, int op_n){
    struct message_t* msg = message_init();
    if(msg == NULL) {
        return -1;
    }

    msg->message.opcode = MESSAGE_T__OPCODE__OP_VERIFY;
    msg->message.c_type = MESSAGE_T__C_TYPE__CT_RESULT;
    msg->message.op_number = op_n; 

    msg = network_send_receive(rtree,msg);

    if (msg == NULL){
        printf("Erro ao verificar a execução da operação\n");
        return -1;
    }

     if(msg->message.opcode == MESSAGE_T__OPCODE__OP_ERROR){
        printf("Não se verifica a execução da operação\n");
        return -1;
    }

    return 0;
};

void child_watcher(zhandle_t *wzh, int type, int state, const char *zpath, void *watcher_ctx){
    printf ("--------------417\n");
    int children = children_list->count;
    char* buffer = malloc(1025*sizeof(char));
    if (ZOK == zoo_wget_children(zh, z_root, child_watcher, watcher_ctx, children_list)){
        close(tree->head->socket_used);
        close(tree->tail->socket_used);

        rtree_connect_server(tree->head, tree->tail);
    }
}

void my_watcher_func(zhandle_t *zzh, int type, int state, const char *path, void* context){
  if (type == ZOO_SESSION_EVENT) {
    if (state == ZOO_CONNECTED_STATE) {
        printf ("--------------417True\n");
        is_connected = 1;
    } else {
        printf ("--------------417False\n");
        is_connected = 0;
    }
  }
};

void zookeeper_conection_start(char *zookeeper_addr, struct rtree_t* tree)
{
    tree->head = (struct rtree_t *) malloc (sizeof(struct rtree_t));
    if( tree->head == NULL){

        printf("Erro formação da head\n");
        return;
    }

    tree->tail = (struct rtree_t *) malloc (sizeof(struct rtree_t));
    if( tree->tail == NULL){

        printf("Erro formação da tail\n");
        return;
    }

    children_list = (zoo_string *) malloc(sizeof(zoo_string));

    if (children_list == NULL )
    {
        printf("Erro ao criar children_list\n");
        return;
    }

    zh = zookeeper_init(zookeeper_addr, my_watcher_func, 10000,0,0,0);
    printf ("--------------414\n");
    while (1){
        if (is_connected == 1)
        {
            break;
        }
    }
    
    printf ("--------------417\n");
    if (ZOK != zoo_wget_children(zh, "/chain", child_watcher, watcher_ctx, children_list))
    {
        printf("Erro ao estabelecer o watch no /chain\n");
    }
}

void rtree_connect_server(struct rtree_t* head, struct rtree_t* tail)
{
    printf ("--------------429\n");
    if (ZOK != zoo_wget_children(zh, "/chain", child_watcher, watcher_ctx, children_list))
    {
        for (int i = 0; i < children_list->count; i++){
            char* temp;
            for (int j = 0; j < children_list->count - 1 - i; j++){
                if (strcmp(children_list->data[j], children_list->data[j+1]) > 0)
                {
                    strcpy(temp, children_list->data[j]);
                    strcpy(children_list->data[j], children_list->data[j+1]);
                    strcpy(children_list->data[j+1], temp);
                }
            }
        }
        printf ("--------------439\n");
        char* hostname_head = strtok((char*) children_list->data[0], ":");
        int port_head = atoi(strtok(NULL, ":"));

        printf (".......%d\n", port_head);

        if (inet_pton(AF_INET, hostname_head, &head->socket.sin_addr) < 1)
        {
            printf("Erro ao converter IP\n");
            free(head);
            return;
        }

        head->socket.sin_port = htons(port_head);
        head->socket.sin_family = AF_INET;
        if (network_connect(head) == -1)
        {
            free(head);
            return;
        }

        char* hostname_tail = strtok((char*) children_list->data[children_list->count - 1], ":");
        int port_tail = atoi(strtok(NULL, ":"));

        if (inet_pton(AF_INET, hostname_tail, &tail->socket.sin_addr) < 1)
        {
            printf("Erro ao converter IP\n");
            free(tail);
            return;
        }

        tail->socket.sin_port = htons(port_tail);
        tail->socket.sin_family = AF_INET;
        if (network_connect(tail) == -1)
        {
            free(tail);
            return;
        }
    }
}