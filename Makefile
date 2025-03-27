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

SRC_SERVEUR = $(wildcard Serveur/*.c)
SRC_CLIENTS = $(wildcard Clients/*.c)
OBJS_SERVEUR =$(SRC_SERVEUR:.c=.o)
OBJS_ClIENTS =$(SRC_CLIENTS:.c=.o)

PROGS = client_exec serveur_exec
ifdef CLIENT_VAL
	NOM_CLIENT="Client_$(CLIENT_VAL)"
endif


all: $(PROGS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

client_exec : $(OBJS_ClIENTS) 

	@mkdir -p "$(NOM_CLIENT)"
	@cp ./Clients/.Client_log.log "$(NOM_CLIENT)/"
	@cp -r ./Clients/Client_Files "$(NOM_CLIENT)/" 
	$(CC) -o ./$(NOM_CLIENT)/client $(LDFLAGS) $^ $(LIBS)

	

serveur_exec : $(OBJS_SERVEUR)
	@echo $(SRC_SERVEUR)
	@echo $(OBJS_SERVEUR)
	$(CC) -o ./Serveur/serveur $(LDFLAGS) $^ $(LIBS)

clean_client_o:
	rm -f  ./Clients/*.o ./Serveur/*.o 

clean_serveur:
	rm -f ./Clients/client ./Serveur/serveur

clean:clean_client_o clean_serveur

clean_client :
ifndef CLIENT_VAL
	@rm -f -r ./Client_*
else
	@rm -f -r ./$(NOM_CLIENT)
endif

