/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/

#include "sdmessage.pb-c.h"
#include "message-private.h"
#include "tree.h"
#include "tree_skel.h"
#include <pthread.h>
#include "zookeeper/zookeeper.h"
#include "zookeeper-private.h"
#include "network_server.h"
#include "ifaddrs.h"
#include <string.h>

struct tree_t* tree;
struct request_t *queue_head;
pthread_mutex_t fila_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t tree_lock  = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t fila_nao_vazia =  PTHREAD_COND_INITIALIZER;
pthread_t* pthread; //identificação
int last_assigned; //escrita
struct op_proc *op_proc;
int n;
struct zoo_info *zoo_info;
struct server_info *server_info;
typedef struct String_vector zoo_string;
zoo_string *children_list; //lista de filhos
char hostbuffer[256];
char *buffer;
const char *z_root = "/chain";

/* Função da thread secundária que vai processar pedidos de escrita.
*/
void * process_request (void *params){

    pthread_mutex_lock(&fila_lock);

    if (queue_head == NULL)
    {
        pthread_cond_wait(&fila_nao_vazia,&fila_lock);
    }

    struct request_t *request = queue_head;

    op_proc->in_progress[*((int*)params)] = request->op_n;

    if (request->op == 0)
    {
        pthread_mutex_lock(&tree_lock);
        if(tree_del(tree,request->key)){
            printf("A chave %s não existe ou já foi deletada\n", request->message->message.entry->key);
            pthread_mutex_unlock(&tree_lock);
        }
        printf("A chave %s foi deletada\n", request->message->message.entry->key);

        pthread_mutex_unlock(&tree_lock);

        network_send(server_info->next_server->socket_used, request->message);
    }


    else if(request->op == 1){

        struct data_t *data = data_create2(request->data->datasize,request->data->data);

        pthread_mutex_lock(&tree_lock);


        if(tree_put(tree,request->key,data)){
            pthread_mutex_unlock(&tree_lock);
            free(data);

        }
        free(data);

        pthread_mutex_unlock(&tree_lock); 

        network_send(server_info->next_server->socket_used, request->message);
    }

    queue_head = queue_head->next_request;

    if (request->message->message.op_number > op_proc->max_proc)
    {
        op_proc->max_proc = request->op_n;
    }

    pthread_mutex_unlock(&fila_lock);
 
}

/* Inicia o skeleton da árvore.
* O main() do servidor deve chamar esta função antes de poder usar a
* função invoke().
* A função deve lançar N threads secundárias responsáveis por atender
* pedidos de escrita na árvore.
* Retorna 0 (OK) ou -1 (erro, por exemplo OUT OF MEMORY)
*/
int tree_skel_init(int N)
{
    tree = tree_create();

    if(tree == NULL){
        return -1;
    }

    queue_head = NULL;
    
    op_proc = malloc(sizeof(struct op_proc) + 1);

    if (op_proc == NULL)
    {
        printf("Erro ao criar op_proc\n");
        return -1;
    }

    op_proc->max_proc = 0;
    last_assigned = 1;

    op_proc->in_progress = (int*) calloc(n, sizeof(int) + 1);

    pthread = malloc(n * sizeof(pthread_t));

    if (pthread == NULL)
    {
        perror("Erro ao incializar as threds\n");
        return -1;
    }

    int i = 0;
    int* p = &i;
    pthread_create(&pthread[i],NULL,&process_request, p);
    
    

    return 0;
};

/* Liberta toda a memória e recursos alocados pela função tree_skel_init.
 */
