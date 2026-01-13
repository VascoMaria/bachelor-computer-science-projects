
all: tree_server tree_client


tree_server: entry.o data.o sdmessage.pb-c.o message.o network_server.o tree_skel.o tree_server.o 
	gcc -g obj/entry.o obj/data.o obj/tree.o obj/sdmessage.pb-c.o obj/message.o obj/network_server.o obj/tree_skel.o obj/tree_server.o -o binary/tree_server -lrt -lpthread -lprotobuf-c

tree_client: client-lib.o tree_client.o 
	gcc -g lib/client-lib.o obj/tree_client.o -o binary/tree_client -lrt -lpthread -lprotobuf-c

client-lib.o: client_stub.o data.o entry.o network_client.o sdmessage.pb-c.o message.o
	ld -r obj/client_stub.o obj/data.o obj/entry.o obj/network_client.o obj/sdmessage.pb-c.o obj/message.o -o lib/client-lib.o

sdmessage.pb-c.o: src/sdmessage.pb-c.c 
	gcc -g -I include -o obj/sdmessage.pb-c.o -c  src/sdmessage.pb-c.c

message.o: src/message.c 
	gcc -g -I include -o obj/message.o -c  src/message.c

network_server.o: src/network_server.c 
	gcc -g -I include -o obj/network_server.o -c  src/network_server.c

tree_skel.o: src/tree_skel.c 
	gcc -g -I include -o obj/tree_skel.o -c  src/tree_skel.c

network_client.o: src/network_client.c 
	gcc -g -I include -o obj/network_client.o -c  src/network_client.c

client_stub.o: src/client_stub.c 
	gcc -g -I include -o obj/client_stub.o -c  src/client_stub.c

data.o: src/data.c 
	gcc -g -I include -o obj/data.o -c  src/data.c

entry.o: src/entry.c 
	gcc -g -I include -o obj/entry.o -c  src/entry.c

tree_server.o: src/tree_server.c 
	gcc -g -I include -o obj/tree_server.o -c  src/tree_server.c

tree_client.o: src/tree_client.c 
	gcc -g -I include -o obj/tree_client.o -c  src/tree_client.c



clean:
	rm -f obj/client_stub.o
	rm -f obj/data.o
	rm -f obj/entry.o
	rm -f obj/message.o
	rm -f obj/network_client.o
	rm -f obj/network_server.o
	rm -f obj/tree_client.o
	rm -f obj/tree_server.o
	rm -f obj/sdmessage.pb-c.o
	rm -f obj/tree_skel.o
	rm -f binary/*
