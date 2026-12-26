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
const int input_switch5 = A4;
const int input_switch6 = A5;
const int input_switch7 = 2;

/* ========= Outputs ========== */
const int led1_1 = 3;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
// IC: LEVEL4_RAM_8X1
bool aux_level4_ram_8x1_0_dataout = LOW;
bool aux_level4_ram_8x1_0_node_0 = LOW;
bool aux_level4_ram_8x1_0_node_1 = LOW;
bool aux_level4_ram_8x1_0_node_2 = LOW;
bool aux_level4_ram_8x1_0_node_3 = LOW;
bool aux_level4_ram_8x1_0_node_4 = LOW;
bool aux_level4_ram_8x1_0_node_5 = LOW;
bool aux_level4_ram_8x1_0_node_6 = LOW;
// IC: WriteDecoder
bool aux_level4_ram_8x1_0_writedecoder_7_out0 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_out1_1 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_out2_2 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_out3_3 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_out4_4 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_out5_5 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_out6_6 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_out7_7 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_0 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_1 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_2 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_not_3 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_not_4 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_not_5 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_6 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_and_7 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_8 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_and_9 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_10 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_and_11 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_12 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_and_13 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_14 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_and_15 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_16 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_and_17 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_18 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_and_19 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_20 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_and_21 = LOW;
bool aux_level4_ram_8x1_0_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level4_ram_8x1_0_writedecoder_7_0 = LOW;
bool aux_ic_input_level4_ram_8x1_0_writedecoder_7_1 = LOW;
bool aux_ic_input_level4_ram_8x1_0_writedecoder_7_2 = LOW;
bool aux_ic_input_level4_ram_8x1_0_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level4_ram_8x1_0_not_8 = LOW;
bool aux_level4_ram_8x1_0_mux_9 = LOW;
bool aux_level4_ram_8x1_0_mux_10 = LOW;
bool aux_level4_ram_8x1_0_mux_11 = LOW;
bool aux_level4_ram_8x1_0_mux_12 = LOW;
bool aux_level4_ram_8x1_0_mux_13 = LOW;
bool aux_level4_ram_8x1_0_mux_14 = LOW;
bool aux_level4_ram_8x1_0_mux_15 = LOW;
bool aux_level4_ram_8x1_0_mux_16 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_17_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_17_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_17_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_17_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_17_0_q_last = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_18_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_18_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_18_0_q_last = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_19_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_19_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_19_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_19_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_19_0_q_last = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_20_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_20_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_20_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_20_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_20_0_q_last = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_21_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_21_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_21_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_21_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_21_0_q_last = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_22_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_22_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_22_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_22_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_22_0_q_last = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_23_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_23_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_23_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_23_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_23_0_q_last = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_24_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_24_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_24_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_24_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level4_ram_8x1_0_readmux_25_out = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_0 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_1 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_2 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_3 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_4 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_5 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_6 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_7 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_8 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_9 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_10 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_mux_11 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_12 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_and_13 = LOW;
bool aux_level4_ram_8x1_0_readmux_25_node_14 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_0 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_1 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_2 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_3 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_4 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_5 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_6 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_7 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_8 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_9 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_10 = LOW;
bool aux_ic_input_level4_ram_8x1_0_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level4_ram_8x1_0_node_26 = LOW;
bool aux_ic_input_level4_ram_8x1_0_0 = LOW;
bool aux_ic_input_level4_ram_8x1_0_1 = LOW;
bool aux_ic_input_level4_ram_8x1_0_2 = LOW;
bool aux_ic_input_level4_ram_8x1_0_3 = LOW;
bool aux_ic_input_level4_ram_8x1_0_4 = LOW;
bool aux_ic_input_level4_ram_8x1_0_5 = LOW;
bool aux_ic_input_level4_ram_8x1_0_6 = LOW;
// End IC: LEVEL4_RAM_8X1