void tree_skel_destroy()
{
     tree_destroy(tree);
     zookeeper_close(zoo_info->zh);
     pthread_exit(&pthread);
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
    struct request_t* request;
    struct request_t* temp_request;
    switch(code)
    {

        case MESSAGE_T__OPCODE__OP_PUT: 

        request = malloc(sizeof(struct request_t ));

        request->data = data_create2(msg->message.entry->data->datasize, msg->message.entry->data->data);

        request->op = 1;
        request->message = msg;
        request->message->message.op_number = last_assigned;
        last_assigned ++;
        request->key= msg->message.entry->key;
        request->next_request = NULL;
        
        pthread_mutex_lock(&fila_lock);
        temp_request = queue_head;

        if (queue_head == NULL){
            queue_head = request;
        }else{
            while ((temp_request->next_request) != NULL)
            {
                temp_request = temp_request->next_request;
            }

            temp_request->next_request = request;
        }
        
        pthread_cond_signal(&fila_nao_vazia);
        pthread_mutex_unlock(&fila_lock);     

        msg = request->message;

        printf("servidor -- Elemento adicionado a lista\n");
        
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

        request = malloc(sizeof(struct request_t ));
        request->op = 0;
        request->message = msg;
        request->message->message.op_number = last_assigned;
        last_assigned ++;
        request->key= msg->message.entry->key;
        request->data = NULL;
        request->next_request = NULL;

        pthread_mutex_lock(&fila_lock);
        temp_request = queue_head;
        

        if (queue_head == NULL){
            queue_head = request;
        }else{
            while ((temp_request->next_request) != NULL)
            {
                temp_request = temp_request->next_request;
            }

            temp_request->next_request = request;
        }

        printf("servidor -- Elemento adicionado na lista\n");

        pthread_cond_signal(&fila_nao_vazia);
        pthread_mutex_unlock(&fila_lock);

        msg = request->message;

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
        msg->message.value->data = (void*) malloc( tree_size(tree) * sizeof(uint8_t));
        void** values;
        values = tree_get_values(tree);

        for (int i = 0; i < tree_size(tree); i++)
        {
            msg->message.value[i].data = ((struct data_t* )values[i])->data;
            msg->message.value[i].len = ((struct data_t* )values[i])->datasize;
        }

       

        msg->message.opcode = MESSAGE_T__OPCODE__OP_GETVALUES + 1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_VALUES;

        return 0;
        break;

        case MESSAGE_T__OPCODE__OP_VERIFY: ;


        int resultado = verify(msg->message.op_number);
        if(resultado){
            msg->message.opcode = MESSAGE_T__OPCODE__OP_ERROR;
            msg->message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
            return -1;
        }

        msg->message.opcode = MESSAGE_T__OPCODE__OP_VERIFY +1;
        msg->message.c_type = MESSAGE_T__C_TYPE__CT_RESULT;
        msg->message.op_number = resultado;
        return 0;
        break;


        
        default:
        return -1;

    }
    return 0;
};

/* Verifica se a operação identificada por op_n foi executada.
*/
int verify(int op_n){
    if (op_n > 0 && op_n < last_assigned)
    {
    int encontrado = 0;
        pthread_mutex_lock(&fila_lock);

        struct request_t* request = queue_head;
        while (request != NULL )
        {
           if (request->op_n == op_n)
           {
                encontrado = 1;
                break;
           }

           request = request->next_request;

        }
        for (int i = 0; i < n && encontrado; i++)
        {
            if (op_n = op_proc->in_progress[i]){
                encontrado = 1;
            }
        }

        pthread_mutex_unlock(&fila_lock); 
        return encontrado;
    }
    return 1;
};

void child_watcher(zhandle_t *wzh, int type, int state, const char *zpath, void *watcher_ctx){
    int buffer_size = 1025 *sizeof(char);
    char* buffer_path = malloc(buffer_size);
    if (state == ZOO_CONNECTED_STATE)   {
        if (type == ZOO_CHILD_EVENT) {
            if (ZOK == zoo_wget_children(zoo_info->zh, z_root, &child_watcher, watcher_ctx, children_list)){
                for(int i = 0; i < children_list->count - 1; i++)
                {   
                    if (children_list->data[i] == buffer_path)
                    {
                        if (ZOK == zoo_get(zoo_info->zh, children_list->data[i + 1], 0, buffer_path, &buffer_size, NULL))
                        {
                            char *hostname = strtok((char *)buffer_path, ":");
                            int port = atoi(strtok(NULL,":"));
                        
                            server_info->socket.sin_port = htons(port);
                            server_info->socket.sin_family = AF_INET;
                            if (inet_pton(AF_INET, hostname, &server_info->socket.sin_addr) < 1) 
                            {
                                printf("Erro ao converter IP\n");
                                close(server_info->socket_used);
                                return;
                            }
                            server_info->socket_used = socket(AF_INET, SOCK_STREAM,0);
                            if(server_info->socket_used < 0){
                                perror(" Socket não foi criada.\n");
                                return;
                            }
                            
                            if(connect(server_info->socket_used, (struct sockaddr *) &(server_info->socket),sizeof(struct sockaddr)) < 0){
                                perror("Erro ao conectar-se ao servidor\n");
                                close(server_info->socket_used);
                                return;
                            }
                            printf("Conexão estabilizada \n");
                        }
                    }
                }
            }
        }

    } 
    
}

