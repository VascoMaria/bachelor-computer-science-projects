#ifndef _MESSAGE_PRIVATE_H
#define _MESSAGE_PRIVATE_H


#include "inet.h"
#include "sdmessage.pb-c.h"

struct message_t{
  MessageT message;
};

struct message_t* create_message();


#endif