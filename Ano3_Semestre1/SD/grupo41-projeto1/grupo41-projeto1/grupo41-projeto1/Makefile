
all: test_data test_entry test_tree


test_data: data.o test_data.o 
	gcc object/data.o object/test_data.o -o binary/test_data -lrt -lpthread

test_entry: data.o  entry.o test_entry.o
	gcc object/data.o object/entry.o object/test_entry.o -o binary/test_entry -lrt -lpthread

test_tree: data.o  entry.o tree.o test_tree.o
	gcc object/data.o object/entry.o object/tree.o object/test_tree.o -o binary/test_tree -lrt -lpthread

data.o: src/data.c 
	gcc -I include -o object/data.o -c  src/data.c

entry.o: src/entry.c 
	gcc -I include -o object/entry.o -c  src/entry.c

tree.o: src/tree.c 
	gcc -I include -o object/tree.o -c  src/tree.c

test_tree.o: src/test_tree.c 
	gcc -I include -o object/test_tree.o -c  src/test_tree.c

test_data.o: src/test_data.c 
	gcc -I include -o object/test_data.o -c  src/test_data.c

test_entry.o: src/test_entry.c 
	gcc -I include -o object/test_entry.o -c  src/test_entry.c

serialization.o : src/serialization.c
	gcc -I include -o object/serialization.o -c  src/serialization.c


clean:
	rm -f object/*.o
	rm -f binary/*
