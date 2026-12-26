// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 8/18 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;

/* ========= Outputs ========== */
const int led1_1 = A4;
const int led2_1 = A5;
const int led3_1 = 2;
const int led4_1 = 3;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
// IC: LEVEL5_CONTROLLER_4BIT
bool aux_level5_controller_4bit_0_ctrl0 = LOW;
bool aux_level5_controller_4bit_0_ctrl1_1 = LOW;
bool aux_level5_controller_4bit_0_ctrl2_2 = LOW;
bool aux_level5_controller_4bit_0_ctrl3_3 = LOW;
bool aux_level5_controller_4bit_0_node_0 = LOW;
bool aux_level5_controller_4bit_0_node_1 = LOW;
bool aux_level5_controller_4bit_0_node_2 = LOW;
bool aux_level5_controller_4bit_0_node_3 = LOW;
bool aux_level5_controller_4bit_0_node_4 = LOW;
bool aux_level5_controller_4bit_0_node_5 = LOW;
bool aux_level5_controller_4bit_0_node_6 = LOW;
bool aux_level5_controller_4bit_0_node_7 = LOW;
bool aux_ic_input_level5_controller_4bit_0_0 = LOW;
bool aux_ic_input_level5_controller_4bit_0_1 = LOW;
bool aux_ic_input_level5_controller_4bit_0_2 = LOW;
bool aux_ic_input_level5_controller_4bit_0_3 = LOW;
// End IC: LEVEL5_CONTROLLER_4BIT

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL5_CONTROLLER_4BIT
    aux_ic_input_level5_controller_4bit_0_0 = input_switch1_val;
    aux_ic_input_level5_controller_4bit_0_1 = input_switch2_val;
    aux_ic_input_level5_controller_4bit_0_2 = input_switch3_val;
    aux_ic_input_level5_controller_4bit_0_3 = input_switch4_val;
    aux_level5_controller_4bit_0_node_0 = aux_ic_input_level5_controller_4bit_0_0;
    aux_level5_controller_4bit_0_node_1 = aux_ic_input_level5_controller_4bit_0_1;
    aux_level5_controller_4bit_0_node_2 = aux_ic_input_level5_controller_4bit_0_2;
    aux_level5_controller_4bit_0_node_3 = aux_ic_input_level5_controller_4bit_0_3;
    aux_level5_controller_4bit_0_node_4 = aux_level5_controller_4bit_0_node_0;
    aux_level5_controller_4bit_0_node_5 = aux_level5_controller_4bit_0_node_1;
    aux_level5_controller_4bit_0_node_6 = aux_level5_controller_4bit_0_node_2;
    aux_level5_controller_4bit_0_node_7 = aux_level5_controller_4bit_0_node_3;
    aux_level5_controller_4bit_0_ctrl0 = aux_level5_controller_4bit_0_node_4;
    aux_level5_controller_4bit_0_ctrl1_1 = aux_level5_controller_4bit_0_node_5;
    aux_level5_controller_4bit_0_ctrl2_2 = aux_level5_controller_4bit_0_node_6;
    aux_level5_controller_4bit_0_ctrl3_3 = aux_level5_controller_4bit_0_node_7;
    // End IC: LEVEL5_CONTROLLER_4BIT
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level5_controller_4bit_0_ctrl0);
    digitalWrite(led2_1, aux_level5_controller_4bit_0_ctrl1_1);
    digitalWrite(led3_1, aux_level5_controller_4bit_0_ctrl2_2);
    digitalWrite(led4_1, aux_level5_controller_4bit_0_ctrl3_3);
}
