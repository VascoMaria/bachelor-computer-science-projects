#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <synchronization.h>
#include <log.h>
#include <stats.h>
#include "memory.h"

//Estrutura que agrega a informação necessária pela main do MAGNAEATS.
struct main_data {
	int max_ops;			     //número máximo de operações
	int buffers_size;		     //tamanho máximo dos buffers de mem. partilhada
	
	int n_restaurants;		     //número de restaurantes
	int n_drivers;			     //número de motoristas
	int n_clients;			     //número de clientes
	
	int *restaurant_pids;	     //process ids de restaurantes
	int *driver_pids;		     //process ids de motoristas
	int *client_pids;		     //process ids de clientes
	
	int* restaurant_stats;	     //nº de operações encaminhadas por cada restaurante
	int* driver_stats;		     //nº de operações respondidas por cada motorista
	int* client_stats;		     //nº de operações recebidas por cada cliente

    char* log_filename;          //nome do ficheiro de log
    char* statistics_filename;   //nome do ficheiro de estatísticas

    int* alarm_time;             //temporização para o alarme
	
	struct operation* results;	 //array com histórico de ops executadas
	
	int* terminate; //flag booleana, valor 1 indica que MAGNAEATS deve terminar a sua execução
};





int main(int argc, char *argv[]) {
    //init data structures
    struct main_data* data = create_dynamic_memory(sizeof(struct
    main_data));
    struct communication_buffers* buffers =
    create_dynamic_memory(sizeof(struct communication_buffers));
    buffers->main_rest = create_dynamic_memory(sizeof(struct
    rnd_access_buffer));
    buffers->rest_driv = create_dynamic_memory(sizeof(struct
    circular_buffer));
    buffers->driv_cli = create_dynamic_memory(sizeof(struct
    rnd_access_buffer));
    
    // init semaphore data structure
    struct semaphores* sems = create_dynamic_memory(sizeof(struct
    semaphores));
    sems->main_rest = create_dynamic_memory(sizeof(struct prodcons));
    sems->rest_driv = create_dynamic_memory(sizeof(struct prodcons));
    sems->driv_cli = create_dynamic_memory(sizeof(struct prodcons));
    
    //execute main code
    main_args(argc, argv, data);
    create_dynamic_memory_buffers(data);
    create_shared_memory_buffers(data, buffers);
    create_semaphores(data, sems);
    launch_processes(buffers, data, sems);
    user_interaction(buffers, data, sems);
    
    //release memory before terminating
    destroy_dynamic_memory(data);
    destroy_dynamic_memory(buffers->main_rest);
    destroy_dynamic_memory(buffers->rest_driv);
    destroy_dynamic_memory(buffers->driv_cli);
    destroy_dynamic_memory(buffers);
    destroy_dynamic_memory(sems->main_rest);
    destroy_dynamic_memory(sems->rest_driv);
    destroy_dynamic_memory(sems->driv_cli);
    destroy_dynamic_memory(sems);
}

/* Função que lê os argumentos da aplicação, nomeadamente o número
* máximo de operações, o tamanho dos buffers de memória partilhada
* usados para comunicação, e o número de clientes, de motoristas e de
* restaurantes. Guarda esta informação nos campos apropriados da
* estrutura main_data.
*/
void main_args(int argc, char* argv[], struct main_data* data) {
    if (argc < 6)
    {
        perror("Erro: Falta de Argumentos");
        exit(-1);
    }
    
    
    data->max_ops             = nextLine();
    data->buffers_size        = nextLine();
    data->n_restaurants       = nextLine();
    data->n_drivers           = nextLine();
    data->n_clients           = nextLine();
    data->log_filename        = nextLine();
    data->statistics_filename = nextLine();
    data->alarm_time          = nextLine();
};



/* Função que reserva a memória dinâmica necessária para a execução
* do MAGNAEATS, nomeadamente para os arrays *_pids e *_stats da estrutura 
* main_data. Para tal, pode ser usada a função create_dynamic_memory.
*/
void create_dynamic_memory_buffers(struct main_data* data) {
    data->client_pids =        create_dynamic_memory(data->buffers_size);
    data->driver_pids =        create_dynamic_memory(data->buffers_size);
    data->restaurant_pids =     create_dynamic_memory(data->buffers_size);
    
    data->client_stats =        create_dynamic_memory(data->buffers_size);
    data->driver_stats =        create_dynamic_memory(data->buffers_size);
    data->restaurant_stats =    create_dynamic_memory(data->buffers_size);
};

