CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = board_app
SRCS = main.c module1.c module2.c module3.c module4.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c task.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	del /Q *.o $(TARGET).exe 2>nul || rm -f *.o $(TARGET) $(TARGET).exe
