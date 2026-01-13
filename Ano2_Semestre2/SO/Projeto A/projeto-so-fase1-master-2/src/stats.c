#include <stdio.h>
#include <stdlib.h>  
#include <time.h>
#include <main.h>

struct request {
    struct tm* client_time;
    struct tm* driver_time;
    struct tm* rest_time;
    struct tm* created_time;   
    
    struct timeval client_sec;
    struct timeval driver_sec;
    struct timeval rest_sec;
    struct timeval created_sec;
    
};



void process_statistics (char* process_name, size_t* rest_number, int* requests_number, FILE* file){
    fprint(file,  "      O %s com o número %s processou: %s\n", process_name, rest_number, requests_number);
};

void request_statistics (char* file_name, struct main_data* data, struct request* request, int i){

    FILE* file;
    file = fopen(file_name, "w"); 

    fprint(file, "Request Statics: \n");
    fprint(file, "Request: %s \n", data->results[i].id);
    fprint(file, "Status: %s \n", data->results[i].status);
    fprint(file, "Restaurant id: %s \n", data->results[i].requested_rest);
    fprint(file, "Driver id: %s \n", data->results[i].receiving_driver);
    fprint(file, "Client id: %s \n", data->results[i].receiving_client);

    char create_time [100];    
    strftime(create_time, strlen(create_time), "%F %T", request->created_time);
    fprint(file, "Created: %s\n", create_time);

    char rest_time [100];    
    strftime(rest_time, strlen(rest_time), "%F %T", request->rest_time);
    fprint(file, "Restaurant time: %s\n", rest_time);

    char driver_time [100];    
    strftime(driver_time, strlen(driver_time), "%F %T", request->driver_time);
    fprint(file, "Driver time: %s\n", driver_time);

    char client_time [100];    
    strftime(rest_time, strlen(client_time), "%F %T", request->client_time);
    fprint(file, "Client time: %s\n", client_time);

    int total_hour = request->client_time.tm_hour - request->created_time.tm_hour;
    int total_min = request->client_time.tm_min - request->created_time.tm_min;
    int total_sec = request->client_time.tm_sec - request->created_time.tm_sec;

    if (total_hour != 0)
    {
        fprint(file, "Total time: %s:%s:%s \n", total_hour, total_min, total_sec);
    }
    else if (total_min != 0)
    {
        fprint(file, "Total time: %s:%s \n", total_min, total_sec);
    } 
    else 
    {
        fprint(file, "Total time: %s \n", total_sec);
    }
    
};

void set_time(struct tm* time, struct timeval sec){
    time_t timer;
    time = localtime(&timer);

};