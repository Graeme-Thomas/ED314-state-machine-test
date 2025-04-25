// state_handler_test.h
#ifndef STATE_HANDLER_TEST_H
#define STATE_HANDLER_TEST_H

#include <stdint.h>
#include <stdbool.h>

// Define the states enum
typedef enum {
    STATE_DEFAULT_PAGE,
    STATE_DISPLAY_PAGE_1,
    STATE_DISPLAY_PAGE_2,
    STATE_DISPLAY_PAGE_3,
    STATE_MENU_LEVEL_1,
    STATE_MENU_LOAD_SWITCH,
    STATE_LOAD_ON_SELECTED,
    STATE_LOAD_OFF_SELECTED,
    STATE_MENU_LEVEL_2,
    STATE_MENU_UNIT_COUNT,
    STATE_UNIT_COUNT_ON_CONFIRM,
    STATE_UNIT_COUNT_OFF_CONFIRM,
    STATE_MENU_ADD_UNITS_INPUT
} State_t;

// Mock helper functions and types needed for tests
const char* state_to_string(State_t state);

// Initialize the state machine
void state_machine_init(void);

// Handle key press events and perform state transitions
void state_machine_handle_key_press(char key);

// Get the current state
State_t state_machine_get_current_state(void);

// Get the previous state
State_t state_machine_get_previous_state(void);

// Add units input functions
void state_machine_add_digit_to_input(char digit);
void state_machine_process_units_input(void);
void state_machine_clear_units_input(void);
char* state_machine_get_units_input(void);

// Load control functions
void state_machine_set_load_on(void);
void state_machine_set_load_off(void);

// Update screen based on current state (for test output)
void state_machine_update_display(void);

#endif /* STATE_HANDLER_TEST_H */