bool g_sample = true;

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(input_switch7, INPUT);
    pinMode(led1_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_RAM_8X1
    aux_ic_input_level4_ram_8x1_0_0 = input_switch1_val;
    aux_ic_input_level4_ram_8x1_0_1 = input_switch2_val;
    aux_ic_input_level4_ram_8x1_0_2 = input_switch3_val;
    aux_ic_input_level4_ram_8x1_0_3 = input_switch4_val;
    aux_ic_input_level4_ram_8x1_0_4 = input_switch5_val;
    aux_ic_input_level4_ram_8x1_0_5 = input_switch6_val;
    aux_ic_input_level4_ram_8x1_0_6 = input_switch7_val;
    aux_level4_ram_8x1_0_node_0 = aux_ic_input_level4_ram_8x1_0_0;
    aux_level4_ram_8x1_0_node_1 = aux_ic_input_level4_ram_8x1_0_1;
    aux_level4_ram_8x1_0_node_2 = aux_ic_input_level4_ram_8x1_0_2;
    aux_level4_ram_8x1_0_node_4 = aux_ic_input_level4_ram_8x1_0_4;
    aux_level4_ram_8x1_0_node_3 = aux_ic_input_level4_ram_8x1_0_3;
    aux_level4_ram_8x1_0_node_6 = aux_ic_input_level4_ram_8x1_0_6;
    aux_level4_ram_8x1_0_node_5 = aux_ic_input_level4_ram_8x1_0_5;
    // IC: WriteDecoder
    aux_ic_input_level4_ram_8x1_0_writedecoder_7_0 = aux_level4_ram_8x1_0_node_0;
    aux_ic_input_level4_ram_8x1_0_writedecoder_7_1 = aux_level4_ram_8x1_0_node_1;
    aux_ic_input_level4_ram_8x1_0_writedecoder_7_2 = aux_level4_ram_8x1_0_node_2;
    aux_ic_input_level4_ram_8x1_0_writedecoder_7_3 = aux_level4_ram_8x1_0_node_4;
    aux_level4_ram_8x1_0_writedecoder_7_node_0 = aux_ic_input_level4_ram_8x1_0_writedecoder_7_0;
    aux_level4_ram_8x1_0_writedecoder_7_node_1 = aux_ic_input_level4_ram_8x1_0_writedecoder_7_1;
    aux_level4_ram_8x1_0_writedecoder_7_node_2 = aux_ic_input_level4_ram_8x1_0_writedecoder_7_2;
    aux_level4_ram_8x1_0_writedecoder_7_node_6 = aux_ic_input_level4_ram_8x1_0_writedecoder_7_3;
    aux_level4_ram_8x1_0_writedecoder_7_not_3 = !aux_level4_ram_8x1_0_writedecoder_7_node_0;
    aux_level4_ram_8x1_0_writedecoder_7_not_4 = !aux_level4_ram_8x1_0_writedecoder_7_node_1;
    aux_level4_ram_8x1_0_writedecoder_7_not_5 = !aux_level4_ram_8x1_0_writedecoder_7_node_2;
    aux_level4_ram_8x1_0_writedecoder_7_and_7 = aux_level4_ram_8x1_0_writedecoder_7_not_3 && aux_level4_ram_8x1_0_writedecoder_7_not_4 && aux_level4_ram_8x1_0_writedecoder_7_not_5 && aux_level4_ram_8x1_0_writedecoder_7_node_6;
    aux_level4_ram_8x1_0_writedecoder_7_and_9 = aux_level4_ram_8x1_0_writedecoder_7_node_0 && aux_level4_ram_8x1_0_writedecoder_7_not_4 && aux_level4_ram_8x1_0_writedecoder_7_not_5 && aux_level4_ram_8x1_0_writedecoder_7_node_6;
    aux_level4_ram_8x1_0_writedecoder_7_and_11 = aux_level4_ram_8x1_0_writedecoder_7_not_3 && aux_level4_ram_8x1_0_writedecoder_7_node_1 && aux_level4_ram_8x1_0_writedecoder_7_not_5 && aux_level4_ram_8x1_0_writedecoder_7_node_6;
    aux_level4_ram_8x1_0_writedecoder_7_and_13 = aux_level4_ram_8x1_0_writedecoder_7_node_0 && aux_level4_ram_8x1_0_writedecoder_7_node_1 && aux_level4_ram_8x1_0_writedecoder_7_not_5 && aux_level4_ram_8x1_0_writedecoder_7_node_6;
    aux_level4_ram_8x1_0_writedecoder_7_and_15 = aux_level4_ram_8x1_0_writedecoder_7_not_3 && aux_level4_ram_8x1_0_writedecoder_7_not_4 && aux_level4_ram_8x1_0_writedecoder_7_node_2 && aux_level4_ram_8x1_0_writedecoder_7_node_6;
    aux_level4_ram_8x1_0_writedecoder_7_and_17 = aux_level4_ram_8x1_0_writedecoder_7_node_0 && aux_level4_ram_8x1_0_writedecoder_7_not_4 && aux_level4_ram_8x1_0_writedecoder_7_node_2 && aux_level4_ram_8x1_0_writedecoder_7_node_6;
    aux_level4_ram_8x1_0_writedecoder_7_and_19 = aux_level4_ram_8x1_0_writedecoder_7_not_3 && aux_level4_ram_8x1_0_writedecoder_7_node_1 && aux_level4_ram_8x1_0_writedecoder_7_node_2 && aux_level4_ram_8x1_0_writedecoder_7_node_6;
    aux_level4_ram_8x1_0_writedecoder_7_and_21 = aux_level4_ram_8x1_0_writedecoder_7_node_0 && aux_level4_ram_8x1_0_writedecoder_7_node_1 && aux_level4_ram_8x1_0_writedecoder_7_node_2 && aux_level4_ram_8x1_0_writedecoder_7_node_6;
    aux_level4_ram_8x1_0_writedecoder_7_node_8 = aux_level4_ram_8x1_0_writedecoder_7_and_7;
    aux_level4_ram_8x1_0_writedecoder_7_node_10 = aux_level4_ram_8x1_0_writedecoder_7_and_9;
    aux_level4_ram_8x1_0_writedecoder_7_node_12 = aux_level4_ram_8x1_0_writedecoder_7_and_11;
    aux_level4_ram_8x1_0_writedecoder_7_node_14 = aux_level4_ram_8x1_0_writedecoder_7_and_13;
    aux_level4_ram_8x1_0_writedecoder_7_node_16 = aux_level4_ram_8x1_0_writedecoder_7_and_15;
    aux_level4_ram_8x1_0_writedecoder_7_node_18 = aux_level4_ram_8x1_0_writedecoder_7_and_17;
    aux_level4_ram_8x1_0_writedecoder_7_node_20 = aux_level4_ram_8x1_0_writedecoder_7_and_19;
    aux_level4_ram_8x1_0_writedecoder_7_node_22 = aux_level4_ram_8x1_0_writedecoder_7_and_21;
    aux_level4_ram_8x1_0_writedecoder_7_out0 = aux_level4_ram_8x1_0_writedecoder_7_node_8;
    aux_level4_ram_8x1_0_writedecoder_7_out1_1 = aux_level4_ram_8x1_0_writedecoder_7_node_10;
    aux_level4_ram_8x1_0_writedecoder_7_out2_2 = aux_level4_ram_8x1_0_writedecoder_7_node_12;
    aux_level4_ram_8x1_0_writedecoder_7_out3_3 = aux_level4_ram_8x1_0_writedecoder_7_node_14;
    aux_level4_ram_8x1_0_writedecoder_7_out4_4 = aux_level4_ram_8x1_0_writedecoder_7_node_16;
    aux_level4_ram_8x1_0_writedecoder_7_out5_5 = aux_level4_ram_8x1_0_writedecoder_7_node_18;
    aux_level4_ram_8x1_0_writedecoder_7_out6_6 = aux_level4_ram_8x1_0_writedecoder_7_node_20;
    aux_level4_ram_8x1_0_writedecoder_7_out7_7 = aux_level4_ram_8x1_0_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level4_ram_8x1_0_not_8 = !aux_level4_ram_8x1_0_node_6;
    //Multiplexer
    if ((aux_level4_ram_8x1_0_writedecoder_7_out0) == 0) {
        aux_level4_ram_8x1_0_mux_9 = aux_level4_ram_8x1_0_d_flip_flop_17_0_q;
    } else if ((aux_level4_ram_8x1_0_writedecoder_7_out0) == 1) {
        aux_level4_ram_8x1_0_mux_9 = aux_level4_ram_8x1_0_node_3;
    } else {
        aux_level4_ram_8x1_0_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_writedecoder_7_out1_1) == 0) {
        aux_level4_ram_8x1_0_mux_10 = aux_level4_ram_8x1_0_d_flip_flop_18_0_q;
    } else if ((aux_level4_ram_8x1_0_writedecoder_7_out1_1) == 1) {
        aux_level4_ram_8x1_0_mux_10 = aux_level4_ram_8x1_0_node_3;
    } else {
        aux_level4_ram_8x1_0_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_writedecoder_7_out2_2) == 0) {
        aux_level4_ram_8x1_0_mux_11 = aux_level4_ram_8x1_0_d_flip_flop_19_0_q;
    } else if ((aux_level4_ram_8x1_0_writedecoder_7_out2_2) == 1) {
        aux_level4_ram_8x1_0_mux_11 = aux_level4_ram_8x1_0_node_3;
    } else {
        aux_level4_ram_8x1_0_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_writedecoder_7_out3_3) == 0) {
        aux_level4_ram_8x1_0_mux_12 = aux_level4_ram_8x1_0_d_flip_flop_20_0_q;
    } else if ((aux_level4_ram_8x1_0_writedecoder_7_out3_3) == 1) {
        aux_level4_ram_8x1_0_mux_12 = aux_level4_ram_8x1_0_node_3;
    } else {
        aux_level4_ram_8x1_0_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_writedecoder_7_out4_4) == 0) {
        aux_level4_ram_8x1_0_mux_13 = aux_level4_ram_8x1_0_d_flip_flop_21_0_q;
    } else if ((aux_level4_ram_8x1_0_writedecoder_7_out4_4) == 1) {
        aux_level4_ram_8x1_0_mux_13 = aux_level4_ram_8x1_0_node_3;
    } else {
        aux_level4_ram_8x1_0_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_writedecoder_7_out5_5) == 0) {
        aux_level4_ram_8x1_0_mux_14 = aux_level4_ram_8x1_0_d_flip_flop_22_0_q;
    } else if ((aux_level4_ram_8x1_0_writedecoder_7_out5_5) == 1) {
        aux_level4_ram_8x1_0_mux_14 = aux_level4_ram_8x1_0_node_3;
    } else {
        aux_level4_ram_8x1_0_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_writedecoder_7_out6_6) == 0) {
        aux_level4_ram_8x1_0_mux_15 = aux_level4_ram_8x1_0_d_flip_flop_23_0_q;
    } else if ((aux_level4_ram_8x1_0_writedecoder_7_out6_6) == 1) {
        aux_level4_ram_8x1_0_mux_15 = aux_level4_ram_8x1_0_node_3;
    } else {
        aux_level4_ram_8x1_0_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_writedecoder_7_out7_7) == 0) {
        aux_level4_ram_8x1_0_mux_16 = aux_level4_ram_8x1_0_d_flip_flop_24_0_q;
    } else if ((aux_level4_ram_8x1_0_writedecoder_7_out7_7) == 1) {
        aux_level4_ram_8x1_0_mux_16 = aux_level4_ram_8x1_0_node_3;
    } else {
        aux_level4_ram_8x1_0_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_17_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_17_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_17_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_17_1_q;
    if (aux_level4_ram_8x1_0_node_5 && !aux_level4_ram_8x1_0_d_flip_flop_17_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_17_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_17_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_17_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_not_8) { 
        aux_level4_ram_8x1_0_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_17_1_q_next = !aux_level4_ram_8x1_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_18_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_18_1_q;
    if (aux_level4_ram_8x1_0_node_5 && !aux_level4_ram_8x1_0_d_flip_flop_18_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_18_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_not_8) { 
        aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next = !aux_level4_ram_8x1_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_19_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_19_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_19_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_19_1_q;
    if (aux_level4_ram_8x1_0_node_5 && !aux_level4_ram_8x1_0_d_flip_flop_19_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_19_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_19_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_19_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_not_8) { 
        aux_level4_ram_8x1_0_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_19_1_q_next = !aux_level4_ram_8x1_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_20_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_20_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_20_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_20_1_q;
    if (aux_level4_ram_8x1_0_node_5 && !aux_level4_ram_8x1_0_d_flip_flop_20_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_20_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_20_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_20_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_not_8) { 
        aux_level4_ram_8x1_0_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_20_1_q_next = !aux_level4_ram_8x1_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_21_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_21_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_21_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_21_1_q;
    if (aux_level4_ram_8x1_0_node_5 && !aux_level4_ram_8x1_0_d_flip_flop_21_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_21_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_21_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_21_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_not_8) { 
        aux_level4_ram_8x1_0_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_21_1_q_next = !aux_level4_ram_8x1_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_22_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_22_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_22_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_22_1_q;
    if (aux_level4_ram_8x1_0_node_5 && !aux_level4_ram_8x1_0_d_flip_flop_22_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_22_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_22_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_22_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_not_8) { 
        aux_level4_ram_8x1_0_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_22_1_q_next = !aux_level4_ram_8x1_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_23_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_23_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_23_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_23_1_q;
    if (aux_level4_ram_8x1_0_node_5 && !aux_level4_ram_8x1_0_d_flip_flop_23_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_23_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_23_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_23_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_not_8) { 
        aux_level4_ram_8x1_0_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_23_1_q_next = !aux_level4_ram_8x1_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_24_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_24_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_24_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_24_1_q;
    if (aux_level4_ram_8x1_0_node_5 && !aux_level4_ram_8x1_0_d_flip_flop_24_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_24_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_24_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_24_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_not_8) { 
        aux_level4_ram_8x1_0_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_24_1_q_next = !aux_level4_ram_8x1_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level4_ram_8x1_0_readmux_25_0 = aux_level4_ram_8x1_0_d_flip_flop_17_0_q;
    aux_ic_input_level4_ram_8x1_0_readmux_25_1 = aux_level4_ram_8x1_0_d_flip_flop_18_0_q;
    aux_ic_input_level4_ram_8x1_0_readmux_25_2 = aux_level4_ram_8x1_0_d_flip_flop_19_0_q;
    aux_ic_input_level4_ram_8x1_0_readmux_25_3 = aux_level4_ram_8x1_0_d_flip_flop_20_0_q;
    aux_ic_input_level4_ram_8x1_0_readmux_25_4 = aux_level4_ram_8x1_0_d_flip_flop_21_0_q;
    aux_ic_input_level4_ram_8x1_0_readmux_25_5 = aux_level4_ram_8x1_0_d_flip_flop_22_0_q;
    aux_ic_input_level4_ram_8x1_0_readmux_25_6 = aux_level4_ram_8x1_0_d_flip_flop_23_0_q;
    aux_ic_input_level4_ram_8x1_0_readmux_25_7 = aux_level4_ram_8x1_0_d_flip_flop_24_0_q;
    aux_ic_input_level4_ram_8x1_0_readmux_25_8 = aux_level4_ram_8x1_0_node_0;
    aux_ic_input_level4_ram_8x1_0_readmux_25_9 = aux_level4_ram_8x1_0_node_1;
    aux_ic_input_level4_ram_8x1_0_readmux_25_10 = aux_level4_ram_8x1_0_node_2;
    aux_ic_input_level4_ram_8x1_0_readmux_25_11 = HIGH;
    aux_level4_ram_8x1_0_readmux_25_node_0 = aux_ic_input_level4_ram_8x1_0_readmux_25_0;
    aux_level4_ram_8x1_0_readmux_25_node_1 = aux_ic_input_level4_ram_8x1_0_readmux_25_1;
    aux_level4_ram_8x1_0_readmux_25_node_2 = aux_ic_input_level4_ram_8x1_0_readmux_25_2;
    aux_level4_ram_8x1_0_readmux_25_node_3 = aux_ic_input_level4_ram_8x1_0_readmux_25_3;
    aux_level4_ram_8x1_0_readmux_25_node_4 = aux_ic_input_level4_ram_8x1_0_readmux_25_4;
    aux_level4_ram_8x1_0_readmux_25_node_5 = aux_ic_input_level4_ram_8x1_0_readmux_25_5;
    aux_level4_ram_8x1_0_readmux_25_node_6 = aux_ic_input_level4_ram_8x1_0_readmux_25_6;
    aux_level4_ram_8x1_0_readmux_25_node_7 = aux_ic_input_level4_ram_8x1_0_readmux_25_7;
    aux_level4_ram_8x1_0_readmux_25_node_8 = aux_ic_input_level4_ram_8x1_0_readmux_25_8;
    aux_level4_ram_8x1_0_readmux_25_node_9 = aux_ic_input_level4_ram_8x1_0_readmux_25_9;
    aux_level4_ram_8x1_0_readmux_25_node_10 = aux_ic_input_level4_ram_8x1_0_readmux_25_10;
    aux_level4_ram_8x1_0_readmux_25_node_12 = aux_ic_input_level4_ram_8x1_0_readmux_25_11;
    //Multiplexer
    if ((aux_level4_ram_8x1_0_readmux_25_node_8 + (aux_level4_ram_8x1_0_readmux_25_node_9 + (aux_level4_ram_8x1_0_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = aux_level4_ram_8x1_0_readmux_25_node_0;
    } else if ((aux_level4_ram_8x1_0_readmux_25_node_8 + (aux_level4_ram_8x1_0_readmux_25_node_9 + (aux_level4_ram_8x1_0_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = aux_level4_ram_8x1_0_readmux_25_node_1;
    } else if ((aux_level4_ram_8x1_0_readmux_25_node_8 + (aux_level4_ram_8x1_0_readmux_25_node_9 + (aux_level4_ram_8x1_0_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = aux_level4_ram_8x1_0_readmux_25_node_2;
    } else if ((aux_level4_ram_8x1_0_readmux_25_node_8 + (aux_level4_ram_8x1_0_readmux_25_node_9 + (aux_level4_ram_8x1_0_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = aux_level4_ram_8x1_0_readmux_25_node_3;
    } else if ((aux_level4_ram_8x1_0_readmux_25_node_8 + (aux_level4_ram_8x1_0_readmux_25_node_9 + (aux_level4_ram_8x1_0_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = aux_level4_ram_8x1_0_readmux_25_node_4;
    } else if ((aux_level4_ram_8x1_0_readmux_25_node_8 + (aux_level4_ram_8x1_0_readmux_25_node_9 + (aux_level4_ram_8x1_0_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = aux_level4_ram_8x1_0_readmux_25_node_5;
    } else if ((aux_level4_ram_8x1_0_readmux_25_node_8 + (aux_level4_ram_8x1_0_readmux_25_node_9 + (aux_level4_ram_8x1_0_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = aux_level4_ram_8x1_0_readmux_25_node_6;
    } else if ((aux_level4_ram_8x1_0_readmux_25_node_8 + (aux_level4_ram_8x1_0_readmux_25_node_9 + (aux_level4_ram_8x1_0_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = aux_level4_ram_8x1_0_readmux_25_node_7;
    } else {
        aux_level4_ram_8x1_0_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level4_ram_8x1_0_readmux_25_and_13 = aux_level4_ram_8x1_0_readmux_25_mux_11 && aux_level4_ram_8x1_0_readmux_25_node_12;
    aux_level4_ram_8x1_0_readmux_25_node_14 = aux_level4_ram_8x1_0_readmux_25_and_13;
    aux_level4_ram_8x1_0_readmux_25_out = aux_level4_ram_8x1_0_readmux_25_node_14;
    // End IC: ReadMux
    aux_level4_ram_8x1_0_node_26 = aux_level4_ram_8x1_0_readmux_25_out;
    aux_level4_ram_8x1_0_dataout = aux_level4_ram_8x1_0_node_26;
    // End IC: LEVEL4_RAM_8X1
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level4_ram_8x1_0_d_flip_flop_17_0_q_inclk = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_d_flip_flop_17_0_q_last = aux_level4_ram_8x1_0_mux_9;
    aux_level4_ram_8x1_0_d_flip_flop_18_0_q_inclk = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_d_flip_flop_18_0_q_last = aux_level4_ram_8x1_0_mux_10;
    aux_level4_ram_8x1_0_d_flip_flop_19_0_q_inclk = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_d_flip_flop_19_0_q_last = aux_level4_ram_8x1_0_mux_11;
    aux_level4_ram_8x1_0_d_flip_flop_20_0_q_inclk = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_d_flip_flop_20_0_q_last = aux_level4_ram_8x1_0_mux_12;
    aux_level4_ram_8x1_0_d_flip_flop_21_0_q_inclk = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_d_flip_flop_21_0_q_last = aux_level4_ram_8x1_0_mux_13;
    aux_level4_ram_8x1_0_d_flip_flop_22_0_q_inclk = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_d_flip_flop_22_0_q_last = aux_level4_ram_8x1_0_mux_14;
    aux_level4_ram_8x1_0_d_flip_flop_23_0_q_inclk = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_d_flip_flop_23_0_q_last = aux_level4_ram_8x1_0_mux_15;
    aux_level4_ram_8x1_0_d_flip_flop_24_0_q_inclk = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_d_flip_flop_24_0_q_last = aux_level4_ram_8x1_0_mux_16;
    // All outputs at once. //
    aux_level4_ram_8x1_0_d_flip_flop_17_0_q = aux_level4_ram_8x1_0_d_flip_flop_17_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_17_1_q = aux_level4_ram_8x1_0_d_flip_flop_17_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_18_0_q = aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_18_1_q = aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_19_0_q = aux_level4_ram_8x1_0_d_flip_flop_19_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_19_1_q = aux_level4_ram_8x1_0_d_flip_flop_19_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_20_0_q = aux_level4_ram_8x1_0_d_flip_flop_20_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_20_1_q = aux_level4_ram_8x1_0_d_flip_flop_20_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_21_0_q = aux_level4_ram_8x1_0_d_flip_flop_21_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_21_1_q = aux_level4_ram_8x1_0_d_flip_flop_21_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_22_0_q = aux_level4_ram_8x1_0_d_flip_flop_22_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_22_1_q = aux_level4_ram_8x1_0_d_flip_flop_22_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_23_0_q = aux_level4_ram_8x1_0_d_flip_flop_23_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_23_1_q = aux_level4_ram_8x1_0_d_flip_flop_23_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_24_0_q = aux_level4_ram_8x1_0_d_flip_flop_24_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_24_1_q = aux_level4_ram_8x1_0_d_flip_flop_24_1_q_next;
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

    // Updating clocks. //

    g_sample = true;
    for (int s = 0; s < 10; s++) { computeLogic(); }
    commitFlipFlops();
    g_sample = false;
    for (int s = 0; s < 10; s++) { computeLogic(); }

    // Writing output data. //
    digitalWrite(led1_1, aux_level4_ram_8x1_0_dataout);
}