/* Função que reserva a memória partilhada necessária para a execução do
* MAGNAEATS. É necessário reservar memória partilhada para todos os buffers da
* estrutura communication_buffers, incluindo os buffers em si e respetivos
* pointers, assim como para o array data->results e variável data->terminate.
* Para tal, pode ser usada a função create_shared_memory.
*/
void create_shared_memory_buffers(struct main_data* data, struct communication_buffers* buffers){
    


    // main_rest
    buffers->main_rest->ptrs =      create_shared_memory( "main_rest_ptrs" , data->buffers_size);
    buffers->main_rest->buffer =    create_shared_memory( "main_rest_buffer" , data->buffers_size);
    
    // rest_driv
    buffers->rest_driv->ptrs =      create_shared_memory("rest_driv_ptrs" , data->buffers_size);
    buffers->rest_driv->buffer =    create_shared_memory("rest_driv_buffer" , data->buffers_size);
    
    // driv_cli    
    buffers->driv_cli->ptrs =       create_shared_memory( "driv_cli_ptrs" , data->buffers_size);
    buffers->driv_cli->buffer =     create_shared_memory( "driv_cli_buffer" , data->buffers_size);

    // result e terminate
    data->results =                 create_shared_memory("results" , sizeof(struct operation) * data->max_ops);
    data->terminate =               create_shared_memory("terminate" , sizeof(int));

};  

/* Função que inicia os processos dos restaurantes, motoristas e
* clientes. Para tal, pode usar as funções launch_*,
* guardando os pids resultantes nos arrays respetivos
* da estrutura data.
*/
void launch_processes(struct communication_buffers* buffers, struct main_data* data, struct semaphores* sems) {
    
    for (int i = 0; i < data->n_clients; i++)
    {
        data->client_pids[i] = launch_client(i, buffers, data, sems);       
    }

    for (size_t i = 0; i < data->n_drivers; i++)
    {
        data->driver_pids[i] = launch_driver(i, buffers, data, sems);
    }

    for (size_t i = 0; i < data->n_restaurants; i++)
    {
        data->restaurant_pids[i] = launch_restaurant(i, buffers, data, sems);
    }
    
};

/* Função que faz interação do utilizador, podendo receber 4 comandos:
* request - cria uma nova operação, através da função create_request
* status - verifica o estado de uma operação através da função read_status
* stop - termina o execução do MAGNAEATS através da função stop_execution
* help - imprime informação sobre os comandos disponiveis
*/
void user_interaction(struct communication_buffers* buffers, struct main_data* data, struct semaphores* sems) {
    printf("Bem-vindo ao MagnaEats\n");
    FILE* txt = fopen(data->log_filename, "w");
    int op_counter = 0;
    data->terminate[0] = 0;
    
    while (1)
    {
        char command[20];
        int argumment;
        printf("> ");
        scanf("%s %s", command, argumment);
        
        
        if (!strcmp(command, "help"))
        {
            regist(command, argumment, txt);
            printHelp();
        } else if (!strcmp(command, "stop"))
        {
            regist(command, argumment, txt);
            stop_execution(data, buffers, sems);
            exit(0);
        } else if (!strcmp(command, "status"))
        {
            regist(command, argumment, txt);
            read_status(data, sems);
        } else if (!strcmp(command, "request"))
        {
            regist(command, argumment, txt); 
            create_request(op_counter, buffers, data,sems);
            ++op_counter;
        } else
        {
            printf("Comando \"%s\" não reconhecido.\n", command);
            printHelp();
        }
    }
};

