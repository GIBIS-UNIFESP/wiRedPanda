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
const int input_switch6 = A5;

/* ========= Outputs ========== */
const int led1_1 = 2;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
// IC: LEVEL4_RAM_4X1
bool aux_level4_ram_4x1_0_dataout = LOW;
bool aux_level4_ram_4x1_0_node_0 = LOW;
bool aux_level4_ram_4x1_0_node_1 = LOW;
bool aux_level4_ram_4x1_0_node_2 = LOW;
bool aux_level4_ram_4x1_0_node_3 = LOW;
bool aux_level4_ram_4x1_0_node_4 = LOW;
bool aux_level4_ram_4x1_0_node_5 = LOW;
// IC: WriteDecoder
bool aux_level4_ram_4x1_0_writedecoder_6_out0 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_out1_1 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_out2_2 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_out3_3 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_node_0 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_node_1 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_not_2 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_not_3 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_node_4 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_and_5 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_node_6 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_and_7 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_node_8 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_and_9 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_node_10 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_and_11 = LOW;
bool aux_level4_ram_4x1_0_writedecoder_6_node_12 = LOW;
bool aux_ic_input_level4_ram_4x1_0_writedecoder_6_0 = LOW;
bool aux_ic_input_level4_ram_4x1_0_writedecoder_6_1 = LOW;
bool aux_ic_input_level4_ram_4x1_0_writedecoder_6_2 = LOW;
// End IC: WriteDecoder
bool aux_level4_ram_4x1_0_not_7 = LOW;
bool aux_level4_ram_4x1_0_mux_8 = LOW;
bool aux_level4_ram_4x1_0_mux_9 = LOW;
bool aux_level4_ram_4x1_0_mux_10 = LOW;
bool aux_level4_ram_4x1_0_mux_11 = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_12_0_q = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_12_0_q_next = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_12_1_q = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_12_1_q_next = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_12_0_q_inclk = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_12_0_q_last = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_13_0_q = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_13_0_q_next = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_13_1_q = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_13_1_q_next = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_13_0_q_inclk = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_13_0_q_last = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_14_0_q = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_14_0_q_next = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_14_1_q = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_14_1_q_next = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_14_0_q_inclk = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_14_0_q_last = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_15_0_q = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_15_1_q = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_15_0_q_inclk = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_15_0_q_last = LOW;
// IC: ReadMux
bool aux_level4_ram_4x1_0_readmux_16_out = LOW;
bool aux_level4_ram_4x1_0_readmux_16_node_0 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_node_1 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_node_2 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_node_3 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_node_4 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_node_5 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_mux_6 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_node_7 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_and_8 = LOW;
bool aux_level4_ram_4x1_0_readmux_16_node_9 = LOW;
bool aux_ic_input_level4_ram_4x1_0_readmux_16_0 = LOW;
bool aux_ic_input_level4_ram_4x1_0_readmux_16_1 = LOW;
bool aux_ic_input_level4_ram_4x1_0_readmux_16_2 = LOW;
bool aux_ic_input_level4_ram_4x1_0_readmux_16_3 = LOW;
bool aux_ic_input_level4_ram_4x1_0_readmux_16_4 = LOW;
bool aux_ic_input_level4_ram_4x1_0_readmux_16_5 = LOW;
bool aux_ic_input_level4_ram_4x1_0_readmux_16_6 = LOW;
// End IC: ReadMux
bool aux_level4_ram_4x1_0_node_17 = LOW;
bool aux_ic_input_level4_ram_4x1_0_0 = LOW;
bool aux_ic_input_level4_ram_4x1_0_1 = LOW;
bool aux_ic_input_level4_ram_4x1_0_2 = LOW;
bool aux_ic_input_level4_ram_4x1_0_3 = LOW;
bool aux_ic_input_level4_ram_4x1_0_4 = LOW;
bool aux_ic_input_level4_ram_4x1_0_5 = LOW;
// End IC: LEVEL4_RAM_4X1

