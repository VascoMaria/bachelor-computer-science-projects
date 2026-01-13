
all: tree_server tree_client


tree_server: entry.o data.o sdmessage.pb-c.o message.o network_server.o tree_skel.o tree_server.o 
	gcc -g object/entry.o object/data.o object/tree.o object/sdmessage.pb-c.o object/message.o object/network_server.o object/tree_skel.o object/tree_server.o -o binary/tree_server -g3 -DDEBUG -lrt -lpthread -lprotobuf-c -lzookeeper_mt

tree_client: client-lib.o tree_client.o 
	gcc -g lib/client-lib.o object/tree_client.o -o binary/tree_client -g3 -DDEBUG -lrt -lpthread -lprotobuf-c -lzookeeper_mt

client-lib.o: client_stub.o data.o entry.o network_client.o sdmessage.pb-c.o message.o
	ld -r object/client_stub.o object/data.o object/entry.o object/network_client.o object/sdmessage.pb-c.o object/message.o -o lib/client-lib.o 

sdmessage.pb-c.o: source/sdmessage.pb-c.c 
	gcc -g3 -DDEBUG -g -I include -o object/sdmessage.pb-c.o -c  source/sdmessage.pb-c.c

message.o: source/message.c 
	gcc -g -g3 -DDEBUG -I include -o object/message.o -c  source/message.c

network_server.o: source/network_server.c 
	gcc -g -g3 -DDEBUG -I include -o object/network_server.o -c  source/network_server.c

tree_skel.o: source/tree_skel.c 
	gcc -g -g3 -DDEBUG -I include -o object/tree_skel.o -c  source/tree_skel.c

network_client.o: source/network_client.c 
	gcc -g -g3 -DDEBUG -I include -o object/network_client.o -c  source/network_client.c

client_stub.o: source/client_stub.c 
	gcc -g -g3 -DDEBUG -I include -o object/client_stub.o -c  source/client_stub.c

data.o: source/data.c 
	gcc -g -g3 -DDEBUG -I include -o object/data.o -c  source/data.c

entry.o: source/entry.c 
	gcc -g -g3 -DDEBUG -I include -o object/entry.o -c  source/entry.c

tree_server.o: source/tree_server.c 
	gcc -g -g3 -DDEBUG -I include -o object/tree_server.o -c  source/tree_server.c

tree_client.o: source/tree_client.c 
	gcc -g -g3 -DDEBUG -I include -o object/tree_client.o -c  source/tree_client.c



clean:
	rm -f object/client_stub.o
	rm -f object/data.o
	rm -f object/entry.o
	rm -f object/message.o
	rm -f object/network_client.o
	rm -f object/network_server.o
	rm -f object/tree_client.o
	rm -f object/tree_server.o
	rm -f object/sdmessage.pb-c.o
	rm -f object/tree_skel.o
	rm -f binary/*
	rm -f lib/*
