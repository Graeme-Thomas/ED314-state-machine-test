// state_handler_test.c
#include "state_handler_test.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Mock external variables that would come from hardware
float calculated_vrms = 230.5;
float calculated_irms = 500.0;
float calculated_phase = 0.123;
float apparent_power = 115.25;
float real_power = 110.0;
float reactive_power = 35.0;
float power_factor = 0.956;
float energypday = 2640.0;
int maxpower = 250;
float unitsleft = 5000.0;

// Mock GPIO pins
#define GPIO_PIN_SET 1
#define GPIO_PIN_RESET 0
typedef int GPIO_PinState;
#define GPIOA NULL
#define GPIO_PIN_7 7

// State variables
static State_t currentState = STATE_DEFAULT_PAGE;
static State_t previousState = STATE_DEFAULT_PAGE;
static char units_input_buffer[32] = {0};
static int units_input_index = 0;

// Helper function to convert state enum to string for test output
const char* state_to_string(State_t state) {
    switch(state) {
        case STATE_DEFAULT_PAGE: return "DEFAULT_PAGE";
        case STATE_DISPLAY_PAGE_1: return "DISPLAY_PAGE_1";
        case STATE_DISPLAY_PAGE_2: return "DISPLAY_PAGE_2";
        case STATE_DISPLAY_PAGE_3: return "DISPLAY_PAGE_3";
        case STATE_MENU_LEVEL_1: return "MENU_LEVEL_1";
        case STATE_MENU_LOAD_SWITCH: return "MENU_LOAD_SWITCH";
        case STATE_LOAD_ON_SELECTED: return "LOAD_ON_SELECTED";
        case STATE_LOAD_OFF_SELECTED: return "LOAD_OFF_SELECTED";
        case STATE_MENU_LEVEL_2: return "MENU_LEVEL_2";
        case STATE_MENU_UNIT_COUNT: return "MENU_UNIT_COUNT";
        case STATE_UNIT_COUNT_ON_CONFIRM: return "UNIT_COUNT_ON_CONFIRM";
        case STATE_UNIT_COUNT_OFF_CONFIRM: return "UNIT_COUNT_OFF_CONFIRM";
        case STATE_MENU_ADD_UNITS_INPUT: return "MENU_ADD_UNITS_INPUT";
        default: return "UNKNOWN_STATE";
    }
}

// Mock HAL functions
unsigned int HAL_GetTick(void) {
    return 0; // Just return 0 for testing
}

// OLED display simulation functions using printf
void oled_default_page(void) {
    printf("----- Default Page -----\n");
    printf("Apparent: %04dVA\n", (int)apparent_power);
    printf("Energy/d: %dWh\n", (int)energypday);
    printf("Units: %.3fkWh\n", unitsleft);
    printf("-----------------------\n");
}

void oled_display_page_1(void) {
    printf("----- Display Page 1 -----\n");
    printf("Voltage: %.1fV\n", calculated_vrms);
    printf("Current: %dmA\n", (int)calculated_irms);
    printf("Phase: %.3fRad\n", calculated_phase);
    printf("--------------------------\n");
}

void oled_display_page_2(void) {
    printf("----- Display Page 2 -----\n");
    printf("Real: %dW\n", (int)real_power);
    printf("Reactive: %dVAR\n", (int)reactive_power);
    printf("PowerFact: %.3f\n", power_factor);
    printf("--------------------------\n");
}

void oled_display_page_3(void) {
    printf("----- Display Page 3 -----\n");
    printf("12:34:56 23/04/25\n"); // Mock time/date for testing
    printf("Max power: %dW\n", maxpower);
    printf("Min Units: %.3fkWh\n", 1.0f);
    printf("--------------------------\n");
}

void oled_menu_level_1(void) {
    printf("----- Menu Level 1 -----\n");
    printf("Menu(Lv1 1):\n");
    printf("1: Load On/Off\n");
    printf("2: manage Units\n");
    printf("------------------------\n");
}

void oled_menu_level_2(void) {
    printf("----- Menu Level 2 -----\n");
    printf("Menu(Lv1 2):\n");
    printf("1: Count On/Off\n");
    printf("2: Add Units\n");
    printf("------------------------\n");
}

void oled_menu_load_switch(void) {
    printf("----- Load Switch Menu -----\n");
    printf("Load on/off\n");
    printf("1=ON 2=OFF\n");
    printf("'*' to confirm\n");
    printf("----------------------------\n");
}

void oled_load_on_selected(void) {
    printf("----- Load On Selected -----\n");
    printf("Load on/off\n");
    printf("1=ON# 2=OFF\n");
    printf("'*' to confirm\n");
    printf("----------------------------\n");
}