bool g_sample = true;

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(led1_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_RAM_4X1
    aux_ic_input_level4_ram_4x1_0_0 = input_switch1_val;
    aux_ic_input_level4_ram_4x1_0_1 = input_switch2_val;
    aux_ic_input_level4_ram_4x1_0_2 = input_switch3_val;
    aux_ic_input_level4_ram_4x1_0_3 = input_switch4_val;
    aux_ic_input_level4_ram_4x1_0_4 = input_switch5_val;
    aux_ic_input_level4_ram_4x1_0_5 = input_switch6_val;
    aux_level4_ram_4x1_0_node_0 = aux_ic_input_level4_ram_4x1_0_0;
    aux_level4_ram_4x1_0_node_1 = aux_ic_input_level4_ram_4x1_0_1;
    aux_level4_ram_4x1_0_node_3 = aux_ic_input_level4_ram_4x1_0_3;
    aux_level4_ram_4x1_0_node_2 = aux_ic_input_level4_ram_4x1_0_2;
    aux_level4_ram_4x1_0_node_5 = aux_ic_input_level4_ram_4x1_0_5;
    aux_level4_ram_4x1_0_node_4 = aux_ic_input_level4_ram_4x1_0_4;
    // IC: WriteDecoder
    aux_ic_input_level4_ram_4x1_0_writedecoder_6_0 = aux_level4_ram_4x1_0_node_0;
    aux_ic_input_level4_ram_4x1_0_writedecoder_6_1 = aux_level4_ram_4x1_0_node_1;
    aux_ic_input_level4_ram_4x1_0_writedecoder_6_2 = aux_level4_ram_4x1_0_node_3;
    aux_level4_ram_4x1_0_writedecoder_6_node_0 = aux_ic_input_level4_ram_4x1_0_writedecoder_6_0;
    aux_level4_ram_4x1_0_writedecoder_6_node_1 = aux_ic_input_level4_ram_4x1_0_writedecoder_6_1;
    aux_level4_ram_4x1_0_writedecoder_6_node_4 = aux_ic_input_level4_ram_4x1_0_writedecoder_6_2;
    aux_level4_ram_4x1_0_writedecoder_6_not_2 = !aux_level4_ram_4x1_0_writedecoder_6_node_0;
    aux_level4_ram_4x1_0_writedecoder_6_not_3 = !aux_level4_ram_4x1_0_writedecoder_6_node_1;
    aux_level4_ram_4x1_0_writedecoder_6_and_5 = aux_level4_ram_4x1_0_writedecoder_6_not_2 && aux_level4_ram_4x1_0_writedecoder_6_not_3 && aux_level4_ram_4x1_0_writedecoder_6_node_4;
    aux_level4_ram_4x1_0_writedecoder_6_and_7 = aux_level4_ram_4x1_0_writedecoder_6_node_0 && aux_level4_ram_4x1_0_writedecoder_6_not_3 && aux_level4_ram_4x1_0_writedecoder_6_node_4;
    aux_level4_ram_4x1_0_writedecoder_6_and_9 = aux_level4_ram_4x1_0_writedecoder_6_not_2 && aux_level4_ram_4x1_0_writedecoder_6_node_1 && aux_level4_ram_4x1_0_writedecoder_6_node_4;
    aux_level4_ram_4x1_0_writedecoder_6_and_11 = aux_level4_ram_4x1_0_writedecoder_6_node_0 && aux_level4_ram_4x1_0_writedecoder_6_node_1 && aux_level4_ram_4x1_0_writedecoder_6_node_4;
    aux_level4_ram_4x1_0_writedecoder_6_node_6 = aux_level4_ram_4x1_0_writedecoder_6_and_5;
    aux_level4_ram_4x1_0_writedecoder_6_node_8 = aux_level4_ram_4x1_0_writedecoder_6_and_7;
    aux_level4_ram_4x1_0_writedecoder_6_node_10 = aux_level4_ram_4x1_0_writedecoder_6_and_9;
    aux_level4_ram_4x1_0_writedecoder_6_node_12 = aux_level4_ram_4x1_0_writedecoder_6_and_11;
    aux_level4_ram_4x1_0_writedecoder_6_out0 = aux_level4_ram_4x1_0_writedecoder_6_node_6;
    aux_level4_ram_4x1_0_writedecoder_6_out1_1 = aux_level4_ram_4x1_0_writedecoder_6_node_8;
    aux_level4_ram_4x1_0_writedecoder_6_out2_2 = aux_level4_ram_4x1_0_writedecoder_6_node_10;
    aux_level4_ram_4x1_0_writedecoder_6_out3_3 = aux_level4_ram_4x1_0_writedecoder_6_node_12;
    // End IC: WriteDecoder
    aux_level4_ram_4x1_0_not_7 = !aux_level4_ram_4x1_0_node_5;
    //Multiplexer
    if ((aux_level4_ram_4x1_0_writedecoder_6_out0) == 0) {
        aux_level4_ram_4x1_0_mux_8 = aux_level4_ram_4x1_0_d_flip_flop_12_0_q;
    } else if ((aux_level4_ram_4x1_0_writedecoder_6_out0) == 1) {
        aux_level4_ram_4x1_0_mux_8 = aux_level4_ram_4x1_0_node_2;
    } else {
        aux_level4_ram_4x1_0_mux_8 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_4x1_0_writedecoder_6_out1_1) == 0) {
        aux_level4_ram_4x1_0_mux_9 = aux_level4_ram_4x1_0_d_flip_flop_13_0_q;
    } else if ((aux_level4_ram_4x1_0_writedecoder_6_out1_1) == 1) {
        aux_level4_ram_4x1_0_mux_9 = aux_level4_ram_4x1_0_node_2;
    } else {
        aux_level4_ram_4x1_0_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_4x1_0_writedecoder_6_out2_2) == 0) {
        aux_level4_ram_4x1_0_mux_10 = aux_level4_ram_4x1_0_d_flip_flop_14_0_q;
    } else if ((aux_level4_ram_4x1_0_writedecoder_6_out2_2) == 1) {
        aux_level4_ram_4x1_0_mux_10 = aux_level4_ram_4x1_0_node_2;
    } else {
        aux_level4_ram_4x1_0_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_4x1_0_writedecoder_6_out3_3) == 0) {
        aux_level4_ram_4x1_0_mux_11 = aux_level4_ram_4x1_0_d_flip_flop_15_0_q;
    } else if ((aux_level4_ram_4x1_0_writedecoder_6_out3_3) == 1) {
        aux_level4_ram_4x1_0_mux_11 = aux_level4_ram_4x1_0_node_2;
    } else {
        aux_level4_ram_4x1_0_mux_11 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_4x1_0_d_flip_flop_12_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_12_0_q;
    aux_level4_ram_4x1_0_d_flip_flop_12_1_q_next = aux_level4_ram_4x1_0_d_flip_flop_12_1_q;
    if (aux_level4_ram_4x1_0_node_4 && !aux_level4_ram_4x1_0_d_flip_flop_12_0_q_inclk) { 
        aux_level4_ram_4x1_0_d_flip_flop_12_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_12_0_q_last;
        aux_level4_ram_4x1_0_d_flip_flop_12_1_q_next = !aux_level4_ram_4x1_0_d_flip_flop_12_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_4x1_0_not_7) { 
        aux_level4_ram_4x1_0_d_flip_flop_12_0_q_next = !HIGH; //Preset
        aux_level4_ram_4x1_0_d_flip_flop_12_1_q_next = !aux_level4_ram_4x1_0_not_7; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_4x1_0_d_flip_flop_13_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_13_0_q;
    aux_level4_ram_4x1_0_d_flip_flop_13_1_q_next = aux_level4_ram_4x1_0_d_flip_flop_13_1_q;
    if (aux_level4_ram_4x1_0_node_4 && !aux_level4_ram_4x1_0_d_flip_flop_13_0_q_inclk) { 
        aux_level4_ram_4x1_0_d_flip_flop_13_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_13_0_q_last;
        aux_level4_ram_4x1_0_d_flip_flop_13_1_q_next = !aux_level4_ram_4x1_0_d_flip_flop_13_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_4x1_0_not_7) { 
        aux_level4_ram_4x1_0_d_flip_flop_13_0_q_next = !HIGH; //Preset
        aux_level4_ram_4x1_0_d_flip_flop_13_1_q_next = !aux_level4_ram_4x1_0_not_7; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_4x1_0_d_flip_flop_14_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_14_0_q;
    aux_level4_ram_4x1_0_d_flip_flop_14_1_q_next = aux_level4_ram_4x1_0_d_flip_flop_14_1_q;
    if (aux_level4_ram_4x1_0_node_4 && !aux_level4_ram_4x1_0_d_flip_flop_14_0_q_inclk) { 
        aux_level4_ram_4x1_0_d_flip_flop_14_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_14_0_q_last;
        aux_level4_ram_4x1_0_d_flip_flop_14_1_q_next = !aux_level4_ram_4x1_0_d_flip_flop_14_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_4x1_0_not_7) { 
        aux_level4_ram_4x1_0_d_flip_flop_14_0_q_next = !HIGH; //Preset
        aux_level4_ram_4x1_0_d_flip_flop_14_1_q_next = !aux_level4_ram_4x1_0_not_7; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_15_0_q;
    aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next = aux_level4_ram_4x1_0_d_flip_flop_15_1_q;
    if (aux_level4_ram_4x1_0_node_4 && !aux_level4_ram_4x1_0_d_flip_flop_15_0_q_inclk) { 
        aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_15_0_q_last;
        aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next = !aux_level4_ram_4x1_0_d_flip_flop_15_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_4x1_0_not_7) { 
        aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next = !HIGH; //Preset
        aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next = !aux_level4_ram_4x1_0_not_7; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level4_ram_4x1_0_readmux_16_0 = aux_level4_ram_4x1_0_d_flip_flop_12_0_q;
    aux_ic_input_level4_ram_4x1_0_readmux_16_1 = aux_level4_ram_4x1_0_d_flip_flop_13_0_q;
    aux_ic_input_level4_ram_4x1_0_readmux_16_2 = aux_level4_ram_4x1_0_d_flip_flop_14_0_q;
    aux_ic_input_level4_ram_4x1_0_readmux_16_3 = aux_level4_ram_4x1_0_d_flip_flop_15_0_q;
    aux_ic_input_level4_ram_4x1_0_readmux_16_4 = aux_level4_ram_4x1_0_node_0;
    aux_ic_input_level4_ram_4x1_0_readmux_16_5 = aux_level4_ram_4x1_0_node_1;
    aux_ic_input_level4_ram_4x1_0_readmux_16_6 = HIGH;
    aux_level4_ram_4x1_0_readmux_16_node_0 = aux_ic_input_level4_ram_4x1_0_readmux_16_0;
    aux_level4_ram_4x1_0_readmux_16_node_1 = aux_ic_input_level4_ram_4x1_0_readmux_16_1;
    aux_level4_ram_4x1_0_readmux_16_node_2 = aux_ic_input_level4_ram_4x1_0_readmux_16_2;
    aux_level4_ram_4x1_0_readmux_16_node_3 = aux_ic_input_level4_ram_4x1_0_readmux_16_3;
    aux_level4_ram_4x1_0_readmux_16_node_4 = aux_ic_input_level4_ram_4x1_0_readmux_16_4;
    aux_level4_ram_4x1_0_readmux_16_node_5 = aux_ic_input_level4_ram_4x1_0_readmux_16_5;
    aux_level4_ram_4x1_0_readmux_16_node_7 = aux_ic_input_level4_ram_4x1_0_readmux_16_6;
    //Multiplexer
    if ((aux_level4_ram_4x1_0_readmux_16_node_4 + (aux_level4_ram_4x1_0_readmux_16_node_5 << 1)) == 0) {
        aux_level4_ram_4x1_0_readmux_16_mux_6 = aux_level4_ram_4x1_0_readmux_16_node_0;
    } else if ((aux_level4_ram_4x1_0_readmux_16_node_4 + (aux_level4_ram_4x1_0_readmux_16_node_5 << 1)) == 1) {
        aux_level4_ram_4x1_0_readmux_16_mux_6 = aux_level4_ram_4x1_0_readmux_16_node_1;
    } else if ((aux_level4_ram_4x1_0_readmux_16_node_4 + (aux_level4_ram_4x1_0_readmux_16_node_5 << 1)) == 2) {
        aux_level4_ram_4x1_0_readmux_16_mux_6 = aux_level4_ram_4x1_0_readmux_16_node_2;
    } else if ((aux_level4_ram_4x1_0_readmux_16_node_4 + (aux_level4_ram_4x1_0_readmux_16_node_5 << 1)) == 3) {
        aux_level4_ram_4x1_0_readmux_16_mux_6 = aux_level4_ram_4x1_0_readmux_16_node_3;
    } else {
        aux_level4_ram_4x1_0_readmux_16_mux_6 = LOW;
    }
    //End of Multiplexer
    aux_level4_ram_4x1_0_readmux_16_and_8 = aux_level4_ram_4x1_0_readmux_16_mux_6 && aux_level4_ram_4x1_0_readmux_16_node_7;
    aux_level4_ram_4x1_0_readmux_16_node_9 = aux_level4_ram_4x1_0_readmux_16_and_8;
    aux_level4_ram_4x1_0_readmux_16_out = aux_level4_ram_4x1_0_readmux_16_node_9;
    // End IC: ReadMux
    aux_level4_ram_4x1_0_node_17 = aux_level4_ram_4x1_0_readmux_16_out;
    aux_level4_ram_4x1_0_dataout = aux_level4_ram_4x1_0_node_17;
    // End IC: LEVEL4_RAM_4X1
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level4_ram_4x1_0_d_flip_flop_12_0_q_inclk = aux_level4_ram_4x1_0_node_4;
    aux_level4_ram_4x1_0_d_flip_flop_12_0_q_last = aux_level4_ram_4x1_0_mux_8;
    aux_level4_ram_4x1_0_d_flip_flop_13_0_q_inclk = aux_level4_ram_4x1_0_node_4;
    aux_level4_ram_4x1_0_d_flip_flop_13_0_q_last = aux_level4_ram_4x1_0_mux_9;
    aux_level4_ram_4x1_0_d_flip_flop_14_0_q_inclk = aux_level4_ram_4x1_0_node_4;
    aux_level4_ram_4x1_0_d_flip_flop_14_0_q_last = aux_level4_ram_4x1_0_mux_10;
    aux_level4_ram_4x1_0_d_flip_flop_15_0_q_inclk = aux_level4_ram_4x1_0_node_4;
    aux_level4_ram_4x1_0_d_flip_flop_15_0_q_last = aux_level4_ram_4x1_0_mux_11;
    // All outputs at once. //
    aux_level4_ram_4x1_0_d_flip_flop_12_0_q = aux_level4_ram_4x1_0_d_flip_flop_12_0_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_12_1_q = aux_level4_ram_4x1_0_d_flip_flop_12_1_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_13_0_q = aux_level4_ram_4x1_0_d_flip_flop_13_0_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_13_1_q = aux_level4_ram_4x1_0_d_flip_flop_13_1_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_14_0_q = aux_level4_ram_4x1_0_d_flip_flop_14_0_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_14_1_q = aux_level4_ram_4x1_0_d_flip_flop_14_1_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_15_0_q = aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_15_1_q = aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next;
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);
    input_switch5_val = digitalRead(input_switch5);
    input_switch6_val = digitalRead(input_switch6);

    // Updating clocks. //

    g_sample = true;
    for (int s = 0; s < 10; s++) { computeLogic(); }
    commitFlipFlops();
    g_sample = false;
    for (int s = 0; s < 10; s++) { computeLogic(); }

    // Writing output data. //
    digitalWrite(led1_1, aux_level4_ram_4x1_0_dataout);
}