/* Se o limite de operações ainda não tiver sido atingido, cria uma nova
* operação identificada pelo valor atual de op_counter e com os dados passados em
* argumento, escrevendo a mesma no buffer de memória partilhada entre main e restaurantes.
* Imprime o id da operação e incrementa o contador de operações op_counter.
*/
void create_request(int* op_counter, struct communication_buffers* buffers, struct main_data* data, struct semaphores* sems){
    if (op_counter < data->max_ops)
    {
        struct operation op;
        op.id = op_counter;
        printf("Insira o id do Cliente: ");
        scanf("%d", &op.requesting_client);
        printf("Insira o id do Restaurante: ");
        scanf("%d", &op.requested_rest);
        printf("Insira o id do Prato: ");
        scanf("%s", &op.requested_dish);
        op.status = 'I';

        data->results[op.id] = op;
        write_main_rest_buffer(buffers->main_rest, data->buffers_size, &op);
    }
    
};

/* Função que lê um id de operação do utilizador e verifica se a mesma
* é valida. Em caso afirmativo, imprime informação da mesma, nomeadamente o 
* seu estado, o id do cliente que fez o pedido, o id do restaurante requisitado,
* o nome do prato pedido e os ids do restaurante, motorista, e cliente que
* a receberam e processaram.
*/
void read_status(struct main_data* data, struct semaphores* sems) {
    
    int id;
    
    printf("Insira o id do Pedido: ");
    scanf("%d", &id);
    struct request* request;
    int i;

    for (i = 0; i < data->max_ops ; i++)
    {
        if (data->results[i].id == id) 
        {            
            char *status;
            switch (data->results[i].status)
            {
            case 'I':
                status = "está a ser iniciada pela Main";
                set_time(request->created_time);
                break;
            case 'R':
                status = "está a ser processada  pelo restaurante";
                set_time(request->rest_time);
                break;
            case 'D':
                status = "está a ser processada por um motorista";
                set_time(request->driver_time);
                break;
            case 'C':
                status = "foi finalizada e recebida no cliente";
                set_time(request->client_time);
                break;
            
            default:
                return;
            }

            request_statistics(data->statistics_filename, data , request, i );

            printf("A operação com id %d %s.\n", id, status);
            break;
        }   
    }   
}

/* Função que termina a execução do programa MAGNAEATS. Deve começar por 
* afetar a flag data->terminate com o valor 1. De seguida, e por esta
* ordem, deve esperar que os processos filho terminem, deve escrever as
* estatisticas finais do programa, e por fim libertar
* as zonas de memória partilhada e dinâmica previamente 
* reservadas. Para tal, pode usar as outras funções auxiliares do main.h.
*/
void stop_execution(struct main_data* data, struct communication_buffers* buffers, struct semaphores* sems){

    data->terminate[0] = 1;

    wait_processes(data);

    write_statistics(data);

    destroy_semaphores(sems);

    destroy_memory_buffers(data, buffers);

}

/* Função que espera que todos os processos previamente iniciados terminem,
* incluindo restaurantes, motoristas e clientes. Para tal, pode usar a função 
* wait_process do process.h.
*/
void wait_processes(struct main_data* data){

    for (size_t i = 0; i < data->n_clients; i++)
    {
        data->client_stats[i] += wait_process(data->client_pids[i]);
    }

    for (size_t i = 0; i < data->n_restaurants; i++)
    {
        data->restaurant_stats[i] += wait_process(data->restaurant_pids[i]);
    }

    for (size_t i = 0; i < data->n_drivers; i++)
    {
        data->driver_stats[i] += wait_process(data->driver_pids[i]);
    }
}

/* Função que imprime as estatisticas finais do MAGNAEATS, nomeadamente quantas
* operações foram processadas por cada restaurante, motorista e cliente.
*/
void write_statistics(struct main_data* data) {
   
    FILE* stats_file = fopen (data->statistics_filename, "w");
    
    fprint (stats_file, "Process Statycs:\n");
   
    for (size_t i = 0; i < data->n_restaurants; i++)
    {
        process_statistics("restaunte", i, data->restaurant_stats[i], stats_file);
    }

    for (size_t i = 0; i < data->n_drivers; i++)
    {
        process_statistics("motorista", i, data->restaurant_stats[i], stats_file);
    }

    for (size_t i = 0; i < data->n_clients; i++)
    {
        process_statistics("cliente", i, data->restaurant_stats[i], stats_file);
    }
}