void my_watcher_func(zhandle_t *zzh, int type, int state, const char *path, void* context){
  if (type == ZOO_SESSION_EVENT) {
    if (state == ZOO_CONNECTED_STATE) {
      zoo_info->is_connected = 1;
    } else {
      zoo_info->is_connected = 0;
    }
  }
};

int zookeeper_conection_start(char *zookeeper_addr, char* port){

    children_list = (zoo_string *) malloc(sizeof(zoo_string));

    if (children_list == NULL )
    {
        printf("Erro ao criar children_list\n");
        return -1;
    }


    server_info = (struct server_info *) malloc(sizeof(struct server_info *));
    if (server_info == NULL )
    {
        printf("Erro ao criar server_info\n");
        return -1;
    }
    
    zoo_info = (struct zoo_info *) malloc (sizeof(struct zoo_info *));
    if (zoo_info == NULL )
    {
        printf("Erro ao criar zoo_info\n");
        return -1;
    }
    
    // Connecta ao Zookeeper server
    zoo_info->zh = zookeeper_init(zookeeper_addr, my_watcher_func, 10000, 0, 0, 0);
    fflush(stdout);
    if (zoo_info->zh == NULL)
    {
        return -1;
    }
    while(1){
        if(zoo_info->is_connected)
        {
            break;
        }
    }
    if(ZNONODE == zoo_exists(zoo_info->zh,z_root,0, NULL)){
        printf("The node %s does not exist\n", z_root );
        // se o /chain não existir entáo vamos criar-lo
        if(ZOK == zoo_create(zoo_info->zh, z_root, NULL, -1, &ZOO_OPEN_ACL_UNSAFE, 0, NULL, 0) ){
            printf("Node %s created\n",z_root);
        }else{
            printf("Failed to create the  %s node\n", z_root );
            free(zoo_info);
            return -1;
        }
    } // se a /chain existir vamos ver os filhos
    struct ifaddrs ** ifaddrs = malloc(sizeof(struct ifaddrs));
    int buffer_size = 1025* sizeof(char);
    char *buffer_path = malloc(buffer_size);
    if(buffer_path == NULL)
    {
        printf("Failed to create the buffer_path\n");
        free(ifaddrs);
        free(zoo_info);
        return -1;
    }
    if (getifaddrs(ifaddrs)){
        printf("Failed to get the address\n");
        free(ifaddrs);
        free(zoo_info);
        free(buffer_path);
        return -1;
    }
    memcpy(&(server_info->socket), ifaddrs[0]->ifa_addr,  sizeof(struct sockaddr_in));
    char* ip_buffer = malloc(1025*sizeof(char));
    strcpy(ip_buffer, ifaddrs[0]->ifa_name);
    strcat(ip_buffer,":");
    strcat(ip_buffer,port);
    if (ZOK == zoo_create(zoo_info->zh, "/chain/node", ip_buffer, (strlen(ip_buffer) + 1)*sizeof(char), &ZOO_READ_ACL_UNSAFE, ZOO_EPHEMERAL| ZOO_SEQUENCE , buffer_path, buffer_size))
    {
        if (ZOK != zoo_wget_children(zoo_info->zh, z_root, &child_watcher, NULL, children_list)){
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
            for(int i = 0; i < children_list->count - 1; i++)
            {   
                if (children_list->data[i] == buffer_path)
                {
                    if (ZOK == zoo_get(zoo_info->zh, children_list->data[i + 1], 0, buffer_path, &buffer_size, NULL))
                    {
                        char *hostname = strtok((char *)buffer_path, ":");
                        int port = atoi(strtok(NULL,":"));
                    
                        server_info->next_server->socket.sin_port = htons(port);
                        server_info->next_server->socket.sin_family = AF_INET;
                        if (inet_pton(AF_INET, hostname, &server_info->next_server->socket.sin_addr) < 1) 
                        {
                            printf("Erro ao converter IP\n");
                            close(server_info->socket_used);
                            return -1;
                        }
                        server_info->next_server->socket_used = socket(AF_INET, SOCK_STREAM,0);
                        if(server_info->next_server->socket_used < 0){
                            perror(" Socket não foi criada.\n");
                            return -1;
                        }
                        
                        if(connect(server_info->next_server->socket_used, (struct sockaddr *) &(server_info->next_server->socket),sizeof(struct sockaddr)) < 0){
                            perror("Erro ao conectar-se ao servidor\n");
                            close(server_info->next_server->socket_used);
                            return -1;
                        }
                        printf("Conexão estabilizada \n");
                    }
                }
            }
        }
        
    } 
    return 0;
}


