CC=gcc
CFLAGS=-c -Wall
LDFLAGS=
SOURCES= main.c day1.c
OBJECTS=$(SOURCES:.c=.o)

# pull in **existing** .o files
-include $(OBJECTS:.o=.d)

day1: day1.c main.c
	$(CC) $(LDFLAGS) day1.c main.c -o day1

day2:
	$(CC) $(LDFLAGS) d2 main.c -o day2
	
clean:
	rm -rf $(OBJECTS) $(EXECUTABLE) *.d
