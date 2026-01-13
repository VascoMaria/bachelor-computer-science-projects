bin = bin
inc = include
obj = obj
src = src

main.o =

OBJETOS = memory.o main.o client.o driver.o restaurant.o process.o


magnaeats: $(OBJETOS)
	gcc -I $(inc) $(addprefix $(obj)/,$(OBJETOS)) -o bin/magnaeats

main.o: 
	gcc -I include -o ${obj}/main.o -c  ${src}/main.c

process.o: 
	gcc -I include -o ${obj}/process.o -c ${src}/process.c 

memory.o:  
	gcc -I include/ -o obj/memory.o -c src/memory.c  

client.o:  
	gcc -I include -o ${obj}/client.o -c  ${src}/client.c 

driver.o:  
	gcc -I include -o ${obj}/driver.o -c ${src}/driver.c 

restaurant.o:  
	gcc -I include -o ${obj}/restaurant.o -c  ${src}/restaurant.c 

clean:
	rm obj/* && rm bin/*