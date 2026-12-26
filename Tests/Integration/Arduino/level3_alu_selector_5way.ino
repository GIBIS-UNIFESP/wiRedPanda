// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 9/18 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;
const int input_switch5 = A4;
const int input_switch6 = A5;
const int input_switch7 = 2;
const int input_switch8 = 3;

/* ========= Outputs ========== */
const int led1_1 = 4;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
bool input_switch8_val = LOW;
// IC: LEVEL3_ALU_SELECTOR_5WAY
bool aux_level3_alu_selector_5way_0_out = LOW;
bool aux_level3_alu_selector_5way_0_node_0 = LOW;
bool aux_level3_alu_selector_5way_0_node_1 = LOW;
bool aux_level3_alu_selector_5way_0_node_2 = LOW;
bool aux_level3_alu_selector_5way_0_node_3 = LOW;
bool aux_level3_alu_selector_5way_0_node_4 = LOW;
bool aux_level3_alu_selector_5way_0_node_5 = LOW;
bool aux_level3_alu_selector_5way_0_node_6 = LOW;
bool aux_level3_alu_selector_5way_0_node_7 = LOW;
// IC: 0 OR 1
bool aux_level3_alu_selector_5way_0__0_or_1_8_out = LOW;
bool aux_level3_alu_selector_5way_0__0_or_1_8_node_0 = LOW;
bool aux_level3_alu_selector_5way_0__0_or_1_8_node_1 = LOW;
bool aux_level3_alu_selector_5way_0__0_or_1_8_mux_2 = LOW;
bool aux_level3_alu_selector_5way_0__0_or_1_8_node_3 = LOW;
bool aux_level3_alu_selector_5way_0__0_or_1_8_node_4 = LOW;
bool aux_level3_alu_selector_5way_0__0_or_1_8_and_5 = LOW;
bool aux_level3_alu_selector_5way_0__0_or_1_8_node_6 = LOW;
bool aux_level3_alu_selector_5way_0__0_or_1_8_node_7 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_0 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_1 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_2 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_3 = LOW;
// End IC: 0 OR 1
// IC: 2 OR 3
bool aux_level3_alu_selector_5way_0__2_or_3_9_out = LOW;
bool aux_level3_alu_selector_5way_0__2_or_3_9_node_0 = LOW;
bool aux_level3_alu_selector_5way_0__2_or_3_9_node_1 = LOW;
bool aux_level3_alu_selector_5way_0__2_or_3_9_mux_2 = LOW;
bool aux_level3_alu_selector_5way_0__2_or_3_9_node_3 = LOW;
bool aux_level3_alu_selector_5way_0__2_or_3_9_node_4 = LOW;
bool aux_level3_alu_selector_5way_0__2_or_3_9_and_5 = LOW;
bool aux_level3_alu_selector_5way_0__2_or_3_9_node_6 = LOW;
bool aux_level3_alu_selector_5way_0__2_or_3_9_node_7 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_0 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_1 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_2 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_3 = LOW;
// End IC: 2 OR 3
bool aux_level3_alu_selector_5way_0_node_10 = LOW;
bool aux_level3_alu_selector_5way_0_node_11 = LOW;
bool aux_level3_alu_selector_5way_0_node_12 = LOW;
bool aux_level3_alu_selector_5way_0_node_13 = LOW;
bool aux_level3_alu_selector_5way_0_node_14 = LOW;
bool aux_level3_alu_selector_5way_0_node_15 = LOW;
bool aux_level3_alu_selector_5way_0_node_16 = LOW;
// IC: 0 TO 3
bool aux_level3_alu_selector_5way_0__0_to_3_17_out = LOW;
bool aux_level3_alu_selector_5way_0__0_to_3_17_node_0 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_3_17_node_1 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_3_17_mux_2 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_3_17_node_3 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_3_17_node_4 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_3_17_and_5 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_3_17_node_6 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_3_17_node_7 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_0 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_1 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_2 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_3 = LOW;
// End IC: 0 TO 3
bool aux_level3_alu_selector_5way_0_node_18 = LOW;
bool aux_level3_alu_selector_5way_0_node_19 = LOW;
bool aux_level3_alu_selector_5way_0_node_20 = LOW;
bool aux_level3_alu_selector_5way_0_node_21 = LOW;
// IC: 0 TO 4
bool aux_level3_alu_selector_5way_0__0_to_4_22_out = LOW;
bool aux_level3_alu_selector_5way_0__0_to_4_22_node_0 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_4_22_node_1 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_4_22_mux_2 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_4_22_node_3 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_4_22_node_4 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_4_22_and_5 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_4_22_node_6 = LOW;
bool aux_level3_alu_selector_5way_0__0_to_4_22_node_7 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_0 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_1 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_2 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_3 = LOW;
// End IC: 0 TO 4
bool aux_level3_alu_selector_5way_0_node_23 = LOW;
bool aux_level3_alu_selector_5way_0_node_24 = LOW;
bool aux_level3_alu_selector_5way_0_node_25 = LOW;
bool aux_level3_alu_selector_5way_0_node_26 = LOW;
bool aux_level3_alu_selector_5way_0_node_27 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0_0 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0_1 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0_2 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0_3 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0_4 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0_5 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0_6 = LOW;
bool aux_ic_input_level3_alu_selector_5way_0_7 = LOW;
// End IC: LEVEL3_ALU_SELECTOR_5WAY

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(input_switch7, INPUT);
    pinMode(input_switch8, INPUT);
    pinMode(led1_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL3_ALU_SELECTOR_5WAY
    aux_ic_input_level3_alu_selector_5way_0_0 = input_switch1_val;
    aux_ic_input_level3_alu_selector_5way_0_1 = input_switch2_val;
    aux_ic_input_level3_alu_selector_5way_0_2 = input_switch3_val;
    aux_ic_input_level3_alu_selector_5way_0_3 = input_switch4_val;
    aux_ic_input_level3_alu_selector_5way_0_4 = input_switch5_val;
    aux_ic_input_level3_alu_selector_5way_0_5 = input_switch6_val;
    aux_ic_input_level3_alu_selector_5way_0_6 = input_switch7_val;
    aux_ic_input_level3_alu_selector_5way_0_7 = input_switch8_val;
    aux_level3_alu_selector_5way_0_node_3 = aux_ic_input_level3_alu_selector_5way_0_3;
    aux_level3_alu_selector_5way_0_node_5 = aux_ic_input_level3_alu_selector_5way_0_5;
    aux_level3_alu_selector_5way_0_node_1 = aux_ic_input_level3_alu_selector_5way_0_1;
    aux_level3_alu_selector_5way_0_node_2 = aux_ic_input_level3_alu_selector_5way_0_2;
    aux_level3_alu_selector_5way_0_node_6 = aux_ic_input_level3_alu_selector_5way_0_6;
    aux_level3_alu_selector_5way_0_node_0 = aux_ic_input_level3_alu_selector_5way_0_0;
    aux_level3_alu_selector_5way_0_node_4 = aux_ic_input_level3_alu_selector_5way_0_4;
    aux_level3_alu_selector_5way_0_node_7 = aux_ic_input_level3_alu_selector_5way_0_7;
    aux_level3_alu_selector_5way_0_node_12 = aux_level3_alu_selector_5way_0_node_3;
    aux_level3_alu_selector_5way_0_node_14 = aux_level3_alu_selector_5way_0_node_5;
    aux_level3_alu_selector_5way_0_node_13 = aux_level3_alu_selector_5way_0_node_12;
    aux_level3_alu_selector_5way_0_node_15 = aux_level3_alu_selector_5way_0_node_14;
    // IC: 2 OR 3
    aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_0 = aux_level3_alu_selector_5way_0_node_2;
    aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_1 = aux_level3_alu_selector_5way_0_node_13;
    aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_2 = aux_level3_alu_selector_5way_0_node_15;
    aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_3 = HIGH;
    aux_level3_alu_selector_5way_0__2_or_3_9_node_0 = aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_0;
    aux_level3_alu_selector_5way_0__2_or_3_9_node_1 = aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_1;
    aux_level3_alu_selector_5way_0__2_or_3_9_node_3 = aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_2;
    aux_level3_alu_selector_5way_0__2_or_3_9_node_4 = aux_ic_input_level3_alu_selector_5way_0__2_or_3_9_3;
    //Multiplexer
    if ((aux_level3_alu_selector_5way_0__2_or_3_9_node_3) == 0) {
        aux_level3_alu_selector_5way_0__2_or_3_9_mux_2 = aux_level3_alu_selector_5way_0__2_or_3_9_node_0;
    } else if ((aux_level3_alu_selector_5way_0__2_or_3_9_node_3) == 1) {
        aux_level3_alu_selector_5way_0__2_or_3_9_mux_2 = aux_level3_alu_selector_5way_0__2_or_3_9_node_1;
    } else {
        aux_level3_alu_selector_5way_0__2_or_3_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level3_alu_selector_5way_0__2_or_3_9_node_6 = aux_level3_alu_selector_5way_0__2_or_3_9_node_4;
    aux_level3_alu_selector_5way_0__2_or_3_9_and_5 = aux_level3_alu_selector_5way_0__2_or_3_9_mux_2 && aux_level3_alu_selector_5way_0__2_or_3_9_node_6;
    aux_level3_alu_selector_5way_0__2_or_3_9_node_7 = aux_level3_alu_selector_5way_0__2_or_3_9_and_5;
    aux_level3_alu_selector_5way_0__2_or_3_9_out = aux_level3_alu_selector_5way_0__2_or_3_9_node_7;
    // End IC: 2 OR 3
    aux_level3_alu_selector_5way_0_node_10 = aux_level3_alu_selector_5way_0_node_1;
    aux_level3_alu_selector_5way_0_node_11 = aux_level3_alu_selector_5way_0_node_10;
    aux_level3_alu_selector_5way_0_node_16 = aux_level3_alu_selector_5way_0_node_15;
    aux_level3_alu_selector_5way_0_node_18 = aux_level3_alu_selector_5way_0__2_or_3_9_out;
    aux_level3_alu_selector_5way_0_node_20 = aux_level3_alu_selector_5way_0_node_6;
    // IC: 0 OR 1
    aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_0 = aux_level3_alu_selector_5way_0_node_0;
    aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_1 = aux_level3_alu_selector_5way_0_node_11;
    aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_2 = aux_level3_alu_selector_5way_0_node_16;
    aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_3 = HIGH;
    aux_level3_alu_selector_5way_0__0_or_1_8_node_0 = aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_0;
    aux_level3_alu_selector_5way_0__0_or_1_8_node_1 = aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_1;
    aux_level3_alu_selector_5way_0__0_or_1_8_node_3 = aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_2;
    aux_level3_alu_selector_5way_0__0_or_1_8_node_4 = aux_ic_input_level3_alu_selector_5way_0__0_or_1_8_3;
    //Multiplexer
    if ((aux_level3_alu_selector_5way_0__0_or_1_8_node_3) == 0) {
        aux_level3_alu_selector_5way_0__0_or_1_8_mux_2 = aux_level3_alu_selector_5way_0__0_or_1_8_node_0;
    } else if ((aux_level3_alu_selector_5way_0__0_or_1_8_node_3) == 1) {
        aux_level3_alu_selector_5way_0__0_or_1_8_mux_2 = aux_level3_alu_selector_5way_0__0_or_1_8_node_1;
    } else {
        aux_level3_alu_selector_5way_0__0_or_1_8_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level3_alu_selector_5way_0__0_or_1_8_node_6 = aux_level3_alu_selector_5way_0__0_or_1_8_node_4;
    aux_level3_alu_selector_5way_0__0_or_1_8_and_5 = aux_level3_alu_selector_5way_0__0_or_1_8_mux_2 && aux_level3_alu_selector_5way_0__0_or_1_8_node_6;
    aux_level3_alu_selector_5way_0__0_or_1_8_node_7 = aux_level3_alu_selector_5way_0__0_or_1_8_and_5;
    aux_level3_alu_selector_5way_0__0_or_1_8_out = aux_level3_alu_selector_5way_0__0_or_1_8_node_7;
    // End IC: 0 OR 1
    aux_level3_alu_selector_5way_0_node_19 = aux_level3_alu_selector_5way_0_node_18;
    aux_level3_alu_selector_5way_0_node_21 = aux_level3_alu_selector_5way_0_node_20;
    aux_level3_alu_selector_5way_0_node_23 = aux_level3_alu_selector_5way_0_node_4;
    aux_level3_alu_selector_5way_0_node_25 = aux_level3_alu_selector_5way_0_node_7;
    // IC: 0 TO 3
    aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_0 = aux_level3_alu_selector_5way_0__0_or_1_8_out;
    aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_1 = aux_level3_alu_selector_5way_0_node_19;
    aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_2 = aux_level3_alu_selector_5way_0_node_21;
    aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_3 = HIGH;
    aux_level3_alu_selector_5way_0__0_to_3_17_node_0 = aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_0;
    aux_level3_alu_selector_5way_0__0_to_3_17_node_1 = aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_1;
    aux_level3_alu_selector_5way_0__0_to_3_17_node_3 = aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_2;
    aux_level3_alu_selector_5way_0__0_to_3_17_node_4 = aux_ic_input_level3_alu_selector_5way_0__0_to_3_17_3;
    //Multiplexer
    if ((aux_level3_alu_selector_5way_0__0_to_3_17_node_3) == 0) {
        aux_level3_alu_selector_5way_0__0_to_3_17_mux_2 = aux_level3_alu_selector_5way_0__0_to_3_17_node_0;
    } else if ((aux_level3_alu_selector_5way_0__0_to_3_17_node_3) == 1) {
        aux_level3_alu_selector_5way_0__0_to_3_17_mux_2 = aux_level3_alu_selector_5way_0__0_to_3_17_node_1;
    } else {
        aux_level3_alu_selector_5way_0__0_to_3_17_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level3_alu_selector_5way_0__0_to_3_17_node_6 = aux_level3_alu_selector_5way_0__0_to_3_17_node_4;
    aux_level3_alu_selector_5way_0__0_to_3_17_and_5 = aux_level3_alu_selector_5way_0__0_to_3_17_mux_2 && aux_level3_alu_selector_5way_0__0_to_3_17_node_6;
    aux_level3_alu_selector_5way_0__0_to_3_17_node_7 = aux_level3_alu_selector_5way_0__0_to_3_17_and_5;
    aux_level3_alu_selector_5way_0__0_to_3_17_out = aux_level3_alu_selector_5way_0__0_to_3_17_node_7;
    // End IC: 0 TO 3
    aux_level3_alu_selector_5way_0_node_24 = aux_level3_alu_selector_5way_0_node_23;
    aux_level3_alu_selector_5way_0_node_26 = aux_level3_alu_selector_5way_0_node_25;
    // IC: 0 TO 4
    aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_0 = aux_level3_alu_selector_5way_0__0_to_3_17_out;
    aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_1 = aux_level3_alu_selector_5way_0_node_24;
    aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_2 = aux_level3_alu_selector_5way_0_node_26;
    aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_3 = HIGH;
    aux_level3_alu_selector_5way_0__0_to_4_22_node_0 = aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_0;
    aux_level3_alu_selector_5way_0__0_to_4_22_node_1 = aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_1;
    aux_level3_alu_selector_5way_0__0_to_4_22_node_3 = aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_2;
    aux_level3_alu_selector_5way_0__0_to_4_22_node_4 = aux_ic_input_level3_alu_selector_5way_0__0_to_4_22_3;
    //Multiplexer
    if ((aux_level3_alu_selector_5way_0__0_to_4_22_node_3) == 0) {
        aux_level3_alu_selector_5way_0__0_to_4_22_mux_2 = aux_level3_alu_selector_5way_0__0_to_4_22_node_0;
    } else if ((aux_level3_alu_selector_5way_0__0_to_4_22_node_3) == 1) {
        aux_level3_alu_selector_5way_0__0_to_4_22_mux_2 = aux_level3_alu_selector_5way_0__0_to_4_22_node_1;
    } else {
        aux_level3_alu_selector_5way_0__0_to_4_22_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level3_alu_selector_5way_0__0_to_4_22_node_6 = aux_level3_alu_selector_5way_0__0_to_4_22_node_4;
    aux_level3_alu_selector_5way_0__0_to_4_22_and_5 = aux_level3_alu_selector_5way_0__0_to_4_22_mux_2 && aux_level3_alu_selector_5way_0__0_to_4_22_node_6;
    aux_level3_alu_selector_5way_0__0_to_4_22_node_7 = aux_level3_alu_selector_5way_0__0_to_4_22_and_5;
    aux_level3_alu_selector_5way_0__0_to_4_22_out = aux_level3_alu_selector_5way_0__0_to_4_22_node_7;
    // End IC: 0 TO 4
    aux_level3_alu_selector_5way_0_node_27 = aux_level3_alu_selector_5way_0__0_to_4_22_out;
    aux_level3_alu_selector_5way_0_out = aux_level3_alu_selector_5way_0_node_27;
    // End IC: LEVEL3_ALU_SELECTOR_5WAY
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);
    input_switch5_val = digitalRead(input_switch5);
    input_switch6_val = digitalRead(input_switch6);
    input_switch7_val = digitalRead(input_switch7);
    input_switch8_val = digitalRead(input_switch8);

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level3_alu_selector_5way_0_out);
}
