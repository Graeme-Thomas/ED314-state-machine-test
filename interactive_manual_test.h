#ifndef INTERACTIVE_MANUAL_TEST_H
#define INTERACTIVE_MANUAL_TEST_H

#include "state_handler_test.h"

// Run the interactive state machine test
void run_interactive_test(void);

// Display the current state and available commands
void display_help_screen(void);

// Get a single character input from the user
char get_user_input(void);

// Process the user input and update the state machine
void process_input(char input);

// Terminal handling functions
void init_terminal(void);
void restore_terminal(void);

#endif /* INTERACTIVE_MANUAL_TEST_H */