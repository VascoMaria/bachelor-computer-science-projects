#include <semaphore.h>
#include <fcntl.h>





//estrutura de 3 semáforos utilizada no modelo produtor/consumidor
struct prodcons {
	sem_t *full, *empty, *mutex;
};

//estrutura que agrega informação de todos os semáforos necessários pelo socps
struct semaphores {
	struct prodcons *main_rest;	// semáforos para acesso ao buffer entre a main e restaurantes
	struct prodcons *rest_driv; // semáforos para acesso ao buffer entre restaurantes e motoristas
	struct prodcons *driv_cli; 	// semáforos para acesso ao buffer entre motoristas e clientes
	sem_t *results_mutex;		// semáforo para exclusão mútua no acesso ao array de resultados
};

/* Função que cria um novo semáforo com nome name e valor inicial igual a
* value. Pode concatenar o resultado da função getuid() a name, para tornar
* o nome único para o processo.
*/
sem_t * semaphore_create(char* name, int value){
    sem_t* sem = sem_open(name,O_CREAT, 0xFFFFFFFF,value);
    if (sem == SEM_FAILED){
     perror("full");
     exit(6);
}
};

/* Função que destroi o semáforo passado em argumento.
*/
void semaphore_destroy(char* name, sem_t* semaphore){
    int semClose = sem_close(semaphore);
    int semUnlink = sem_unlink(name);
    if (semClose == -1){
        perror("sem");
    }
    if (semUnlink == -1){
        perror("sem");
    }
};

/* Função que inicia o processo de produzir, fazendo sem_wait nos semáforos
* corretos da estrutura passada em argumento.
*/
void produce_begin(struct prodcons* pc){   
    sem_wait(pc->empty); 
    sem_wait(pc->mutex); 
};

/* Função que termina o processo de produzir, fazendo sem_post nos semáforos
* corretos da estrutura passada em argumento.
*/
void produce_end(struct prodcons* pc){
    sem_post(pc->mutex); 
    sem_post(pc->full); 
};
    

/* Função que inicia o processo de consumir, fazendo sem_wait nos semáforos
* corretos da estrutura passada em argumento.
*/
void consume_begin(struct prodcons* pc){
    sem_wait(pc->full); 
    sem_wait(pc->mutex);
};

/* Função que termina o processo de consumir, fazendo sem_post nos semáforos
* corretos da estrutura passada em argumento.
*/
void consume_end(struct prodcons* pc){
    sem_post(pc->mutex); 
    sem_post(pc->empty); 
};

/* Função que faz wait a um semáforo.
*/
void semaphore_mutex_lock(sem_t* sem){
    sem_wait(sem) ;
};

/* Função que faz post a um semáforo.
*/
void semaphore_mutex_unlock(sem_t* sem){
    sem_post(sem);
};

