#define INTERACTIVE_TEST_AS_LIBRARY
#include "interactive_manual_test.h"

int main(void) {
    // Initialize terminal for character input
    init_terminal();
    
    // Run the interactive test
    run_interactive_test();
    
    // Restore terminal (won't actually be reached due to exit() in process_input)
    restore_terminal();
    
    return 0;
}