#include <sys/mman.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>




struct pointers { 																					
	int in;  																						
	int out; 																						
};																								

//estrutura que representa um buffer circular
struct circular_buffer { 	
	struct pointers *ptrs;
	struct operation* buffer;
};

//estrutura que representa um buffer de acesso aleatório
struct rnd_access_buffer {
	int* ptrs;
	struct operation* buffer;
};


//Estrutura que representa uma operação (pedido/resposta)
struct operation {
	int id; 					//id da operação
	int requested_rest;			//id do restaurante requisitado
	int requesting_client;		//id do cliente que fez o pedido
	char* requested_dish;		//nome do(s) prato(s) pedido(s)
	
	char status;				//estado da operação
	int receiving_rest;			//id do restaurante que recebeu pedido
	int receiving_driver;		//id do motorista que fez entrega
	int receiving_client;		//id do cliente que recebeu a encomenda
};


//estrutura que agrega os shared memory buffers necessários para comunicação entre processos
struct communication_buffers {
	struct rnd_access_buffer* main_rest; 		//buffer para main enviar pedidos a restaurantes
	struct circular_buffer* rest_driv;			//buffer para restaurantes encaminharem pedidos a motoristas
	struct rnd_access_buffer* driv_cli;  		//buffer para motoristas entregarem pedidos aos clientes
};


/* Função que reserva uma zona de memória partilhada com tamanho indicado
* por size e nome name, preenche essa zona de memória com o valor 0, e 
* retorna um apontador para a mesma. Pode concatenar o resultado da função
* getuid() a name, para tornar o nome único para o processo.
*/
void* create_shared_memory(char* name, int size){
	
	int address = shm_open(name, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
	if (address == -1){
		perror("Erro: Não foi possível criar o file descriptor.");
		exit(1);
	}

	int ftruncate_sucess = ftruncate(address, size);
	if (ftruncate_sucess == -1){
		perror("Erro: Inicializar a memória partilhada.");
		exit(2);
	}

	int* ptr = mmap(0, size, PROT_READ | PROT_WRITE, MAP_SHARED, address, 0);
	if (ptr == MAP_FAILED){
		perror("Erro: Não foi possível criar a memória partilhada.");
		exit(3);
	}

	return ptr;
};


/* Função que reserva uma zona de memória dinâmica com tamanho indicado
* por size, preenche essa zona de memória com o valor 0, e retorna um 
* apontador para a mesma.
*/
void* create_dynamic_memory(int size){
	int* buffer = calloc(1, size);
	
	if (buffer == NULL){
		exit(1);
	}
	
	return buffer;
};


/* Função que liberta uma zona de memória dinâmica previamente reservada.
*/
void destroy_shared_memory(char* name, void* ptr, int size){
	int ret = munmap(ptr, size);

	if (ret == -1) {
		perror("Erro: Desalocação de memória falhou.");
		exit(1);
	}
	ret = shm_unlink(name);
	if (ret == -1) {
		perror("Erro: Remoção da memória partilhada falhou. ");
		exit(2);
	}
};


/* Função que liberta uma zona de memória partilhada previamente reservada.
*/
void destroy_dynamic_memory(void* ptr){
	free(ptr);
};


/* Função que escreve uma operação no buffer de memória partilhada entre a Main
* e os restaurantes. A operação deve ser escrita numa posição livre do buffer, 
* tendo em conta o tipo de buffer e as regras de escrita em buffers desse tipo.
* Se não houver nenhuma posição livre, não escreve nada.
*/
void write_main_rest_buffer(struct rnd_access_buffer* buffer, int buffer_size, struct operation* op){
	for (int i = 0; i < buffer_size; i++){
		if (buffer->ptrs[i] == 0){
			buffer->buffer[i] = *op;
			buffer->ptrs[i] = 1;
			return;
		}
	}	
};

/* Função que escreve uma operação no buffer de memória partilhada entre os restaurantes
* e os motoristas. A operação deve ser escrita numa posição livre do buffer, 
* tendo em conta o tipo de buffer e as regras de escrita em buffers desse tipo.
* Se não houver nenhuma posição livre, não escreve nada.
*/
void write_rest_driver_buffer(struct circular_buffer* buffer, int buffer_size, struct operation* op){
	struct pointers *ptrs = buffer->ptrs;

	int in = ptrs->in;

	int nextIn = ((in + 1 ) % buffer_size );

	if (((in + 1 ) % buffer_size ) != ptrs->out){
		buffer->buffer[in] = *op;
		buffer->ptrs->in = ((in + 1 ) % buffer_size );
	}
};

/* Função que escreve uma operação no buffer de memória partilhada entre os motoristas
* e os clientes. A operação deve ser escrita numa posição livre do buffer, 
* tendo em conta o tipo de buffer e as regras de escrita em buffers desse tipo.
* Se não houver nenhuma posição livre, não escreve nada.
*/
void write_driver_client_buffer(struct rnd_access_buffer* buffer, int buffer_size, struct operation* op){
	for (int i = 0; i < buffer_size; i++){
		if (buffer->ptrs[i] == 0){
			buffer->buffer[i] = *op;
			buffer->ptrs[i] = 1;
			return;
		}
	}
};

/* Função que lê uma operação do buffer de memória partilhada entre a Main
* e os restaurantes, se houver alguma disponível para ler que seja direcionada ao restaurante especificado.
* A leitura deve ser feita tendo em conta o tipo de buffer e as regras de leitura em buffers desse tipo.
* Se não houver nenhuma operação disponível, afeta op->id com o valor -1.
*/
void read_main_rest_buffer(struct rnd_access_buffer* buffer, int rest_id, int buffer_size, struct operation* op){
	int found = 0;

	for (int i = 0; i < buffer_size; i++){
		if (buffer->ptrs[i] == 1 && buffer->buffer[i].requested_rest == rest_id){
			*op = buffer->buffer[i];
			buffer->ptrs[i] = 0;
			found++;
			break;;
		}
	}
	if (found == 0)
	{
		op->id = -1;
	}
	
	return;
};


/* Função que lê uma operação do buffer de memória partilhada entre os restaurantes e os motoristas,
* se houver alguma disponível para ler (qualquer motorista pode ler qualquer operação).
* A leitura deve ser feita tendo em conta o tipo de buffer e as regras de leitura em buffers desse tipo.
* Se não houver nenhuma operação disponível, afeta op->id com o valor -1.
*/
void read_rest_driver_buffer(struct circular_buffer* buffer, int buffer_size, struct operation* op){
	
	int out = buffer->ptrs->out;
	int in = buffer->ptrs->in;
	
	if (in != out)
	{
		*op = buffer->buffer[out];
		buffer->ptrs->out = (out + 1) % buffer_size;
	} else
	{
		op->id = -1;
	}
};


/* Função que lê uma operação do buffer de memória partilhada entre os motoristas e os clientes,
* se houver alguma disponível para ler dirijida ao cliente especificado. A leitura deve
* ser feita tendo em conta o tipo de buffer e as regras de leitura em buffers desse tipo. Se não houver
* nenhuma operação disponível, afeta op->id com o valor -1.
*/
void read_driver_client_buffer(struct rnd_access_buffer* buffer, int client_id, int buffer_size, struct operation* op){
	for (int i = 0; i < buffer_size; i++){
		if (buffer->ptrs[i] == 1 && buffer->buffer[i].requesting_client == client_id){
			*op = buffer->buffer[i];
			buffer->ptrs[i] = 0;
			return;
		}
	}
	op->id = -1;
};
