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

ifdef CLIENT_VAL
	NOM_CLIENT="Client_$(CLIENT_VAL)"
	CFLAGS+= -DLOG_FILE=\"Client_$(CLIENT_VAL)/.Client_log.log\" -DCLIENT_FILE=\"Client_$(CLIENT_VAL)/Client_Files/\"
endif
SRC_SERVEUR = $(wildcard Serveur/*.c)
SRC_CLIENTS = $(wildcard Clients/*.c)
OBJS_SERVEUR =$(SRC_SERVEUR:.c=.o)
OBJS_ClIENTS =$(SRC_CLIENTS:.c=.o)

PROGS = client_exec serveur_exec

.PHONY: clean_client clean_client_o clean_serveur clean

all: $(PROGS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

client_exec : $(OBJS_ClIENTS) 
ifndef NOM_CLIENT
	$(error "le client à besoin d'un nom");
endif
	@mkdir -p "$(NOM_CLIENT)"
	@cp -r ./Clients/Client_Files "$(NOM_CLIENT)/" 
	$(CC) -o ./$(NOM_CLIENT)/client $(LDFLAGS) $^ $(LIBS)
	@$(MAKE) clean_client_o
	

serveur_exec : $(OBJS_SERVEUR)
	@echo $(SRC_SERVEUR)
	@echo $(OBJS_SERVEUR)
	$(CC) -o ./Serveur/serveur $(LDFLAGS) $^ $(LIBS)

clean_client_o:
	rm -f  ./Clients/*.o 

clean_serveur:
	rm -f ./Serveur/*.o ./Serveur/serveur

clean:clean_client_o clean_serveur

clean_client :
ifndef CLIENT_VAL
	@rm -f -r ./Client_*
else
	@rm -f -r ./$(NOM_CLIENT)
endif

