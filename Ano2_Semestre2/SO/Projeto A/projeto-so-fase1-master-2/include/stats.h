#include <stdio.h>
#include <stdlib.h> 
#include <time.h>
#include <main.h>

struct request {
    struct tm client_time;
    struct tm driver_time;
    struct tm rest_time;
    struct tm created_time;
};


void process_statistics (char* process_name, size_t* rest_number, int* requests_number, FILE* file);

void request_statistics (char* file_name, struct main_data* data, struct request* request, int i);

void set_time( struct tm time);