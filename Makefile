# Makefile for state handler tests
CC = gcc
CFLAGS = -Wall -Werror -g

all: state_handler_test interactive_test

state_handler_test: state_handler_test.c test_runner.c
	$(CC) $(CFLAGS) -o state_handler_test state_handler_test.c test_runner.c

interactive_test: interactive_main.c interactive_manual_test.c state_handler_test.c
	$(CC) $(CFLAGS) -DINTERACTIVE_TEST_AS_LIBRARY -o interactive_test interactive_main.c interactive_manual_test.c state_handler_test.c

clean:
	rm -f state_handler_test interactive_test *.o

