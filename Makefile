.PHONY: all, clean

# Disable implicit rules
.SUFFIXES:

# Keep intermediate files
#.PRECIOUS: %.o

CC = gcc
CFLAGS = -Wall -Werror
LDFLAGS =

# Note: -lnsl does not seem to work on Mac OS but will
# probably be necessary on Solaris for linking network-related functions 
#LIBS += -lsocket -lnsl -lrt
LIBS += -lpthread

ifdef SLOW
	CFLAGS+= -DSLOW
endif

ifdef CLIENT_NAME
	NOM_CLIENT="Client_$(CLIENT_NAME)"
	CFLAGS+= -DLOG_FILE=\"Client_$(CLIENT_NAME)/.Client_log.log\" -DCLIENT_FILE=\"Client_$(CLIENT_NAME)/Client_Files/\"
endif

# Source files
SRC_SLAVES = $(wildcard Slaves/*.c)
SRC_CLIENTS = $(wildcard Clients/*.c)
SRC_MASTER = $(wildcard Master/*.c)

# Object files
OBJS_SLAVES = $(SRC_SLAVES:.c=.o)
OBJS_CLIENTS = $(SRC_CLIENTS:.c=.o)
OBJS_MASTER = $(SRC_MASTER:.c=.o)

PROGS = client_exec slave_exec master_exec

.PHONY: clean clean_client clean_client_o clean_slaves clean_master

all: help

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

client_exec: $(OBJS_CLIENTS) 
ifndef NOM_CLIENT
	$(error "le client à besoin d'un nom")
endif
	@mkdir -p "$(NOM_CLIENT)"
	@cp -r ./Clients/Client_Files "$(NOM_CLIENT)/" 
	$(CC) -o ./$(NOM_CLIENT)/client $(LDFLAGS) $^ $(LIBS)
	@$(MAKE) clean_client_o

slave_exec: $(OBJS_SLAVES)
	$(CC) -o ./Slaves/slave $(LDFLAGS) $^ $(LIBS)

master_exec: $(OBJS_MASTER)
	$(CC) -o ./Master/master $(LDFLAGS) $^ $(LIBS)

clean_client_o:
	rm -f ./Clients/*.o 

clean_slaves:
	rm -f ./Slaves/*.o ./Slaves/slave

clean_master:
	rm -f ./Master/*.o ./Master/master

clean_client:
ifndef CLIENT_NAME
	@rm -f -r ./Client_*
else
	@rm -f -r ./$(NOM_CLIENT)
endif

clean: clean_client_o clean_slaves clean_master clean_client

help:
	@echo "\nCommandes du make file:\n"
	@echo "client_exec : Pour créer un client"
	@echo "\tAttention le client_exec prend un nom de client CLIENT_NAME=____"
	@echo "\tRajouter SLOW permet de tester l'interruption du client"
	@echo ""
	@echo "exemple d'appelle : make client_exec CLIENT_NAME=exemple SLOW=1\n\tou encore : make client_exec CLIENT_NAME=exemple"
	@echo ""
	@echo "slave_exec : Pour compiler les slaves."
	@echo ""
	@echo "master_exec : Pour compiler le master."
	@echo ""
	@echo "clean : supprime tous les executable, les objets et les clients."
	@echo "clean_client_o : supprime tous les fichier objet dans le dossier Clients."
	@echo "clean_slaves : supprime tous les fichier objet et l'executable des slaves."
	@echo "clean_master : supprime tous les fichier objet et l'executable du master."
	@echo "clean_client : supprime un client si l'argument CLIENT_NAME=nom_du_client sinon il supprime tous les clients."
	@echo ""