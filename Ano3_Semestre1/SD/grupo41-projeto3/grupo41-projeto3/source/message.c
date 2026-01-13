/**
 * Bruno Raimundo 56322
 * Vasco Maria 56374
*/

#include "message-private.h"
#include "sdmessage.pb-c.h"

struct message_t* create_message()
{
    struct message_t* msg = (struct message_t * ) malloc(sizeof(struct message_t));
    if (msg == NULL){
        printf("Erro ao alocar memoria para a mensagem\n");
        return NULL;
    }
    message_t__init(&msg->message);
    if (msg == NULL)
    {
        printf("Erro ao criar mensagem\n");
        return NULL;
    }
    return msg;
};