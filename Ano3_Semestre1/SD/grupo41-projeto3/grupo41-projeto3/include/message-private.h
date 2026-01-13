#ifndef _MESSAGE_PRIVATE_H
#define _MESSAGE_PRIVATE_H


#include "inet.h"
#include "sdmessage.pb-c.h"

struct message_t{
  MessageT message;
};

struct message_t* create_message();


struct request_t {
  int op_n;                       // o número da operação
  int op;                         // a operação a executar. op=0 se for um delete, op=1 se for um put
  char *key;                      // a chave a remover ou adicionar
  struct data_t *data;            // os dados a adicionar em caso de put, ou NULL em caso de delete
  struct request_t *next_request; // próximo pedido a executar
  struct message_t *message;      // mensagem de escrita
};




#endif