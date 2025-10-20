CC = gcc
CFLAGS = -Wall -Werror -pthread
TARGET = shell

all: $(TARGET)

$(TARGET): bus.c
	$(CC) $(CFLAGS) -o $(TARGET) bus.c # Make Completed


clean:
	rm -f $(TARGET) # Clean Completed
