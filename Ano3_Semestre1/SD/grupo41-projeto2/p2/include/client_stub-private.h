#include "inet.h"
#include "data.h"
#include "message-private.h"
struct rtree_t {
    struct sockaddr_in socket;
    int socket_used;
};

struct message_t* message_init();

extern struct rtree_t *tree;