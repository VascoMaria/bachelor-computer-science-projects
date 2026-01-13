#include "inet.h"
#include "data.h"
#include "message-private.h"
#include "zookeeper/zookeeper.h"
struct rtree_t {
    struct sockaddr_in socket;
    int socket_used;
    struct rtree_t* head;
    struct rtree_t* tail;
};


struct message_t* message_init();


extern struct rtree_t *tree;


void child_watcher(zhandle_t *wzh, int type, int state, const char *zpath, void *watcher_ctx);

void my_watcher_func(zhandle_t *zzh, int type, int state, const char *path, void* context);

void zookeeper_conection_start(char *zookeeper_addr, struct rtree_t* tree);

void rtree_connect_server(struct rtree_t* head, struct rtree_t* tail);