/* Função que liberta todos os buffers de memória dinâmica e partilhada previamente
* reservados na estrutura data.
*/
void destroy_memory_buffers(struct main_data* data, struct communication_buffers* buffers) {
    
    destroy_dynamic_memory(data->restaurant_pids);
    destroy_dynamic_memory(data->restaurant_stats);
    
    destroy_dynamic_memory(data->driver_pids);
    destroy_dynamic_memory(data->driver_stats);
    
    destroy_dynamic_memory(data->client_pids);
    destroy_dynamic_memory(data->client_stats);
    
    destroy_shared_memory("main_rest_ptrs",buffers->main_rest->ptrs, data->buffers_size);
    destroy_shared_memory("main_rest_buffer",buffers->main_rest->buffer, data->buffers_size);

    destroy_shared_memory("rest_driv_ptrs",buffers->rest_driv->ptrs, data->buffers_size);
    destroy_shared_memory("rest_driv_buffer",buffers->rest_driv->buffer, data->buffers_size);
    
    destroy_shared_memory("driv_cli_ptrs",buffers->driv_cli->ptrs, data->buffers_size);
    destroy_shared_memory("driv_cli_buffer",buffers->driv_cli->buffer, data->buffers_size);

    destroy_shared_memory("results", data->results, sizeof(struct operation) * data->max_ops);
    destroy_shared_memory("terminate", data->terminate, sizeof(int));
}



/* Função que inicializa os semáforos da estrutura semaphores. Semáforos
* *_full devem ser inicializados com valor 0, semáforos *_empty com valor
* igual ao tamanho dos buffers de memória partilhada, e os *_mutex com
* valor igual a 1. Para tal pode ser usada a função semaphore_create.*/
void create_semaphores(struct main_data* data, struct semaphores* sems){
    sems->main_rest->full = semaphore_create("full_main_rest",0);
    sems->rest_driv->full = semaphore_create("full_rest_driv",0);
    sems->driv_cli->full = semaphore_create("full_driv_cli",0);

    sems->main_rest->empty = semaphore_create("empty_main_rest",data->buffers_size);
    sems->rest_driv->empty = semaphore_create("empty_rest_driv",data->buffers_size);
    sems->driv_cli->empty = semaphore_create("empty_driv_cli",data->buffers_size);

    sems->main_rest->mutex = semaphore_create("mutex_main_rest",1);
    sems->rest_driv->mutex = semaphore_create("mutex_rest_driv",1);
    sems->driv_cli->mutex = semaphore_create("mutex_driv_cli",1);

};

/* Função que acorda todos os processos adormecidos em semáforos, para que
* estes percebam que foi dada ordem de terminação do programa. Para tal,
* pode ser usada a função produce_end sobre todos os conjuntos de semáforos
* onde possam estar processos adormecidos e um número de vezes igual ao
* máximo de processos que possam lá estar.*/ 
void wakeup_processes(struct main_data* data, struct semaphores* sems){
   for(int i = 0 ; i< data->buffers_size; i++){
        produce_end(sems->main_rest);
        produce_end(sems->rest_driv);
        produce_end(sems->driv_cli);
   }

};

/* Função que liberta todos os semáforos da estrutura semaphores. */
void destroy_semaphores(struct semaphores* sems){

     semaphore_destroy("full_main_rest",sems->main_rest->full);
     semaphore_destroy("full_rest_driv",sems->rest_driv->full);
     semaphore_destroy("full_driv_cli",sems->driv_cli->full);

     semaphore_destroy("empty_main_rest",sems->main_rest->empty);
     semaphore_destroy("empty_rest_driv",sems->rest_driv->empty);
     semaphore_destroy("empty_driv_cli",sems->driv_cli->empty);

     semaphore_destroy("mutex_main_rest",sems->main_rest->mutex);
     semaphore_destroy("mutex_rest_driv",sems->rest_driv->mutex);
     semaphore_destroy("mutex_driv_cli",sems->driv_cli->mutex);




};



void printHelp() {
    printf("Escolha uma das seguintes opções:\n");
    printf("request <cliente> <restaurante> <dish> – criar um pedido de encomenda ao restaurante restaurant, feito pelo cliente client, pedindo o prato dish;\n");
    printf("status <id> – consultar o estado do pedido especificado por id;\n");
    printf("stop – terminar a execução do sistema MagnaEats;\n");
    printf("help – mostrar as informações de ajuda sobre as opções anteriores.\n");
}