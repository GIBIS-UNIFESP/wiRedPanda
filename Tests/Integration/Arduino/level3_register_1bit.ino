// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 6/18 pins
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

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
// IC: LEVEL3_REGISTER_1BIT
bool aux_level3_register_1bit_0_q = LOW;
bool aux_level3_register_1bit_0_q_bar_1 = LOW;
bool aux_level3_register_1bit_0_node_0 = LOW;
bool aux_level3_register_1bit_0_node_1 = LOW;
bool aux_level3_register_1bit_0_node_2 = LOW;
bool aux_level3_register_1bit_0_node_3 = LOW;
bool aux_level3_register_1bit_0_mux_4 = LOW;
bool aux_level3_register_1bit_0_d_flip_flop_5_0_q = LOW;
bool aux_level3_register_1bit_0_d_flip_flop_5_0_q_next = LOW;
bool aux_level3_register_1bit_0_d_flip_flop_5_1_q = HIGH;
bool aux_level3_register_1bit_0_d_flip_flop_5_1_q_next = HIGH;
bool aux_level3_register_1bit_0_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level3_register_1bit_0_d_flip_flop_5_0_q_last = LOW;
bool aux_level3_register_1bit_0_not_6 = LOW;
bool aux_level3_register_1bit_0_node_7 = LOW;
bool aux_level3_register_1bit_0_node_8 = LOW;
bool aux_level3_register_1bit_0_node_9 = LOW;
bool aux_level3_register_1bit_0_node_10 = LOW;
bool aux_level3_register_1bit_0_node_11 = LOW;
bool aux_level3_register_1bit_0_node_12 = LOW;
bool aux_level3_register_1bit_0_node_13 = LOW;
bool aux_level3_register_1bit_0_node_14 = LOW;
bool aux_level3_register_1bit_0_node_15 = LOW;
bool aux_level3_register_1bit_0_node_16 = LOW;
bool aux_level3_register_1bit_0_node_17 = LOW;
bool aux_level3_register_1bit_0_node_18 = LOW;
bool aux_ic_input_level3_register_1bit_0_0 = LOW;
bool aux_ic_input_level3_register_1bit_0_1 = LOW;
bool aux_ic_input_level3_register_1bit_0_2 = LOW;
bool aux_ic_input_level3_register_1bit_0_3 = LOW;
// End IC: LEVEL3_REGISTER_1BIT

bool g_sample = true;

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL3_REGISTER_1BIT
    aux_ic_input_level3_register_1bit_0_0 = input_switch1_val;
    aux_ic_input_level3_register_1bit_0_1 = input_switch2_val;
    aux_ic_input_level3_register_1bit_0_2 = input_switch3_val;
    aux_ic_input_level3_register_1bit_0_3 = input_switch4_val;
    aux_level3_register_1bit_0_node_1 = aux_ic_input_level3_register_1bit_0_1;
    aux_level3_register_1bit_0_node_2 = aux_ic_input_level3_register_1bit_0_2;
    aux_level3_register_1bit_0_node_3 = aux_ic_input_level3_register_1bit_0_3;
    aux_level3_register_1bit_0_node_0 = aux_ic_input_level3_register_1bit_0_0;
    aux_level3_register_1bit_0_not_6 = !aux_level3_register_1bit_0_node_3;
    aux_level3_register_1bit_0_node_7 = aux_level3_register_1bit_0_node_2;
    aux_level3_register_1bit_0_node_8 = aux_level3_register_1bit_0_node_1;
    //Multiplexer
    if ((aux_level3_register_1bit_0_node_7) == 0) {
        aux_level3_register_1bit_0_mux_4 = aux_level3_register_1bit_0_node_15;
    } else if ((aux_level3_register_1bit_0_node_7) == 1) {
        aux_level3_register_1bit_0_mux_4 = aux_level3_register_1bit_0_node_0;
    } else {
        aux_level3_register_1bit_0_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level3_register_1bit_0_node_9 = aux_level3_register_1bit_0_node_8;
    aux_level3_register_1bit_0_node_10 = aux_level3_register_1bit_0_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level3_register_1bit_0_d_flip_flop_5_0_q_next = aux_level3_register_1bit_0_d_flip_flop_5_0_q;
    aux_level3_register_1bit_0_d_flip_flop_5_1_q_next = aux_level3_register_1bit_0_d_flip_flop_5_1_q;
    if (aux_level3_register_1bit_0_node_9 && !aux_level3_register_1bit_0_d_flip_flop_5_0_q_inclk) { 
        aux_level3_register_1bit_0_d_flip_flop_5_0_q_next = aux_level3_register_1bit_0_d_flip_flop_5_0_q_last;
        aux_level3_register_1bit_0_d_flip_flop_5_1_q_next = !aux_level3_register_1bit_0_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level3_register_1bit_0_node_10) { 
        aux_level3_register_1bit_0_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level3_register_1bit_0_d_flip_flop_5_1_q_next = !aux_level3_register_1bit_0_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level3_register_1bit_0_node_11 = aux_level3_register_1bit_0_d_flip_flop_5_0_q;
    aux_level3_register_1bit_0_node_13 = aux_level3_register_1bit_0_node_11;
    aux_level3_register_1bit_0_node_17 = aux_level3_register_1bit_0_d_flip_flop_5_1_q;
    aux_level3_register_1bit_0_node_14 = aux_level3_register_1bit_0_node_13;
    aux_level3_register_1bit_0_node_18 = aux_level3_register_1bit_0_node_17;
    aux_level3_register_1bit_0_node_12 = aux_level3_register_1bit_0_node_11;
    aux_level3_register_1bit_0_node_15 = aux_level3_register_1bit_0_node_14;
    aux_level3_register_1bit_0_node_16 = aux_level3_register_1bit_0_node_18;
    aux_level3_register_1bit_0_q = aux_level3_register_1bit_0_node_12;
    aux_level3_register_1bit_0_q_bar_1 = aux_level3_register_1bit_0_node_16;
    // End IC: LEVEL3_REGISTER_1BIT
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level3_register_1bit_0_d_flip_flop_5_0_q_inclk = aux_level3_register_1bit_0_node_9;
    aux_level3_register_1bit_0_d_flip_flop_5_0_q_last = aux_level3_register_1bit_0_mux_4;
    // All outputs at once. //
    aux_level3_register_1bit_0_d_flip_flop_5_0_q = aux_level3_register_1bit_0_d_flip_flop_5_0_q_next;
    aux_level3_register_1bit_0_d_flip_flop_5_1_q = aux_level3_register_1bit_0_d_flip_flop_5_1_q_next;
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);

    // Updating clocks. //

    g_sample = true;
    for (int s = 0; s < 10; s++) { computeLogic(); }
    commitFlipFlops();
    g_sample = false;
    for (int s = 0; s < 10; s++) { computeLogic(); }

    // Writing output data. //
    digitalWrite(led1_1, aux_level3_register_1bit_0_q);
    digitalWrite(led2_1, aux_level3_register_1bit_0_q_bar_1);
}
