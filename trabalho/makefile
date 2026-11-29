CFLAGS = -g -Wall
CC = gcc 

all: cliente servidor lb maestro monitor

cliente: headers/defs.h objs/cliente.o objs/continua.o  objs/cliente_main.o
	$(CC) -o cliente objs/cliente.o objs/continua.o  objs/cliente_main.o

servidor: headers/defs.h objs/servidor.o objs/continua.o objs/servidor_main.o objs/tabela_servs.o
	$(CC) -o servidor objs/servidor.o objs/continua.o objs/servidor_main.o objs/tabela_servs.o

lb: headers/defs.h objs/cliente.o objs/servidor.o objs/continua.o objs/lb.o objs/lb_main.o objs/tabela_servs.o
	$(CC) -o lb objs/cliente.o objs/servidor.o objs/continua.o objs/lb.o objs/lb_main.o objs/tabela_servs.o

maestro: objs/maestro_main.o objs/continua.o objs/tabela_servs.o 
	$(CC) -o maestro objs/maestro_main.o objs/continua.o objs/tabela_servs.o

monitor: objs/monitor_main.o objs/continua.o objs/tabela_servs.o objs/cliente.o
	$(CC) -o monitor objs/monitor_main.o objs/continua.o objs/tabela_servs.o objs/cliente.o

teste_tab: headers/defs.h objs/teste_tab.o objs/tabela_servs.o
	$(CC) -o teste_tab objs/teste_tab.o objs/tabela_servs.o


# Compilando mains
objs/cliente_main.o: mains/cliente_main.c
	$(CC) -c $(CFLAGS) -o objs/cliente_main.o mains/cliente_main.c

objs/servidor_main.o: mains/servidor_main.c
	$(CC) -c $(CFLAGS) -o objs/servidor_main.o mains/servidor_main.c

objs/lb_main.o: mains/lb_main.c 
	$(CC) -c $(CFLAGS) -o objs/lb_main.o mains/lb_main.c

objs/maestro_main.o: mains/maestro_main.c
	$(CC) -c $(CFLAGS) -o objs/maestro_main.o mains/maestro_main.c

objs/monitor_main.o: mains/monitor_main.c
	$(CC) -c $(CFLAGS) -o objs/monitor_main.o mains/monitor_main.c

objs/teste_tab.o: mains/teste_tab.c
	$(CC) -c $(CFLAGS) -o objs/teste_tab.o mains/teste_tab.c


# Compilando srcs
objs/cliente.o: headers/cliente.h srcs/cliente.c
	$(CC) -c $(CFLAGS) -o objs/cliente.o srcs/cliente.c

objs/continua.o: headers/continua.h srcs/continua.c
	$(CC) -c $(CFLAGS) -o objs/continua.o srcs/continua.c

objs/lb.o: headers/lb.h srcs/lb.c
	$(CC) -c $(CFLAGS) -o objs/lb.o srcs/lb.c

objs/servidor.o: headers/servidor.h srcs/servidor.c
	$(CC) -c $(CFLAGS) -o objs/servidor.o srcs/servidor.c

objs/tabela_servs.o: headers/tabela_servs.h srcs/tabela_servs.c
	$(CC) -c $(CFLAGS) -o objs/tabela_servs.o srcs/tabela_servs.c

clean:
	-rm -f objs/*.o

purge: clean
	-rm -f cliente servidor lb teste_tab maestro monitor