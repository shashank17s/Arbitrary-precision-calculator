apc.out : main.o APC.o apc_list.o validation.o
	gcc -o apc.out main.o APC.o apc_list.o validation.o

main.o : main.c header.h
	gcc -c main.c

APC.o : APC.c header.h
	gcc -c APC.c

apc_list.o : apc_list.c header.h
	gcc -c apc_list.c

validation.o : validation.c header.h
	gcc -c validation.c

clean:
	rm -f *.o apc.out