void oled_load_off_selected(void) {
    printf("----- Load Off Selected -----\n");
    printf("Load on/off\n");
    printf("1=ON 2=OFF#\n");
    printf("'*' to confirm\n");
    printf("-----------------------------\n");
}

void oled_menu_unit_count(void) {
    printf("----- Unit Count Menu -----\n");
    printf("Unit Count on/off\n");
    printf("1=ON 2=OFF\n");
    printf("'*' to confirm\n");
    printf("--------------------------\n");
}

void oled_unit_count_on_confirm(void) {
    printf("----- Unit Count On Selected -----\n");
    printf("Unit Count on/off\n");
    printf("1=ON# 2=OFF\n");
    printf("'*' to confirm\n");
    printf("---------------------------------\n");
}

void oled_unit_count_off_confirm(void) {
    printf("----- Unit Count Off Selected -----\n");
    printf("Unit Count on/off\n");
    printf("1=ON 2=OFF#\n");
    printf("'*' to confirm\n");
    printf("----------------------------------\n");
}

void oled_menu_add_units_input(void) {
    printf("----- Add Units Menu -----\n");
    printf("Units to add: %s\n", units_input_buffer[0] ? units_input_buffer : "0");
    printf("Press '*' to add\n");
    printf("-------------------------\n");
}

// Mock GPIO functions
void HAL_GPIO_WritePin(void* GPIOx, uint16_t GPIO_Pin, int PinState) {
    printf("GPIO Action: Pin PA%d set to %s\n", 
           GPIO_Pin, 
           PinState == GPIO_PIN_SET ? "ON" : "OFF");
}

void state_machine_init(void) {
    currentState = STATE_DEFAULT_PAGE;
    previousState = STATE_DEFAULT_PAGE;
    memset(units_input_buffer, 0, sizeof(units_input_buffer));
    units_input_index = 0;
}

