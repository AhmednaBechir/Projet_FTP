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

SRC_SERVEUR = $(wildcard Serveur/*.c);
SRC_CLIENTS = $(wildcard Clients_folder/*.c)
OBJS_SERVEUR =$(SRC_SERVEUR:.c=.o)
OBJS_ClIENTS =$(SRC_CLIENTS:.c=.o)

PROGS = client_exec serveur_exec


all: $(PROGS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

client_exec : $(OBJS_ClIENTS) 
	$(CC) -o ./Clients_folder/client $(LDFLAGS) $^ $(LIBS)

serveur_exec : $(OBJS_SERVEUR)
	@echo $(SRC_SERVEUR)
	@echo $(OBJS_SERVEUR)
	$(CC) -o ./Serveur/serveur $(LDFLAGS) $^ $(LIBS)

clean:
	rm -f ./Clients_folder/client ./Serveur/serveur ./Clients_folder/*.o ./Serveur/*.o
