#include "inet.h"
#include "data.h"
#include "zookeeper/zookeeper.h"

struct zoo_info{

    zhandle_t *zh; //ligação ao ZooKeeper
    int is_connected; // 1 se o servidor esta ligado ao zookeeper
                      // caso contrario não esta ligado ao zookeeper

};

struct server_info{
    
    struct sockaddr_in socket; 
    int socket_used;
    struct server_info* next_server; // outro servidor

};

void child_watcher(zhandle_t *wzh, int type, int state, const char *zpath, void *watcher_ctx);

void my_watcher_func(zhandle_t *zzh, int type, int state, const char *path, void* context);

int zookeeper_conection_start(char *zookeeper_addr, char* port);
