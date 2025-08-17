#
# In order to execute this "Makefile" just type "make"
#	A. Delis (ad@di.uoa.gr)
#

OBJS 	= mvote.o InvDListImpl.o LinHashImpl.o mfuncImpl.o
SOURCE	= mvote.c InvDListImpl.c LinHashImpl.c mfuncImpl.c
HEADER  = InvDList.h LinHash.h mfunc.h structs.h
OUT  	= myexe
CC	= gcc
FLAGS   = -g -c 
# -g option enables debugging mode 
# -c flag generates object code for separate files

all: $(OBJS)
	$(CC) -g $(OBJS) -o $(OUT)

# create/compile the individual files >>separately<< 
mvote.o: mvote.c
	$(CC) $(FLAGS) mvote.c

InvDListImpl.o: InvDListImpl.c
	$(CC) $(FLAGS) InvDListImpl.c

LinHashImpl.o: LinHashImpl.c
	$(CC) $(FLAGS) LinHashImpl.c

mfuncImpl.o: mfuncImpl.c
	$(CC) $(FLAGS) mfuncImpl.c
# clean house
clean:
	rm -f $(OBJS) $(OUT)

# do a bit of accounting
count:
	wc $(SOURCE) $(HEADER)
