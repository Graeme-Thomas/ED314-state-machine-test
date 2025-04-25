#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include "interactive_manual_test.h"
#include "state_handler_test.h"

// Terminal settings to get character-by-character input
static struct termios old_terminal;
static struct termios new_terminal;

// Initialize terminal for character-by-character input
void init_terminal(void) {
    tcgetattr(STDIN_FILENO, &old_terminal);
    new_terminal = old_terminal;
    new_terminal.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_terminal);
}

// Restore terminal settings
void restore_terminal(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &old_terminal);
}

// Display help screen with controls
void display_help_screen(void) {
    printf("\n==== Interactive State Machine Tester ====\n");
    printf("Press keys to navigate through states:\n");
    printf("  0-9, *, # - Simulate keypad presses\n");
    printf("  h - Show this help\n");
    printf("  q - Quit\n");
    printf("  c - Clear screen\n");
    printf("=========================================\n\n");
}

// Get a single character from user without waiting for Enter
char get_user_input(void) {
    printf("\nEnter key (h for help, q to quit): ");
    fflush(stdout);
    return getchar();
}

// Process user input
void process_input(char input) {
    switch (input) {
        case 'h':
        case 'H':
            display_help_screen();
            break;
        case 'q':
        case 'Q':
            printf("\nExiting interactive test\n");
            exit(0);
            break;
        case 'c':
        case 'C':
            system("clear");
            break;
        // Valid keypad inputs to send to state machine
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case '*':
        case '#':
            printf("\nProcessing key: '%c'\n", input);
            state_machine_handle_key_press(input);
            break;
        default:
            printf("\nInvalid input: '%c'. Only 0-9, *, # are valid keys.\n", input);
            break;
    }
}

// Main interactive test function
void run_interactive_test(void) {
    char input;
    
    // Initialize state machine
    state_machine_init();
    
    // Display initial state and screen
    printf("\n--- INITIAL STATE ---\n");
    printf("Current state: %s\n", state_to_string(state_machine_get_current_state()));
    state_machine_update_display();
    
    // Display help
    display_help_screen();
    
    // Main interactive loop
    while (1) {
        // Get user input
        input = get_user_input();
        
        // Process input
        process_input(input);
        
        // Show current state and screen after processing
        if (input != 'h' && input != 'H' && input != 'c' && input != 'C') {
            printf("\n--- CURRENT STATE ---\n");
            printf("Current state: %s\n", state_to_string(state_machine_get_current_state()));
            state_machine_update_display();
        }
    }
}

// Main entry point - only include if this is the main program
// #ifndef INTERACTIVE_TEST_AS_LIBRARY
// int main(void) {
//     // Initialize terminal for character input
//     init_terminal();
    
//     // Run the interactive test
//     run_interactive_test();
    
//     // Restore terminal (won't actually be reached due to exit() in process_input)
//     restore_terminal();
    
//     return 0;
// }
// #endif