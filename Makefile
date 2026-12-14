CC     = gcc
CFLAGS = -Wall -Wextra -I.
TARGET = seq_finder

SRCS = main.c \
       cli.c \
       core.c \
       data_structs/str_table.c \
       data_structs/sequence_struct.c \
       data_structs/sequence_array.c

OBJS = $(SRCS:.c=.o)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

