#include <stdio.h>
#include <stdlib.h>   
#include <time.h>
#include <sys\timeb.h>

/*

 */
 

void regist (char* command, char* argumment, FILE* file){

  time_t timer;
  struct tm *horarioLocal;
 

  time(&timer); // Obtem informações de data e hora
  horarioLocal = localtime(&timer); // Converte a hora atual para a hora local

  int dia = horarioLocal->tm_mday;
  int mes = horarioLocal->tm_mon + 1;
  int ano = horarioLocal->tm_year + 1900;

  int hora = horarioLocal->tm_hour;
  int min  = horarioLocal->tm_min;
  int sec  = horarioLocal->tm_sec;

    
    fprint(file,  "%s-%s-%s %s:%s:%s %s %s\n", ano, mes, dia, hora, min, sec, command, argumment );
}
