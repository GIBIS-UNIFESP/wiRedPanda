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
// IC: WHICH WORD
bool aux_level4_ram_4x1_0_which_word_6_out0 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_out1_1 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_out2_2 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_out3_3 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_0 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_1 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_2 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_and_3 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_and_4 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_and_5 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_and_6 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_7 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_not_8 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_9 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_10 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_11 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_12 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_13 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_not_14 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_15 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_16 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_17 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_18 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_19 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_20 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_21 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_22 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_23 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_24 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_25 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_26 = LOW;
bool aux_level4_ram_4x1_0_which_word_6_node_27 = LOW;
bool aux_ic_input_level4_ram_4x1_0_which_word_6_0 = LOW;
bool aux_ic_input_level4_ram_4x1_0_which_word_6_1 = LOW;
bool aux_ic_input_level4_ram_4x1_0_which_word_6_2 = LOW;
// End IC: WHICH WORD
bool aux_level4_ram_4x1_0_node_7 = LOW;
bool aux_level4_ram_4x1_0_node_8 = LOW;
bool aux_level4_ram_4x1_0_node_9 = LOW;
bool aux_level4_ram_4x1_0_node_10 = LOW;
bool aux_level4_ram_4x1_0_node_11 = LOW;
bool aux_level4_ram_4x1_0_node_12 = LOW;
// IC: READ
bool aux_level4_ram_4x1_0_read_13_out = LOW;
bool aux_level4_ram_4x1_0_read_13_node_0 = LOW;
bool aux_level4_ram_4x1_0_read_13_node_1 = LOW;
bool aux_level4_ram_4x1_0_read_13_node_2 = LOW;
bool aux_level4_ram_4x1_0_read_13_node_3 = LOW;
bool aux_level4_ram_4x1_0_read_13_mux_4 = LOW;
bool aux_level4_ram_4x1_0_read_13_node_5 = LOW;
bool aux_level4_ram_4x1_0_read_13_node_6 = LOW;
bool aux_level4_ram_4x1_0_read_13_node_7 = LOW;
bool aux_level4_ram_4x1_0_read_13_and_8 = LOW;
bool aux_level4_ram_4x1_0_read_13_node_9 = LOW;
bool aux_level4_ram_4x1_0_read_13_node_10 = LOW;
bool aux_ic_input_level4_ram_4x1_0_read_13_0 = LOW;
bool aux_ic_input_level4_ram_4x1_0_read_13_1 = LOW;
bool aux_ic_input_level4_ram_4x1_0_read_13_2 = LOW;
bool aux_ic_input_level4_ram_4x1_0_read_13_3 = LOW;
bool aux_ic_input_level4_ram_4x1_0_read_13_4 = LOW;
bool aux_ic_input_level4_ram_4x1_0_read_13_5 = LOW;
bool aux_ic_input_level4_ram_4x1_0_read_13_6 = LOW;
// End IC: READ
bool aux_level4_ram_4x1_0_mux_14 = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_15_0_q = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_15_1_q = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_15_0_q_inclk = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_15_0_q_last = LOW;
bool aux_level4_ram_4x1_0_node_16 = LOW;
bool aux_level4_ram_4x1_0_node_17 = LOW;
bool aux_level4_ram_4x1_0_node_18 = LOW;
bool aux_level4_ram_4x1_0_node_19 = LOW;
bool aux_level4_ram_4x1_0_node_20 = LOW;
bool aux_level4_ram_4x1_0_node_21 = LOW;
bool aux_level4_ram_4x1_0_node_22 = LOW;
bool aux_level4_ram_4x1_0_node_23 = LOW;
bool aux_level4_ram_4x1_0_node_24 = LOW;
bool aux_level4_ram_4x1_0_mux_25 = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_26_0_q = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_26_0_q_next = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_26_1_q = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_26_1_q_next = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_26_0_q_inclk = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_26_0_q_last = LOW;
bool aux_level4_ram_4x1_0_node_27 = LOW;
bool aux_level4_ram_4x1_0_node_28 = LOW;
bool aux_level4_ram_4x1_0_node_29 = LOW;
bool aux_level4_ram_4x1_0_node_30 = LOW;
bool aux_level4_ram_4x1_0_node_31 = LOW;
bool aux_level4_ram_4x1_0_node_32 = LOW;
bool aux_level4_ram_4x1_0_node_33 = LOW;
bool aux_level4_ram_4x1_0_node_34 = LOW;
bool aux_level4_ram_4x1_0_node_35 = LOW;
bool aux_level4_ram_4x1_0_mux_36 = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_37_0_q = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_37_0_q_next = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_37_1_q = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_37_1_q_next = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_37_0_q_inclk = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_37_0_q_last = LOW;
bool aux_level4_ram_4x1_0_node_38 = LOW;
bool aux_level4_ram_4x1_0_node_39 = LOW;
bool aux_level4_ram_4x1_0_node_40 = LOW;
bool aux_level4_ram_4x1_0_node_41 = LOW;
bool aux_level4_ram_4x1_0_node_42 = LOW;
bool aux_level4_ram_4x1_0_node_43 = LOW;
bool aux_level4_ram_4x1_0_node_44 = LOW;
bool aux_level4_ram_4x1_0_node_45 = LOW;
bool aux_level4_ram_4x1_0_node_46 = LOW;
bool aux_level4_ram_4x1_0_mux_47 = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_48_0_q = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_48_0_q_next = LOW;
bool aux_level4_ram_4x1_0_d_flip_flop_48_1_q = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_48_1_q_next = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_48_0_q_inclk = HIGH;
bool aux_level4_ram_4x1_0_d_flip_flop_48_0_q_last = LOW;
bool aux_level4_ram_4x1_0_node_49 = LOW;
bool aux_level4_ram_4x1_0_node_50 = LOW;
bool aux_level4_ram_4x1_0_node_51 = LOW;
bool aux_level4_ram_4x1_0_node_52 = LOW;
bool aux_level4_ram_4x1_0_node_53 = LOW;
bool aux_level4_ram_4x1_0_node_54 = LOW;
bool aux_level4_ram_4x1_0_node_55 = LOW;
bool aux_level4_ram_4x1_0_node_56 = LOW;
bool aux_level4_ram_4x1_0_node_57 = LOW;
bool aux_level4_ram_4x1_0_node_58 = LOW;
bool aux_level4_ram_4x1_0_node_59 = LOW;
bool aux_level4_ram_4x1_0_node_60 = LOW;
bool aux_level4_ram_4x1_0_node_61 = LOW;
bool aux_level4_ram_4x1_0_node_62 = LOW;
bool aux_level4_ram_4x1_0_node_63 = LOW;
bool aux_level4_ram_4x1_0_node_64 = LOW;
bool aux_level4_ram_4x1_0_node_65 = LOW;
bool aux_level4_ram_4x1_0_node_66 = LOW;
bool aux_level4_ram_4x1_0_node_67 = LOW;
bool aux_level4_ram_4x1_0_not_68 = LOW;
bool aux_level4_ram_4x1_0_node_69 = LOW;
bool aux_level4_ram_4x1_0_node_70 = LOW;
bool aux_level4_ram_4x1_0_node_71 = LOW;
bool aux_level4_ram_4x1_0_node_72 = LOW;
bool aux_level4_ram_4x1_0_node_73 = LOW;
bool aux_level4_ram_4x1_0_node_74 = LOW;
bool aux_level4_ram_4x1_0_node_75 = LOW;
bool aux_level4_ram_4x1_0_node_76 = LOW;
bool aux_level4_ram_4x1_0_node_77 = LOW;
bool aux_level4_ram_4x1_0_node_78 = LOW;
bool aux_level4_ram_4x1_0_node_79 = LOW;
bool aux_level4_ram_4x1_0_node_80 = LOW;
bool aux_level4_ram_4x1_0_node_81 = LOW;
bool aux_level4_ram_4x1_0_node_82 = LOW;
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
    aux_level4_ram_4x1_0_node_5 = aux_ic_input_level4_ram_4x1_0_5;
    aux_level4_ram_4x1_0_node_2 = aux_ic_input_level4_ram_4x1_0_2;
    aux_level4_ram_4x1_0_node_4 = aux_ic_input_level4_ram_4x1_0_4;
    aux_level4_ram_4x1_0_node_7 = aux_level4_ram_4x1_0_node_0;
    aux_level4_ram_4x1_0_node_9 = aux_level4_ram_4x1_0_node_1;
    aux_level4_ram_4x1_0_node_11 = aux_level4_ram_4x1_0_node_3;
    aux_level4_ram_4x1_0_not_68 = !aux_level4_ram_4x1_0_node_5;
    aux_level4_ram_4x1_0_node_8 = aux_level4_ram_4x1_0_node_7;
    aux_level4_ram_4x1_0_node_10 = aux_level4_ram_4x1_0_node_9;
    aux_level4_ram_4x1_0_node_12 = aux_level4_ram_4x1_0_node_11;
    aux_level4_ram_4x1_0_node_58 = aux_level4_ram_4x1_0_node_2;
    aux_level4_ram_4x1_0_node_69 = aux_level4_ram_4x1_0_not_68;
    // IC: WHICH WORD
    aux_ic_input_level4_ram_4x1_0_which_word_6_0 = aux_level4_ram_4x1_0_node_8;
    aux_ic_input_level4_ram_4x1_0_which_word_6_1 = aux_level4_ram_4x1_0_node_10;
    aux_ic_input_level4_ram_4x1_0_which_word_6_2 = aux_level4_ram_4x1_0_node_12;
    aux_level4_ram_4x1_0_which_word_6_node_2 = aux_ic_input_level4_ram_4x1_0_which_word_6_2;
    aux_level4_ram_4x1_0_which_word_6_node_0 = aux_ic_input_level4_ram_4x1_0_which_word_6_0;
    aux_level4_ram_4x1_0_which_word_6_node_1 = aux_ic_input_level4_ram_4x1_0_which_word_6_1;
    aux_level4_ram_4x1_0_which_word_6_node_19 = aux_level4_ram_4x1_0_which_word_6_node_2;
    aux_level4_ram_4x1_0_which_word_6_node_7 = aux_level4_ram_4x1_0_which_word_6_node_0;
    aux_level4_ram_4x1_0_which_word_6_node_13 = aux_level4_ram_4x1_0_which_word_6_node_1;
    aux_level4_ram_4x1_0_which_word_6_node_20 = aux_level4_ram_4x1_0_which_word_6_node_19;
    aux_level4_ram_4x1_0_which_word_6_not_8 = !aux_level4_ram_4x1_0_which_word_6_node_7;
    aux_level4_ram_4x1_0_which_word_6_not_14 = !aux_level4_ram_4x1_0_which_word_6_node_13;
    aux_level4_ram_4x1_0_which_word_6_node_21 = aux_level4_ram_4x1_0_which_word_6_node_20;
    aux_level4_ram_4x1_0_which_word_6_node_9 = aux_level4_ram_4x1_0_which_word_6_not_8;
    aux_level4_ram_4x1_0_which_word_6_node_11 = aux_level4_ram_4x1_0_which_word_6_node_7;
    aux_level4_ram_4x1_0_which_word_6_node_15 = aux_level4_ram_4x1_0_which_word_6_not_14;
    aux_level4_ram_4x1_0_which_word_6_node_17 = aux_level4_ram_4x1_0_which_word_6_node_13;
    aux_level4_ram_4x1_0_which_word_6_node_22 = aux_level4_ram_4x1_0_which_word_6_node_21;
    aux_level4_ram_4x1_0_which_word_6_node_10 = aux_level4_ram_4x1_0_which_word_6_node_9;
    aux_level4_ram_4x1_0_which_word_6_node_12 = aux_level4_ram_4x1_0_which_word_6_node_11;
    aux_level4_ram_4x1_0_which_word_6_node_16 = aux_level4_ram_4x1_0_which_word_6_node_15;
    aux_level4_ram_4x1_0_which_word_6_node_18 = aux_level4_ram_4x1_0_which_word_6_node_17;
    aux_level4_ram_4x1_0_which_word_6_node_23 = aux_level4_ram_4x1_0_which_word_6_node_22;
    aux_level4_ram_4x1_0_which_word_6_and_3 = aux_level4_ram_4x1_0_which_word_6_node_9 && aux_level4_ram_4x1_0_which_word_6_node_15 && aux_level4_ram_4x1_0_which_word_6_node_20;
    aux_level4_ram_4x1_0_which_word_6_and_4 = aux_level4_ram_4x1_0_which_word_6_node_11 && aux_level4_ram_4x1_0_which_word_6_node_16 && aux_level4_ram_4x1_0_which_word_6_node_21;
    aux_level4_ram_4x1_0_which_word_6_and_5 = aux_level4_ram_4x1_0_which_word_6_node_10 && aux_level4_ram_4x1_0_which_word_6_node_17 && aux_level4_ram_4x1_0_which_word_6_node_22;
    aux_level4_ram_4x1_0_which_word_6_and_6 = aux_level4_ram_4x1_0_which_word_6_node_12 && aux_level4_ram_4x1_0_which_word_6_node_18 && aux_level4_ram_4x1_0_which_word_6_node_23;
    aux_level4_ram_4x1_0_which_word_6_node_24 = aux_level4_ram_4x1_0_which_word_6_and_3;
    aux_level4_ram_4x1_0_which_word_6_node_25 = aux_level4_ram_4x1_0_which_word_6_and_4;
    aux_level4_ram_4x1_0_which_word_6_node_26 = aux_level4_ram_4x1_0_which_word_6_and_5;
    aux_level4_ram_4x1_0_which_word_6_node_27 = aux_level4_ram_4x1_0_which_word_6_and_6;
    aux_level4_ram_4x1_0_which_word_6_out0 = aux_level4_ram_4x1_0_which_word_6_node_24;
    aux_level4_ram_4x1_0_which_word_6_out1_1 = aux_level4_ram_4x1_0_which_word_6_node_25;
    aux_level4_ram_4x1_0_which_word_6_out2_2 = aux_level4_ram_4x1_0_which_word_6_node_26;
    aux_level4_ram_4x1_0_which_word_6_out3_3 = aux_level4_ram_4x1_0_which_word_6_node_27;
    // End IC: WHICH WORD
    aux_level4_ram_4x1_0_node_59 = aux_level4_ram_4x1_0_node_58;
    aux_level4_ram_4x1_0_node_63 = aux_level4_ram_4x1_0_node_4;
    aux_level4_ram_4x1_0_node_70 = aux_level4_ram_4x1_0_node_69;
    aux_level4_ram_4x1_0_node_16 = aux_level4_ram_4x1_0_which_word_6_out0;
    aux_level4_ram_4x1_0_node_27 = aux_level4_ram_4x1_0_which_word_6_out1_1;
    aux_level4_ram_4x1_0_node_38 = aux_level4_ram_4x1_0_which_word_6_out2_2;
    aux_level4_ram_4x1_0_node_49 = aux_level4_ram_4x1_0_which_word_6_out3_3;
    aux_level4_ram_4x1_0_node_60 = aux_level4_ram_4x1_0_node_59;
    aux_level4_ram_4x1_0_node_64 = aux_level4_ram_4x1_0_node_63;
    aux_level4_ram_4x1_0_node_72 = aux_level4_ram_4x1_0_node_70;
    aux_level4_ram_4x1_0_node_17 = aux_level4_ram_4x1_0_node_16;
    aux_level4_ram_4x1_0_node_28 = aux_level4_ram_4x1_0_node_27;
    aux_level4_ram_4x1_0_node_39 = aux_level4_ram_4x1_0_node_38;
    aux_level4_ram_4x1_0_node_50 = aux_level4_ram_4x1_0_node_49;
    aux_level4_ram_4x1_0_node_61 = aux_level4_ram_4x1_0_node_60;
    aux_level4_ram_4x1_0_node_65 = aux_level4_ram_4x1_0_node_64;
    aux_level4_ram_4x1_0_node_74 = aux_level4_ram_4x1_0_node_72;
    aux_level4_ram_4x1_0_node_18 = aux_level4_ram_4x1_0_node_17;
    aux_level4_ram_4x1_0_node_29 = aux_level4_ram_4x1_0_node_28;
    aux_level4_ram_4x1_0_node_40 = aux_level4_ram_4x1_0_node_39;
    aux_level4_ram_4x1_0_node_51 = aux_level4_ram_4x1_0_node_50;
    aux_level4_ram_4x1_0_node_62 = aux_level4_ram_4x1_0_node_61;
    aux_level4_ram_4x1_0_node_66 = aux_level4_ram_4x1_0_node_65;
    aux_level4_ram_4x1_0_node_76 = aux_level4_ram_4x1_0_node_74;
    //Multiplexer
    if ((aux_level4_ram_4x1_0_node_18) == 0) {
        aux_level4_ram_4x1_0_mux_14 = aux_level4_ram_4x1_0_node_22;
    } else if ((aux_level4_ram_4x1_0_node_18) == 1) {
        aux_level4_ram_4x1_0_mux_14 = aux_level4_ram_4x1_0_node_62;
    } else {
        aux_level4_ram_4x1_0_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_4x1_0_node_29) == 0) {
        aux_level4_ram_4x1_0_mux_25 = aux_level4_ram_4x1_0_node_33;
    } else if ((aux_level4_ram_4x1_0_node_29) == 1) {
        aux_level4_ram_4x1_0_mux_25 = aux_level4_ram_4x1_0_node_61;
    } else {
        aux_level4_ram_4x1_0_mux_25 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_4x1_0_node_40) == 0) {
        aux_level4_ram_4x1_0_mux_36 = aux_level4_ram_4x1_0_node_44;
    } else if ((aux_level4_ram_4x1_0_node_40) == 1) {
        aux_level4_ram_4x1_0_mux_36 = aux_level4_ram_4x1_0_node_60;
    } else {
        aux_level4_ram_4x1_0_mux_36 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_4x1_0_node_51) == 0) {
        aux_level4_ram_4x1_0_mux_47 = aux_level4_ram_4x1_0_node_55;
    } else if ((aux_level4_ram_4x1_0_node_51) == 1) {
        aux_level4_ram_4x1_0_mux_47 = aux_level4_ram_4x1_0_node_59;
    } else {
        aux_level4_ram_4x1_0_mux_47 = LOW;
    }
    //End of Multiplexer
    aux_level4_ram_4x1_0_node_67 = aux_level4_ram_4x1_0_node_66;
    aux_level4_ram_4x1_0_node_71 = aux_level4_ram_4x1_0_node_70;
    aux_level4_ram_4x1_0_node_73 = aux_level4_ram_4x1_0_node_72;
    aux_level4_ram_4x1_0_node_75 = aux_level4_ram_4x1_0_node_74;
    aux_level4_ram_4x1_0_node_77 = aux_level4_ram_4x1_0_node_76;
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_15_0_q;
    aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next = aux_level4_ram_4x1_0_d_flip_flop_15_1_q;
    if (aux_level4_ram_4x1_0_node_67 && !aux_level4_ram_4x1_0_d_flip_flop_15_0_q_inclk) { 
        aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_15_0_q_last;
        aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next = !aux_level4_ram_4x1_0_d_flip_flop_15_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_4x1_0_node_77) { 
        aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next = !HIGH; //Preset
        aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next = !aux_level4_ram_4x1_0_node_77; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_4x1_0_d_flip_flop_26_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_26_0_q;
    aux_level4_ram_4x1_0_d_flip_flop_26_1_q_next = aux_level4_ram_4x1_0_d_flip_flop_26_1_q;
    if (aux_level4_ram_4x1_0_node_66 && !aux_level4_ram_4x1_0_d_flip_flop_26_0_q_inclk) { 
        aux_level4_ram_4x1_0_d_flip_flop_26_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_26_0_q_last;
        aux_level4_ram_4x1_0_d_flip_flop_26_1_q_next = !aux_level4_ram_4x1_0_d_flip_flop_26_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_4x1_0_node_75) { 
        aux_level4_ram_4x1_0_d_flip_flop_26_0_q_next = !HIGH; //Preset
        aux_level4_ram_4x1_0_d_flip_flop_26_1_q_next = !aux_level4_ram_4x1_0_node_75; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_4x1_0_d_flip_flop_37_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_37_0_q;
    aux_level4_ram_4x1_0_d_flip_flop_37_1_q_next = aux_level4_ram_4x1_0_d_flip_flop_37_1_q;
    if (aux_level4_ram_4x1_0_node_65 && !aux_level4_ram_4x1_0_d_flip_flop_37_0_q_inclk) { 
        aux_level4_ram_4x1_0_d_flip_flop_37_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_37_0_q_last;
        aux_level4_ram_4x1_0_d_flip_flop_37_1_q_next = !aux_level4_ram_4x1_0_d_flip_flop_37_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_4x1_0_node_73) { 
        aux_level4_ram_4x1_0_d_flip_flop_37_0_q_next = !HIGH; //Preset
        aux_level4_ram_4x1_0_d_flip_flop_37_1_q_next = !aux_level4_ram_4x1_0_node_73; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_4x1_0_d_flip_flop_48_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_48_0_q;
    aux_level4_ram_4x1_0_d_flip_flop_48_1_q_next = aux_level4_ram_4x1_0_d_flip_flop_48_1_q;
    if (aux_level4_ram_4x1_0_node_64 && !aux_level4_ram_4x1_0_d_flip_flop_48_0_q_inclk) { 
        aux_level4_ram_4x1_0_d_flip_flop_48_0_q_next = aux_level4_ram_4x1_0_d_flip_flop_48_0_q_last;
        aux_level4_ram_4x1_0_d_flip_flop_48_1_q_next = !aux_level4_ram_4x1_0_d_flip_flop_48_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_4x1_0_node_71) { 
        aux_level4_ram_4x1_0_d_flip_flop_48_0_q_next = !HIGH; //Preset
        aux_level4_ram_4x1_0_d_flip_flop_48_1_q_next = !aux_level4_ram_4x1_0_node_71; //Clear
    }
    }
    //End of D FlipFlop
    aux_level4_ram_4x1_0_node_19 = aux_level4_ram_4x1_0_d_flip_flop_15_0_q;
    aux_level4_ram_4x1_0_node_30 = aux_level4_ram_4x1_0_d_flip_flop_26_0_q;
    aux_level4_ram_4x1_0_node_41 = aux_level4_ram_4x1_0_d_flip_flop_37_0_q;
    aux_level4_ram_4x1_0_node_52 = aux_level4_ram_4x1_0_d_flip_flop_48_0_q;
    aux_level4_ram_4x1_0_node_23 = aux_level4_ram_4x1_0_node_19;
    aux_level4_ram_4x1_0_node_34 = aux_level4_ram_4x1_0_node_30;
    aux_level4_ram_4x1_0_node_45 = aux_level4_ram_4x1_0_node_41;
    aux_level4_ram_4x1_0_node_56 = aux_level4_ram_4x1_0_node_52;
    aux_level4_ram_4x1_0_node_78 = aux_level4_ram_4x1_0_node_7;
    aux_level4_ram_4x1_0_node_80 = aux_level4_ram_4x1_0_node_9;
    aux_level4_ram_4x1_0_node_20 = aux_level4_ram_4x1_0_node_19;
    aux_level4_ram_4x1_0_node_24 = aux_level4_ram_4x1_0_node_23;
    aux_level4_ram_4x1_0_node_31 = aux_level4_ram_4x1_0_node_30;
    aux_level4_ram_4x1_0_node_35 = aux_level4_ram_4x1_0_node_34;
    aux_level4_ram_4x1_0_node_42 = aux_level4_ram_4x1_0_node_41;
    aux_level4_ram_4x1_0_node_46 = aux_level4_ram_4x1_0_node_45;
    aux_level4_ram_4x1_0_node_53 = aux_level4_ram_4x1_0_node_52;
    aux_level4_ram_4x1_0_node_57 = aux_level4_ram_4x1_0_node_56;
    aux_level4_ram_4x1_0_node_79 = aux_level4_ram_4x1_0_node_78;
    aux_level4_ram_4x1_0_node_81 = aux_level4_ram_4x1_0_node_80;
    // IC: READ
    aux_ic_input_level4_ram_4x1_0_read_13_0 = aux_level4_ram_4x1_0_node_24;
    aux_ic_input_level4_ram_4x1_0_read_13_1 = aux_level4_ram_4x1_0_node_35;
    aux_ic_input_level4_ram_4x1_0_read_13_2 = aux_level4_ram_4x1_0_node_46;
    aux_ic_input_level4_ram_4x1_0_read_13_3 = aux_level4_ram_4x1_0_node_57;
    aux_ic_input_level4_ram_4x1_0_read_13_4 = aux_level4_ram_4x1_0_node_79;
    aux_ic_input_level4_ram_4x1_0_read_13_5 = aux_level4_ram_4x1_0_node_81;
    aux_ic_input_level4_ram_4x1_0_read_13_6 = HIGH;
    aux_level4_ram_4x1_0_read_13_node_0 = aux_ic_input_level4_ram_4x1_0_read_13_0;
    aux_level4_ram_4x1_0_read_13_node_1 = aux_ic_input_level4_ram_4x1_0_read_13_1;
    aux_level4_ram_4x1_0_read_13_node_2 = aux_ic_input_level4_ram_4x1_0_read_13_2;
    aux_level4_ram_4x1_0_read_13_node_3 = aux_ic_input_level4_ram_4x1_0_read_13_3;
    aux_level4_ram_4x1_0_read_13_node_5 = aux_ic_input_level4_ram_4x1_0_read_13_4;
    aux_level4_ram_4x1_0_read_13_node_6 = aux_ic_input_level4_ram_4x1_0_read_13_5;
    aux_level4_ram_4x1_0_read_13_node_7 = aux_ic_input_level4_ram_4x1_0_read_13_6;
    //Multiplexer
    if ((aux_level4_ram_4x1_0_read_13_node_5 + (aux_level4_ram_4x1_0_read_13_node_6 << 1)) == 0) {
        aux_level4_ram_4x1_0_read_13_mux_4 = aux_level4_ram_4x1_0_read_13_node_0;
    } else if ((aux_level4_ram_4x1_0_read_13_node_5 + (aux_level4_ram_4x1_0_read_13_node_6 << 1)) == 1) {
        aux_level4_ram_4x1_0_read_13_mux_4 = aux_level4_ram_4x1_0_read_13_node_1;
    } else if ((aux_level4_ram_4x1_0_read_13_node_5 + (aux_level4_ram_4x1_0_read_13_node_6 << 1)) == 2) {
        aux_level4_ram_4x1_0_read_13_mux_4 = aux_level4_ram_4x1_0_read_13_node_2;
    } else if ((aux_level4_ram_4x1_0_read_13_node_5 + (aux_level4_ram_4x1_0_read_13_node_6 << 1)) == 3) {
        aux_level4_ram_4x1_0_read_13_mux_4 = aux_level4_ram_4x1_0_read_13_node_3;
    } else {
        aux_level4_ram_4x1_0_read_13_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level4_ram_4x1_0_read_13_node_9 = aux_level4_ram_4x1_0_read_13_node_7;
    aux_level4_ram_4x1_0_read_13_and_8 = aux_level4_ram_4x1_0_read_13_mux_4 && aux_level4_ram_4x1_0_read_13_node_9;
    aux_level4_ram_4x1_0_read_13_node_10 = aux_level4_ram_4x1_0_read_13_and_8;
    aux_level4_ram_4x1_0_read_13_out = aux_level4_ram_4x1_0_read_13_node_10;
    // End IC: READ
    aux_level4_ram_4x1_0_node_21 = aux_level4_ram_4x1_0_node_20;
    aux_level4_ram_4x1_0_node_32 = aux_level4_ram_4x1_0_node_31;
    aux_level4_ram_4x1_0_node_43 = aux_level4_ram_4x1_0_node_42;
    aux_level4_ram_4x1_0_node_54 = aux_level4_ram_4x1_0_node_53;
    aux_level4_ram_4x1_0_node_22 = aux_level4_ram_4x1_0_node_21;
    aux_level4_ram_4x1_0_node_33 = aux_level4_ram_4x1_0_node_32;
    aux_level4_ram_4x1_0_node_44 = aux_level4_ram_4x1_0_node_43;
    aux_level4_ram_4x1_0_node_55 = aux_level4_ram_4x1_0_node_54;
    aux_level4_ram_4x1_0_node_82 = aux_level4_ram_4x1_0_read_13_out;
    aux_level4_ram_4x1_0_dataout = aux_level4_ram_4x1_0_node_82;
    // End IC: LEVEL4_RAM_4X1
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level4_ram_4x1_0_d_flip_flop_15_0_q_inclk = aux_level4_ram_4x1_0_node_67;
    aux_level4_ram_4x1_0_d_flip_flop_15_0_q_last = aux_level4_ram_4x1_0_mux_14;
    aux_level4_ram_4x1_0_d_flip_flop_26_0_q_inclk = aux_level4_ram_4x1_0_node_66;
    aux_level4_ram_4x1_0_d_flip_flop_26_0_q_last = aux_level4_ram_4x1_0_mux_25;
    aux_level4_ram_4x1_0_d_flip_flop_37_0_q_inclk = aux_level4_ram_4x1_0_node_65;
    aux_level4_ram_4x1_0_d_flip_flop_37_0_q_last = aux_level4_ram_4x1_0_mux_36;
    aux_level4_ram_4x1_0_d_flip_flop_48_0_q_inclk = aux_level4_ram_4x1_0_node_64;
    aux_level4_ram_4x1_0_d_flip_flop_48_0_q_last = aux_level4_ram_4x1_0_mux_47;
    // All outputs at once. //
    aux_level4_ram_4x1_0_d_flip_flop_15_0_q = aux_level4_ram_4x1_0_d_flip_flop_15_0_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_15_1_q = aux_level4_ram_4x1_0_d_flip_flop_15_1_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_26_0_q = aux_level4_ram_4x1_0_d_flip_flop_26_0_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_26_1_q = aux_level4_ram_4x1_0_d_flip_flop_26_1_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_37_0_q = aux_level4_ram_4x1_0_d_flip_flop_37_0_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_37_1_q = aux_level4_ram_4x1_0_d_flip_flop_37_1_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_48_0_q = aux_level4_ram_4x1_0_d_flip_flop_48_0_q_next;
    aux_level4_ram_4x1_0_d_flip_flop_48_1_q = aux_level4_ram_4x1_0_d_flip_flop_48_1_q_next;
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
