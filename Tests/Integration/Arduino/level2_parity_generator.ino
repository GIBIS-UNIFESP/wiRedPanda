// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 7/18 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;
const int input_switch5 = A4;

/* ========= Outputs ========== */
const int led1_1 = A5;
const int led2_1 = 2;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
// IC: LEVEL2_PARITY_GENERATOR
bool aux_level2_parity_generator_0_cascadeout = LOW;
bool aux_level2_parity_generator_0_parity_1 = LOW;
bool aux_level2_parity_generator_0_node_0 = LOW;
bool aux_level2_parity_generator_0_node_1 = LOW;
bool aux_level2_parity_generator_0_node_2 = LOW;
bool aux_level2_parity_generator_0_node_3 = LOW;
bool aux_level2_parity_generator_0_node_4 = LOW;
bool aux_level2_parity_generator_0_xor_5 = LOW;
bool aux_level2_parity_generator_0_xor_6 = LOW;
bool aux_level2_parity_generator_0_xor_7 = LOW;
bool aux_level2_parity_generator_0_xor_8 = LOW;
bool aux_level2_parity_generator_0_node_9 = LOW;
bool aux_level2_parity_generator_0_node_10 = LOW;
bool aux_level2_parity_generator_0_not_11 = LOW;
bool aux_level2_parity_generator_0_node_12 = LOW;
bool aux_level2_parity_generator_0_node_13 = LOW;
bool aux_level2_parity_generator_0_node_14 = LOW;
bool aux_level2_parity_generator_0_node_15 = LOW;
bool aux_ic_input_level2_parity_generator_0_0 = LOW;
bool aux_ic_input_level2_parity_generator_0_1 = LOW;
bool aux_ic_input_level2_parity_generator_0_2 = LOW;
bool aux_ic_input_level2_parity_generator_0_3 = LOW;
bool aux_ic_input_level2_parity_generator_0_4 = LOW;
// End IC: LEVEL2_PARITY_GENERATOR

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL2_PARITY_GENERATOR
    aux_ic_input_level2_parity_generator_0_0 = input_switch1_val;
    aux_ic_input_level2_parity_generator_0_1 = input_switch2_val;
    aux_ic_input_level2_parity_generator_0_2 = input_switch3_val;
    aux_ic_input_level2_parity_generator_0_3 = input_switch4_val;
    aux_ic_input_level2_parity_generator_0_4 = input_switch5_val;
    aux_level2_parity_generator_0_node_0 = aux_ic_input_level2_parity_generator_0_0;
    aux_level2_parity_generator_0_node_1 = aux_ic_input_level2_parity_generator_0_1;
    aux_level2_parity_generator_0_node_2 = aux_ic_input_level2_parity_generator_0_2;
    aux_level2_parity_generator_0_node_3 = aux_ic_input_level2_parity_generator_0_3;
    aux_level2_parity_generator_0_node_4 = aux_ic_input_level2_parity_generator_0_4;
    aux_level2_parity_generator_0_xor_5 = aux_level2_parity_generator_0_node_0 ^ aux_level2_parity_generator_0_node_1;
    aux_level2_parity_generator_0_xor_6 = aux_level2_parity_generator_0_node_2 ^ aux_level2_parity_generator_0_node_3;
    aux_level2_parity_generator_0_node_9 = aux_level2_parity_generator_0_node_4;
    aux_level2_parity_generator_0_xor_7 = aux_level2_parity_generator_0_xor_5 ^ aux_level2_parity_generator_0_xor_6;
    aux_level2_parity_generator_0_node_10 = aux_level2_parity_generator_0_node_9;
    aux_level2_parity_generator_0_xor_8 = aux_level2_parity_generator_0_xor_7 ^ aux_level2_parity_generator_0_node_10;
    aux_level2_parity_generator_0_node_12 = aux_level2_parity_generator_0_xor_8;
    aux_level2_parity_generator_0_not_11 = !aux_level2_parity_generator_0_node_12;
    aux_level2_parity_generator_0_node_14 = aux_level2_parity_generator_0_node_12;
    aux_level2_parity_generator_0_node_13 = aux_level2_parity_generator_0_node_14;
    aux_level2_parity_generator_0_node_15 = aux_level2_parity_generator_0_not_11;
    aux_level2_parity_generator_0_cascadeout = aux_level2_parity_generator_0_node_13;
    aux_level2_parity_generator_0_parity_1 = aux_level2_parity_generator_0_node_15;
    // End IC: LEVEL2_PARITY_GENERATOR
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);
    input_switch5_val = digitalRead(input_switch5);

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level2_parity_generator_0_cascadeout);
    digitalWrite(led2_1, aux_level2_parity_generator_0_parity_1);
}