// Core state machine function based on state_handler_hardware.txt
void state_machine_handle_key_press(char key) {
    previousState = currentState;
    
    printf("Key pressed: '%c', Current state: %s\n", key, state_to_string(currentState));
    
    switch (currentState) {
    case STATE_DEFAULT_PAGE:
        switch (key) {
        case '0':
            // Stay in Default Page
            break;
        case '1':
            currentState = STATE_DISPLAY_PAGE_1;
            break;
        case '2':
            currentState = STATE_DISPLAY_PAGE_2;
            break;
        case '3':
            currentState = STATE_DISPLAY_PAGE_3;
            break;
        case '*':
            currentState = STATE_MENU_LEVEL_1;
            break;
        }
        break;

    case STATE_DISPLAY_PAGE_1:
        switch (key) {
        case '0':
            currentState = STATE_DEFAULT_PAGE;
            break;
        case '1':
            // Stay in Display Page 1
            break;
        case '2':
            currentState = STATE_DISPLAY_PAGE_2;
            break;
        case '3':
            currentState = STATE_DISPLAY_PAGE_3;
            break;
        case '*':
            currentState = STATE_MENU_LEVEL_1;
            break;
        }
        break;

    case STATE_DISPLAY_PAGE_2:
        switch (key) {
        case '0':
            currentState = STATE_DEFAULT_PAGE;
            break;
        case '1':
            currentState = STATE_DISPLAY_PAGE_1;
            break;
        case '2':
            // Stay in Display Page 2
            break;
        case '3':
            currentState = STATE_DISPLAY_PAGE_3;
            break;
        case '*':
            currentState = STATE_MENU_LEVEL_1;
            break;
        }
        break;
        
    case STATE_DISPLAY_PAGE_3:
        switch (key) {
        case '0':
            currentState = STATE_DEFAULT_PAGE;
            break;
        case '1':
            currentState = STATE_DISPLAY_PAGE_1;
            break;
        case '2':
            currentState = STATE_DISPLAY_PAGE_2;
            break;
        case '3':
            // Stay in Display Page 3
            break;
        case '*':
            currentState = STATE_MENU_LEVEL_1;
            break;
        }
        break;

    case STATE_MENU_LEVEL_1:
        switch (key) {
        case '1':
            currentState = STATE_MENU_LOAD_SWITCH;
            break;
        case '2':
            currentState = STATE_MENU_LEVEL_2;
            break;
        case '#':
            currentState = STATE_DEFAULT_PAGE;
            break;
        }
        break;

    case STATE_MENU_LOAD_SWITCH:
        switch (key) {
        case '1':
            currentState = STATE_LOAD_ON_SELECTED;
            break;
        case '2':
            currentState = STATE_LOAD_OFF_SELECTED;
            break;
        case '#':
            currentState = STATE_MENU_LEVEL_1;
            break;
        }
        break;

    case STATE_LOAD_ON_SELECTED:
        switch (key) {
        case '*':
            // Confirm load on
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
            currentState = STATE_DEFAULT_PAGE;
            break;
        case '#':
            currentState = STATE_MENU_LOAD_SWITCH;
            break;
        }
        break;

    case STATE_LOAD_OFF_SELECTED:
        switch (key) {
        case '*':
            // Confirm load off
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            currentState = STATE_DEFAULT_PAGE;
            break;
        case '#':
            currentState = STATE_MENU_LOAD_SWITCH;
            break;
        }
        break;

    case STATE_MENU_LEVEL_2:
        switch (key) {
        case '1':
            currentState = STATE_MENU_UNIT_COUNT;
            break;
        case '2':
            currentState = STATE_MENU_ADD_UNITS_INPUT;
            break;
        case '#':
            currentState = STATE_MENU_LEVEL_1;
            break;
        }
        break;

    case STATE_MENU_UNIT_COUNT:
        switch (key) {
        case '1':
            currentState = STATE_UNIT_COUNT_ON_CONFIRM;
            break;
        case '2':
            currentState = STATE_UNIT_COUNT_OFF_CONFIRM;
            break;
        case '#':
            currentState = STATE_MENU_LEVEL_2;
            break;
        }
        break;

    case STATE_UNIT_COUNT_ON_CONFIRM:
        switch (key) {
        case '*':
            printf("ACTION: Unit Count turned ON\n");
            currentState = STATE_DEFAULT_PAGE;
            break;
        case '#':
            currentState = STATE_MENU_UNIT_COUNT;
            break;
        }
        break;

    case STATE_UNIT_COUNT_OFF_CONFIRM:
        switch (key) {
        case '*':
            printf("ACTION: Unit Count turned OFF\n");
            currentState = STATE_DEFAULT_PAGE;
            break;
        case '#':
            currentState = STATE_MENU_UNIT_COUNT;
            break;
        }
        break;

    case STATE_MENU_ADD_UNITS_INPUT:
        if (key >= '0' && key <= '9') {
            // Add digit to input
            if (units_input_index < sizeof(units_input_buffer) - 1) {
                units_input_buffer[units_input_index++] = key;
                units_input_buffer[units_input_index] = '\0'; // Null-terminate
            }
        } else if (key == '*') {
            // Process units input
            int units_to_add = atoi(units_input_buffer);
            unitsleft += units_to_add;
            printf("ACTION: Added %d units. New total: %.3f kWh\n", units_to_add, unitsleft);
            memset(units_input_buffer, 0, sizeof(units_input_buffer));
            units_input_index = 0;
            currentState = STATE_DEFAULT_PAGE;
        } else if (key == '#') {
            // Cancel
            memset(units_input_buffer, 0, sizeof(units_input_buffer));
            units_input_index = 0;
            currentState = STATE_MENU_LEVEL_2;
        }
        break;
    }
    
    printf("Transition: %s --> %s\n", state_to_string(previousState), state_to_string(currentState));
}

// Display output based on current state
void state_machine_update_display(void) {
    switch (currentState) {
        case STATE_DEFAULT_PAGE:
            oled_default_page();
            break;
        case STATE_DISPLAY_PAGE_1:
            oled_display_page_1();
            break;
        case STATE_DISPLAY_PAGE_2:
            oled_display_page_2();
            break;
        case STATE_DISPLAY_PAGE_3:
            oled_display_page_3();
            break;
        case STATE_MENU_LEVEL_1:
            oled_menu_level_1();
            break;
        case STATE_MENU_LOAD_SWITCH:
            oled_menu_load_switch();
            break;
        case STATE_LOAD_ON_SELECTED:
            oled_load_on_selected();
            break;
        case STATE_LOAD_OFF_SELECTED:
            oled_load_off_selected();
            break;
        case STATE_MENU_LEVEL_2:
            oled_menu_level_2();
            break;
        case STATE_MENU_UNIT_COUNT:
            oled_menu_unit_count();
            break;
        case STATE_UNIT_COUNT_ON_CONFIRM:
            oled_unit_count_on_confirm();
            break;
        case STATE_UNIT_COUNT_OFF_CONFIRM:
            oled_unit_count_off_confirm();
            break;
        case STATE_MENU_ADD_UNITS_INPUT:
            oled_menu_add_units_input();
            break;
    }
}

State_t state_machine_get_current_state(void) {
    return currentState;
}

State_t state_machine_get_previous_state(void) {
    return previousState;
}

char* state_machine_get_units_input(void) {
    return units_input_buffer;
}
