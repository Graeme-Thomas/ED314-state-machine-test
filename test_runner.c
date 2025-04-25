#include <stdio.h>
#include <assert.h>
#include "state_handler_test.h"

// Test case structure
typedef struct {
    char key;                // Simulated key press
    State_t expected_state;  // Expected state after key press
    const char* description; // Description of what this step tests
} TestCase;

// Run a single test case
void run_test_case(char key, State_t expected_state, const char* description) {
    printf("\n--- Testing: %s ---\n", description);
    printf("Simulating key press: '%c'\n", key);
    
    state_machine_handle_key_press(key); // Simulate key press
    state_machine_update_display();      // Show display output
    
    State_t actual_state = state_machine_get_current_state();
    printf("Expected state: %s, Actual state: %s\n",
           state_to_string(expected_state),
           state_to_string(actual_state));
    
    assert(actual_state == expected_state); // Verify state transition
}

// Run a sequence of test cases
void run_test_sequence(TestCase* test_cases, int num_cases) {
    printf("\n=== Running test sequence with %d steps ===\n", num_cases);
    
    for (int i = 0; i < num_cases; i++) {
        printf("\nStep %d:\n", i + 1);
        run_test_case(test_cases[i].key, test_cases[i].expected_state, test_cases[i].description);
    }
    
    printf("\n=== Test sequence completed successfully! ===\n");
}

// Test navigation paths from the table
void test_navigation_table(void) {
    state_machine_init(); // Initialize state machine to default state
    
    printf("\n\n*** TESTING NAVIGATION PATHS FROM TABLE ***\n\n");
    
    TestCase navigation_tests[] = {
        // Base navigation tests
        {'0', STATE_DEFAULT_PAGE, "Default page (0 key)"},
        {'1', STATE_DISPLAY_PAGE_1, "Display page 1 (1 key)"},
        {'2', STATE_DISPLAY_PAGE_2, "Display page 2 (2 key)"},
        {'3', STATE_DISPLAY_PAGE_3, "Display page 3 (3 key)"},
        {'*', STATE_MENU_LEVEL_1, "Enter Menu 1 (* key)"},
        
        // Load switch tests
        {'1', STATE_MENU_LOAD_SWITCH, "Load switch menu (* > 1)"},
        {'1', STATE_LOAD_ON_SELECTED, "Load on selected (* > 1 > 1)"},
        {'*', STATE_DEFAULT_PAGE, "Confirm load on (* key)"},
        
        // Go back to menu and test load off
        {'*', STATE_MENU_LEVEL_1, "Enter Menu 1 again"},
        {'1', STATE_MENU_LOAD_SWITCH, "Load switch menu again"},
        {'2', STATE_LOAD_OFF_SELECTED, "Load off selected (* > 1 > 2)"},
        {'*', STATE_DEFAULT_PAGE, "Confirm load off (* key)"},
        
        // Menu 2 tests
        {'*', STATE_MENU_LEVEL_1, "Enter Menu 1 again"},
        {'2', STATE_MENU_LEVEL_2, "Enter Menu 2 (* > 2)"},
        
        // Unit count tests
        {'1', STATE_MENU_UNIT_COUNT, "Unit count menu (* > 2 > 1)"},
        {'1', STATE_UNIT_COUNT_ON_CONFIRM, "Count on selected (* > 2 > 1 > 1)"},
        {'*', STATE_DEFAULT_PAGE, "Confirm count on (* key)"},
        
        // Go back and test count off
        {'*', STATE_MENU_LEVEL_1, "Enter Menu 1 again"},
        {'2', STATE_MENU_LEVEL_2, "Enter Menu 2 again"},
        {'1', STATE_MENU_UNIT_COUNT, "Unit count menu again"},
        {'2', STATE_UNIT_COUNT_OFF_CONFIRM, "Count off selected (* > 2 > 1 > 2)"},
        {'*', STATE_DEFAULT_PAGE, "Confirm count off (* key)"},
        
        // Add units test
        {'*', STATE_MENU_LEVEL_1, "Enter Menu 1 again"},
        {'2', STATE_MENU_LEVEL_2, "Enter Menu 2 again"},
        {'2', STATE_MENU_ADD_UNITS_INPUT, "Add units input (* > 2 > 2)"},
        {'1', STATE_MENU_ADD_UNITS_INPUT, "Enter digit 1"},
        {'2', STATE_MENU_ADD_UNITS_INPUT, "Enter digit 2"},
        {'3', STATE_MENU_ADD_UNITS_INPUT, "Enter digit 3"},
        {'*', STATE_DEFAULT_PAGE, "Confirm add units (* key)"}
    };
    
    run_test_sequence(navigation_tests, sizeof(navigation_tests) / sizeof(TestCase));
}

// Test cancel/back functionality
void test_cancel_functionality(void) {
    state_machine_init(); // Initialize state machine
    
    printf("\n\n*** TESTING CANCEL/BACK FUNCTIONALITY ***\n\n");
    
    TestCase cancel_tests[] = {
        // Test cancel from each menu level
        {'*', STATE_MENU_LEVEL_1, "Enter Menu 1"},
        {'#', STATE_DEFAULT_PAGE, "Cancel from Menu 1 (# key)"},
        
        {'*', STATE_MENU_LEVEL_1, "Enter Menu 1 again"},
        {'1', STATE_MENU_LOAD_SWITCH, "Load switch menu"},
        {'#', STATE_MENU_LEVEL_1, "Cancel from Load Switch menu (# key)"},
        
        {'2', STATE_MENU_LEVEL_2, "Enter Menu 2"},
        {'#', STATE_MENU_LEVEL_1, "Cancel from Menu 2 (# key)"},
        
        {'2', STATE_MENU_LEVEL_2, "Enter Menu 2 again"},
        {'2', STATE_MENU_ADD_UNITS_INPUT, "Add units input"},
        {'1', STATE_MENU_ADD_UNITS_INPUT, "Enter digit 1"},
        {'#', STATE_MENU_LEVEL_2, "Cancel from Add units (# key)"}
    };
    
    run_test_sequence(cancel_tests, sizeof(cancel_tests) / sizeof(TestCase));
}

int main() {
    printf("=== State Machine Test Suite ===\n");
    
    // Run test cases
    test_navigation_table();
    test_cancel_functionality();
    
    printf("\n=== All tests completed successfully! ===\n");
    return 0;
}

