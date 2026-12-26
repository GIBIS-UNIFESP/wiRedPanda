// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 20/68 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;
const int input_switch5 = A4;
const int input_switch6 = A5;
const int input_switch7 = A6;
const int input_switch8 = A7;
const int input_switch9 = A8;
const int input_switch10 = A9;
const int input_switch11 = A10;
const int input_switch12 = A11;

/* ========= Outputs ========== */
const int led1_1 = A12;
const int led2_1 = A13;
const int led3_1 = A14;
const int led4_1 = A15;
const int led5_1 = 2;
const int led6_1 = 3;
const int led7_1 = 4;
const int led8_1 = 5;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
bool input_switch8_val = LOW;
bool input_switch9_val = LOW;
bool input_switch10_val = LOW;
bool input_switch11_val = LOW;
bool input_switch12_val = LOW;
// IC: LEVEL5_REGISTER_FILE_4X4
bool aux_level5_register_file_4x4_0_readdata10 = LOW;
bool aux_level5_register_file_4x4_0_readdata11_1 = LOW;
bool aux_level5_register_file_4x4_0_readdata12_2 = LOW;
bool aux_level5_register_file_4x4_0_readdata13_3 = LOW;
bool aux_level5_register_file_4x4_0_readdata20_4 = LOW;
bool aux_level5_register_file_4x4_0_readdata21_5 = LOW;
bool aux_level5_register_file_4x4_0_readdata22_6 = LOW;
bool aux_level5_register_file_4x4_0_readdata23_7 = LOW;
bool aux_level5_register_file_4x4_0_node_0 = LOW;
bool aux_level5_register_file_4x4_0_node_1 = LOW;
bool aux_level5_register_file_4x4_0_node_2 = LOW;
bool aux_level5_register_file_4x4_0_node_3 = LOW;
bool aux_level5_register_file_4x4_0_node_4 = LOW;
bool aux_level5_register_file_4x4_0_node_5 = LOW;
bool aux_level5_register_file_4x4_0_node_6 = LOW;
bool aux_level5_register_file_4x4_0_node_7 = LOW;
bool aux_level5_register_file_4x4_0_node_8 = LOW;
bool aux_level5_register_file_4x4_0_node_9 = LOW;
bool aux_level5_register_file_4x4_0_node_10 = LOW;
bool aux_level5_register_file_4x4_0_node_11 = LOW;
bool aux_level5_register_file_4x4_0_node_12 = LOW;
bool aux_level5_register_file_4x4_0_node_13 = LOW;
bool aux_level5_register_file_4x4_0_node_14 = LOW;
bool aux_level5_register_file_4x4_0_node_15 = LOW;
bool aux_level5_register_file_4x4_0_node_16 = LOW;
bool aux_level5_register_file_4x4_0_node_17 = LOW;
bool aux_level5_register_file_4x4_0_node_18 = LOW;
bool aux_level5_register_file_4x4_0_node_19 = LOW;
// IC: Write_Decoder
bool aux_level5_register_file_4x4_0_write_decoder_20_out0 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_out1_1 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_out2_2 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_out3_3 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_node_0 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_node_1 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_not_2 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_not_3 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_node_4 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_and_5 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_node_6 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_and_7 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_node_8 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_and_9 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_node_10 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_and_11 = LOW;
bool aux_level5_register_file_4x4_0_write_decoder_20_node_12 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_write_decoder_20_0 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_write_decoder_20_1 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_write_decoder_20_2 = LOW;
// End IC: Write_Decoder
bool aux_level5_register_file_4x4_0_and_21 = LOW;
bool aux_level5_register_file_4x4_0_and_22 = LOW;
bool aux_level5_register_file_4x4_0_and_23 = LOW;
bool aux_level5_register_file_4x4_0_and_24 = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_25_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_25_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_25_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_26_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_26_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_26_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_27_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_27_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_27_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_28_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_28_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_28_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_mux_29 = LOW;
bool aux_level5_register_file_4x4_0_mux_30 = LOW;
bool aux_level5_register_file_4x4_0_mux_31 = LOW;
bool aux_level5_register_file_4x4_0_mux_32 = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_33_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_33_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_33_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_34_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_34_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_34_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_35_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_35_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_35_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_36_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_36_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_36_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_mux_37 = LOW;
bool aux_level5_register_file_4x4_0_mux_38 = LOW;
bool aux_level5_register_file_4x4_0_mux_39 = LOW;
bool aux_level5_register_file_4x4_0_mux_40 = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_41_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_41_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_41_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_42_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_42_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_42_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_43_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_43_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_43_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_44_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_44_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_44_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_mux_45 = LOW;
bool aux_level5_register_file_4x4_0_mux_46 = LOW;
bool aux_level5_register_file_4x4_0_mux_47 = LOW;
bool aux_level5_register_file_4x4_0_mux_48 = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_49_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_49_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_49_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_50_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_50_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_50_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_51_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_51_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_51_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_52_0_q = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_next = LOW;
bool aux_level5_register_file_4x4_0_d_flip_flop_52_1_q = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_52_1_q_next = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_inclk = HIGH;
bool aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_last = LOW;
bool aux_level5_register_file_4x4_0_mux_53 = LOW;
bool aux_level5_register_file_4x4_0_mux_54 = LOW;
bool aux_level5_register_file_4x4_0_mux_55 = LOW;
bool aux_level5_register_file_4x4_0_mux_56 = LOW;
bool aux_level5_register_file_4x4_0_mux_57 = LOW;
bool aux_level5_register_file_4x4_0_mux_58 = LOW;
bool aux_level5_register_file_4x4_0_mux_59 = LOW;
bool aux_level5_register_file_4x4_0_mux_60 = LOW;
bool aux_level5_register_file_4x4_0_mux_61 = LOW;
bool aux_level5_register_file_4x4_0_mux_62 = LOW;
bool aux_level5_register_file_4x4_0_mux_63 = LOW;
bool aux_level5_register_file_4x4_0_mux_64 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_0 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_1 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_2 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_3 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_4 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_5 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_6 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_7 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_8 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_9 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_10 = LOW;
bool aux_ic_input_level5_register_file_4x4_0_11 = LOW;
// End IC: LEVEL5_REGISTER_FILE_4X4

bool g_sample = true;

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(input_switch7, INPUT);
    pinMode(input_switch8, INPUT);
    pinMode(input_switch9, INPUT);
    pinMode(input_switch10, INPUT);
    pinMode(input_switch11, INPUT);
    pinMode(input_switch12, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
    pinMode(led5_1, OUTPUT);
    pinMode(led6_1, OUTPUT);
    pinMode(led7_1, OUTPUT);
    pinMode(led8_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL5_REGISTER_FILE_4X4
    aux_ic_input_level5_register_file_4x4_0_0 = input_switch1_val;
    aux_ic_input_level5_register_file_4x4_0_1 = input_switch2_val;
    aux_ic_input_level5_register_file_4x4_0_2 = input_switch3_val;
    aux_ic_input_level5_register_file_4x4_0_3 = input_switch4_val;
    aux_ic_input_level5_register_file_4x4_0_4 = input_switch5_val;
    aux_ic_input_level5_register_file_4x4_0_5 = input_switch6_val;
    aux_ic_input_level5_register_file_4x4_0_6 = input_switch7_val;
    aux_ic_input_level5_register_file_4x4_0_7 = input_switch8_val;
    aux_ic_input_level5_register_file_4x4_0_8 = input_switch9_val;
    aux_ic_input_level5_register_file_4x4_0_9 = input_switch10_val;
    aux_ic_input_level5_register_file_4x4_0_10 = input_switch11_val;
    aux_ic_input_level5_register_file_4x4_0_11 = input_switch12_val;
    aux_level5_register_file_4x4_0_node_0 = aux_ic_input_level5_register_file_4x4_0_0;
    aux_level5_register_file_4x4_0_node_1 = aux_ic_input_level5_register_file_4x4_0_1;
    aux_level5_register_file_4x4_0_node_10 = aux_ic_input_level5_register_file_4x4_0_10;
    aux_level5_register_file_4x4_0_node_6 = aux_ic_input_level5_register_file_4x4_0_6;
    aux_level5_register_file_4x4_0_node_7 = aux_ic_input_level5_register_file_4x4_0_7;
    aux_level5_register_file_4x4_0_node_8 = aux_ic_input_level5_register_file_4x4_0_8;
    aux_level5_register_file_4x4_0_node_9 = aux_ic_input_level5_register_file_4x4_0_9;
    aux_level5_register_file_4x4_0_node_11 = aux_ic_input_level5_register_file_4x4_0_11;
    aux_level5_register_file_4x4_0_node_2 = aux_ic_input_level5_register_file_4x4_0_2;
    aux_level5_register_file_4x4_0_node_3 = aux_ic_input_level5_register_file_4x4_0_3;
    aux_level5_register_file_4x4_0_node_4 = aux_ic_input_level5_register_file_4x4_0_4;
    aux_level5_register_file_4x4_0_node_5 = aux_ic_input_level5_register_file_4x4_0_5;
    // IC: Write_Decoder
    aux_ic_input_level5_register_file_4x4_0_write_decoder_20_0 = aux_level5_register_file_4x4_0_node_0;
    aux_ic_input_level5_register_file_4x4_0_write_decoder_20_1 = aux_level5_register_file_4x4_0_node_1;
    aux_ic_input_level5_register_file_4x4_0_write_decoder_20_2 = HIGH;
    aux_level5_register_file_4x4_0_write_decoder_20_node_0 = aux_ic_input_level5_register_file_4x4_0_write_decoder_20_0;
    aux_level5_register_file_4x4_0_write_decoder_20_node_1 = aux_ic_input_level5_register_file_4x4_0_write_decoder_20_1;
    aux_level5_register_file_4x4_0_write_decoder_20_node_4 = aux_ic_input_level5_register_file_4x4_0_write_decoder_20_2;
    aux_level5_register_file_4x4_0_write_decoder_20_not_2 = !aux_level5_register_file_4x4_0_write_decoder_20_node_0;
    aux_level5_register_file_4x4_0_write_decoder_20_not_3 = !aux_level5_register_file_4x4_0_write_decoder_20_node_1;
    aux_level5_register_file_4x4_0_write_decoder_20_and_5 = aux_level5_register_file_4x4_0_write_decoder_20_not_2 && aux_level5_register_file_4x4_0_write_decoder_20_not_3 && aux_level5_register_file_4x4_0_write_decoder_20_node_4;
    aux_level5_register_file_4x4_0_write_decoder_20_and_7 = aux_level5_register_file_4x4_0_write_decoder_20_node_0 && aux_level5_register_file_4x4_0_write_decoder_20_not_3 && aux_level5_register_file_4x4_0_write_decoder_20_node_4;
    aux_level5_register_file_4x4_0_write_decoder_20_and_9 = aux_level5_register_file_4x4_0_write_decoder_20_not_2 && aux_level5_register_file_4x4_0_write_decoder_20_node_1 && aux_level5_register_file_4x4_0_write_decoder_20_node_4;
    aux_level5_register_file_4x4_0_write_decoder_20_and_11 = aux_level5_register_file_4x4_0_write_decoder_20_node_0 && aux_level5_register_file_4x4_0_write_decoder_20_node_1 && aux_level5_register_file_4x4_0_write_decoder_20_node_4;
    aux_level5_register_file_4x4_0_write_decoder_20_node_6 = aux_level5_register_file_4x4_0_write_decoder_20_and_5;
    aux_level5_register_file_4x4_0_write_decoder_20_node_8 = aux_level5_register_file_4x4_0_write_decoder_20_and_7;
    aux_level5_register_file_4x4_0_write_decoder_20_node_10 = aux_level5_register_file_4x4_0_write_decoder_20_and_9;
    aux_level5_register_file_4x4_0_write_decoder_20_node_12 = aux_level5_register_file_4x4_0_write_decoder_20_and_11;
    aux_level5_register_file_4x4_0_write_decoder_20_out0 = aux_level5_register_file_4x4_0_write_decoder_20_node_6;
    aux_level5_register_file_4x4_0_write_decoder_20_out1_1 = aux_level5_register_file_4x4_0_write_decoder_20_node_8;
    aux_level5_register_file_4x4_0_write_decoder_20_out2_2 = aux_level5_register_file_4x4_0_write_decoder_20_node_10;
    aux_level5_register_file_4x4_0_write_decoder_20_out3_3 = aux_level5_register_file_4x4_0_write_decoder_20_node_12;
    // End IC: Write_Decoder
    aux_level5_register_file_4x4_0_and_21 = aux_level5_register_file_4x4_0_write_decoder_20_out0 && aux_level5_register_file_4x4_0_node_10;
    aux_level5_register_file_4x4_0_and_22 = aux_level5_register_file_4x4_0_write_decoder_20_out1_1 && aux_level5_register_file_4x4_0_node_10;
    aux_level5_register_file_4x4_0_and_23 = aux_level5_register_file_4x4_0_write_decoder_20_out2_2 && aux_level5_register_file_4x4_0_node_10;
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_21) == 0) {
        aux_level5_register_file_4x4_0_mux_29 = aux_level5_register_file_4x4_0_d_flip_flop_25_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_21) == 1) {
        aux_level5_register_file_4x4_0_mux_29 = aux_level5_register_file_4x4_0_node_6;
    } else {
        aux_level5_register_file_4x4_0_mux_29 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_21) == 0) {
        aux_level5_register_file_4x4_0_mux_30 = aux_level5_register_file_4x4_0_d_flip_flop_26_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_21) == 1) {
        aux_level5_register_file_4x4_0_mux_30 = aux_level5_register_file_4x4_0_node_7;
    } else {
        aux_level5_register_file_4x4_0_mux_30 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_21) == 0) {
        aux_level5_register_file_4x4_0_mux_31 = aux_level5_register_file_4x4_0_d_flip_flop_27_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_21) == 1) {
        aux_level5_register_file_4x4_0_mux_31 = aux_level5_register_file_4x4_0_node_8;
    } else {
        aux_level5_register_file_4x4_0_mux_31 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_21) == 0) {
        aux_level5_register_file_4x4_0_mux_32 = aux_level5_register_file_4x4_0_d_flip_flop_28_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_21) == 1) {
        aux_level5_register_file_4x4_0_mux_32 = aux_level5_register_file_4x4_0_node_9;
    } else {
        aux_level5_register_file_4x4_0_mux_32 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_22) == 0) {
        aux_level5_register_file_4x4_0_mux_37 = aux_level5_register_file_4x4_0_d_flip_flop_33_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_22) == 1) {
        aux_level5_register_file_4x4_0_mux_37 = aux_level5_register_file_4x4_0_node_6;
    } else {
        aux_level5_register_file_4x4_0_mux_37 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_22) == 0) {
        aux_level5_register_file_4x4_0_mux_38 = aux_level5_register_file_4x4_0_d_flip_flop_34_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_22) == 1) {
        aux_level5_register_file_4x4_0_mux_38 = aux_level5_register_file_4x4_0_node_7;
    } else {
        aux_level5_register_file_4x4_0_mux_38 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_22) == 0) {
        aux_level5_register_file_4x4_0_mux_39 = aux_level5_register_file_4x4_0_d_flip_flop_35_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_22) == 1) {
        aux_level5_register_file_4x4_0_mux_39 = aux_level5_register_file_4x4_0_node_8;
    } else {
        aux_level5_register_file_4x4_0_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_22) == 0) {
        aux_level5_register_file_4x4_0_mux_40 = aux_level5_register_file_4x4_0_d_flip_flop_36_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_22) == 1) {
        aux_level5_register_file_4x4_0_mux_40 = aux_level5_register_file_4x4_0_node_9;
    } else {
        aux_level5_register_file_4x4_0_mux_40 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_23) == 0) {
        aux_level5_register_file_4x4_0_mux_45 = aux_level5_register_file_4x4_0_d_flip_flop_41_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_23) == 1) {
        aux_level5_register_file_4x4_0_mux_45 = aux_level5_register_file_4x4_0_node_6;
    } else {
        aux_level5_register_file_4x4_0_mux_45 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_23) == 0) {
        aux_level5_register_file_4x4_0_mux_46 = aux_level5_register_file_4x4_0_d_flip_flop_42_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_23) == 1) {
        aux_level5_register_file_4x4_0_mux_46 = aux_level5_register_file_4x4_0_node_7;
    } else {
        aux_level5_register_file_4x4_0_mux_46 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_23) == 0) {
        aux_level5_register_file_4x4_0_mux_47 = aux_level5_register_file_4x4_0_d_flip_flop_43_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_23) == 1) {
        aux_level5_register_file_4x4_0_mux_47 = aux_level5_register_file_4x4_0_node_8;
    } else {
        aux_level5_register_file_4x4_0_mux_47 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_23) == 0) {
        aux_level5_register_file_4x4_0_mux_48 = aux_level5_register_file_4x4_0_d_flip_flop_44_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_23) == 1) {
        aux_level5_register_file_4x4_0_mux_48 = aux_level5_register_file_4x4_0_node_9;
    } else {
        aux_level5_register_file_4x4_0_mux_48 = LOW;
    }
    //End of Multiplexer
    aux_level5_register_file_4x4_0_and_24 = aux_level5_register_file_4x4_0_write_decoder_20_out3_3 && aux_level5_register_file_4x4_0_node_10;
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_25_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_25_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_25_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_25_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_25_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_26_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_26_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_26_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_26_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_26_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_27_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_27_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_27_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_27_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_27_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_28_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_28_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_28_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_28_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_28_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_33_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_33_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_33_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_33_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_33_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_34_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_34_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_34_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_34_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_34_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_35_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_35_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_35_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_35_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_35_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_36_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_36_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_36_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_36_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_36_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_41_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_41_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_41_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_41_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_41_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_42_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_42_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_42_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_42_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_42_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_43_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_43_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_43_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_43_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_43_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_44_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_44_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_44_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_44_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_44_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_24) == 0) {
        aux_level5_register_file_4x4_0_mux_53 = aux_level5_register_file_4x4_0_d_flip_flop_49_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_24) == 1) {
        aux_level5_register_file_4x4_0_mux_53 = aux_level5_register_file_4x4_0_node_6;
    } else {
        aux_level5_register_file_4x4_0_mux_53 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_24) == 0) {
        aux_level5_register_file_4x4_0_mux_54 = aux_level5_register_file_4x4_0_d_flip_flop_50_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_24) == 1) {
        aux_level5_register_file_4x4_0_mux_54 = aux_level5_register_file_4x4_0_node_7;
    } else {
        aux_level5_register_file_4x4_0_mux_54 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_24) == 0) {
        aux_level5_register_file_4x4_0_mux_55 = aux_level5_register_file_4x4_0_d_flip_flop_51_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_24) == 1) {
        aux_level5_register_file_4x4_0_mux_55 = aux_level5_register_file_4x4_0_node_8;
    } else {
        aux_level5_register_file_4x4_0_mux_55 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_and_24) == 0) {
        aux_level5_register_file_4x4_0_mux_56 = aux_level5_register_file_4x4_0_d_flip_flop_52_0_q;
    } else if ((aux_level5_register_file_4x4_0_and_24) == 1) {
        aux_level5_register_file_4x4_0_mux_56 = aux_level5_register_file_4x4_0_node_9;
    } else {
        aux_level5_register_file_4x4_0_mux_56 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 0) {
        aux_level5_register_file_4x4_0_mux_57 = aux_level5_register_file_4x4_0_d_flip_flop_25_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 1) {
        aux_level5_register_file_4x4_0_mux_57 = aux_level5_register_file_4x4_0_d_flip_flop_33_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 2) {
        aux_level5_register_file_4x4_0_mux_57 = aux_level5_register_file_4x4_0_d_flip_flop_41_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 3) {
        aux_level5_register_file_4x4_0_mux_57 = aux_level5_register_file_4x4_0_d_flip_flop_49_0_q;
    } else {
        aux_level5_register_file_4x4_0_mux_57 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 0) {
        aux_level5_register_file_4x4_0_mux_58 = aux_level5_register_file_4x4_0_d_flip_flop_25_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 1) {
        aux_level5_register_file_4x4_0_mux_58 = aux_level5_register_file_4x4_0_d_flip_flop_33_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 2) {
        aux_level5_register_file_4x4_0_mux_58 = aux_level5_register_file_4x4_0_d_flip_flop_41_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 3) {
        aux_level5_register_file_4x4_0_mux_58 = aux_level5_register_file_4x4_0_d_flip_flop_49_0_q;
    } else {
        aux_level5_register_file_4x4_0_mux_58 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 0) {
        aux_level5_register_file_4x4_0_mux_59 = aux_level5_register_file_4x4_0_d_flip_flop_26_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 1) {
        aux_level5_register_file_4x4_0_mux_59 = aux_level5_register_file_4x4_0_d_flip_flop_34_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 2) {
        aux_level5_register_file_4x4_0_mux_59 = aux_level5_register_file_4x4_0_d_flip_flop_42_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 3) {
        aux_level5_register_file_4x4_0_mux_59 = aux_level5_register_file_4x4_0_d_flip_flop_50_0_q;
    } else {
        aux_level5_register_file_4x4_0_mux_59 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 0) {
        aux_level5_register_file_4x4_0_mux_60 = aux_level5_register_file_4x4_0_d_flip_flop_26_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 1) {
        aux_level5_register_file_4x4_0_mux_60 = aux_level5_register_file_4x4_0_d_flip_flop_34_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 2) {
        aux_level5_register_file_4x4_0_mux_60 = aux_level5_register_file_4x4_0_d_flip_flop_42_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 3) {
        aux_level5_register_file_4x4_0_mux_60 = aux_level5_register_file_4x4_0_d_flip_flop_50_0_q;
    } else {
        aux_level5_register_file_4x4_0_mux_60 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 0) {
        aux_level5_register_file_4x4_0_mux_61 = aux_level5_register_file_4x4_0_d_flip_flop_27_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 1) {
        aux_level5_register_file_4x4_0_mux_61 = aux_level5_register_file_4x4_0_d_flip_flop_35_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 2) {
        aux_level5_register_file_4x4_0_mux_61 = aux_level5_register_file_4x4_0_d_flip_flop_43_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 3) {
        aux_level5_register_file_4x4_0_mux_61 = aux_level5_register_file_4x4_0_d_flip_flop_51_0_q;
    } else {
        aux_level5_register_file_4x4_0_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 0) {
        aux_level5_register_file_4x4_0_mux_62 = aux_level5_register_file_4x4_0_d_flip_flop_27_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 1) {
        aux_level5_register_file_4x4_0_mux_62 = aux_level5_register_file_4x4_0_d_flip_flop_35_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 2) {
        aux_level5_register_file_4x4_0_mux_62 = aux_level5_register_file_4x4_0_d_flip_flop_43_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 3) {
        aux_level5_register_file_4x4_0_mux_62 = aux_level5_register_file_4x4_0_d_flip_flop_51_0_q;
    } else {
        aux_level5_register_file_4x4_0_mux_62 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 0) {
        aux_level5_register_file_4x4_0_mux_63 = aux_level5_register_file_4x4_0_d_flip_flop_28_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 1) {
        aux_level5_register_file_4x4_0_mux_63 = aux_level5_register_file_4x4_0_d_flip_flop_36_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 2) {
        aux_level5_register_file_4x4_0_mux_63 = aux_level5_register_file_4x4_0_d_flip_flop_44_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_2 + (aux_level5_register_file_4x4_0_node_3 << 1)) == 3) {
        aux_level5_register_file_4x4_0_mux_63 = aux_level5_register_file_4x4_0_d_flip_flop_52_0_q;
    } else {
        aux_level5_register_file_4x4_0_mux_63 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 0) {
        aux_level5_register_file_4x4_0_mux_64 = aux_level5_register_file_4x4_0_d_flip_flop_28_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 1) {
        aux_level5_register_file_4x4_0_mux_64 = aux_level5_register_file_4x4_0_d_flip_flop_36_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 2) {
        aux_level5_register_file_4x4_0_mux_64 = aux_level5_register_file_4x4_0_d_flip_flop_44_0_q;
    } else if ((aux_level5_register_file_4x4_0_node_4 + (aux_level5_register_file_4x4_0_node_5 << 1)) == 3) {
        aux_level5_register_file_4x4_0_mux_64 = aux_level5_register_file_4x4_0_d_flip_flop_52_0_q;
    } else {
        aux_level5_register_file_4x4_0_mux_64 = LOW;
    }
    //End of Multiplexer
    aux_level5_register_file_4x4_0_node_12 = aux_level5_register_file_4x4_0_mux_57;
    aux_level5_register_file_4x4_0_node_13 = aux_level5_register_file_4x4_0_mux_59;
    aux_level5_register_file_4x4_0_node_14 = aux_level5_register_file_4x4_0_mux_61;
    aux_level5_register_file_4x4_0_node_15 = aux_level5_register_file_4x4_0_mux_63;
    aux_level5_register_file_4x4_0_node_16 = aux_level5_register_file_4x4_0_mux_58;
    aux_level5_register_file_4x4_0_node_17 = aux_level5_register_file_4x4_0_mux_60;
    aux_level5_register_file_4x4_0_node_18 = aux_level5_register_file_4x4_0_mux_62;
    aux_level5_register_file_4x4_0_node_19 = aux_level5_register_file_4x4_0_mux_64;
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_49_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_49_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_49_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_49_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_49_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_50_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_50_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_50_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_50_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_50_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_51_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_51_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_51_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_51_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_51_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_52_0_q;
    aux_level5_register_file_4x4_0_d_flip_flop_52_1_q_next = aux_level5_register_file_4x4_0_d_flip_flop_52_1_q;
    if (aux_level5_register_file_4x4_0_node_11 && !aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_inclk) { 
        aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_next = aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_last;
        aux_level5_register_file_4x4_0_d_flip_flop_52_1_q_next = !aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_last;
    }
    if (!HIGH || !HIGH) { 
        aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_next = !HIGH; //Preset
        aux_level5_register_file_4x4_0_d_flip_flop_52_1_q_next = !HIGH; //Clear
    }
    }
    //End of D FlipFlop
    aux_level5_register_file_4x4_0_readdata10 = aux_level5_register_file_4x4_0_node_12;
    aux_level5_register_file_4x4_0_readdata11_1 = aux_level5_register_file_4x4_0_node_13;
    aux_level5_register_file_4x4_0_readdata12_2 = aux_level5_register_file_4x4_0_node_14;
    aux_level5_register_file_4x4_0_readdata13_3 = aux_level5_register_file_4x4_0_node_15;
    aux_level5_register_file_4x4_0_readdata20_4 = aux_level5_register_file_4x4_0_node_16;
    aux_level5_register_file_4x4_0_readdata21_5 = aux_level5_register_file_4x4_0_node_17;
    aux_level5_register_file_4x4_0_readdata22_6 = aux_level5_register_file_4x4_0_node_18;
    aux_level5_register_file_4x4_0_readdata23_7 = aux_level5_register_file_4x4_0_node_19;
    // End IC: LEVEL5_REGISTER_FILE_4X4
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_last = aux_level5_register_file_4x4_0_mux_29;
    aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_last = aux_level5_register_file_4x4_0_mux_30;
    aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_last = aux_level5_register_file_4x4_0_mux_31;
    aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_last = aux_level5_register_file_4x4_0_mux_32;
    aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_last = aux_level5_register_file_4x4_0_mux_37;
    aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_last = aux_level5_register_file_4x4_0_mux_38;
    aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_last = aux_level5_register_file_4x4_0_mux_39;
    aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_last = aux_level5_register_file_4x4_0_mux_40;
    aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_last = aux_level5_register_file_4x4_0_mux_45;
    aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_last = aux_level5_register_file_4x4_0_mux_46;
    aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_last = aux_level5_register_file_4x4_0_mux_47;
    aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_last = aux_level5_register_file_4x4_0_mux_48;
    aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_last = aux_level5_register_file_4x4_0_mux_53;
    aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_last = aux_level5_register_file_4x4_0_mux_54;
    aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_last = aux_level5_register_file_4x4_0_mux_55;
    aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_inclk = aux_level5_register_file_4x4_0_node_11;
    aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_last = aux_level5_register_file_4x4_0_mux_56;
    // All outputs at once. //
    aux_level5_register_file_4x4_0_d_flip_flop_25_0_q = aux_level5_register_file_4x4_0_d_flip_flop_25_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_25_1_q = aux_level5_register_file_4x4_0_d_flip_flop_25_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_26_0_q = aux_level5_register_file_4x4_0_d_flip_flop_26_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_26_1_q = aux_level5_register_file_4x4_0_d_flip_flop_26_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_27_0_q = aux_level5_register_file_4x4_0_d_flip_flop_27_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_27_1_q = aux_level5_register_file_4x4_0_d_flip_flop_27_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_28_0_q = aux_level5_register_file_4x4_0_d_flip_flop_28_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_28_1_q = aux_level5_register_file_4x4_0_d_flip_flop_28_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_33_0_q = aux_level5_register_file_4x4_0_d_flip_flop_33_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_33_1_q = aux_level5_register_file_4x4_0_d_flip_flop_33_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_34_0_q = aux_level5_register_file_4x4_0_d_flip_flop_34_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_34_1_q = aux_level5_register_file_4x4_0_d_flip_flop_34_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_35_0_q = aux_level5_register_file_4x4_0_d_flip_flop_35_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_35_1_q = aux_level5_register_file_4x4_0_d_flip_flop_35_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_36_0_q = aux_level5_register_file_4x4_0_d_flip_flop_36_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_36_1_q = aux_level5_register_file_4x4_0_d_flip_flop_36_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_41_0_q = aux_level5_register_file_4x4_0_d_flip_flop_41_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_41_1_q = aux_level5_register_file_4x4_0_d_flip_flop_41_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_42_0_q = aux_level5_register_file_4x4_0_d_flip_flop_42_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_42_1_q = aux_level5_register_file_4x4_0_d_flip_flop_42_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_43_0_q = aux_level5_register_file_4x4_0_d_flip_flop_43_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_43_1_q = aux_level5_register_file_4x4_0_d_flip_flop_43_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_44_0_q = aux_level5_register_file_4x4_0_d_flip_flop_44_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_44_1_q = aux_level5_register_file_4x4_0_d_flip_flop_44_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_49_0_q = aux_level5_register_file_4x4_0_d_flip_flop_49_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_49_1_q = aux_level5_register_file_4x4_0_d_flip_flop_49_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_50_0_q = aux_level5_register_file_4x4_0_d_flip_flop_50_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_50_1_q = aux_level5_register_file_4x4_0_d_flip_flop_50_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_51_0_q = aux_level5_register_file_4x4_0_d_flip_flop_51_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_51_1_q = aux_level5_register_file_4x4_0_d_flip_flop_51_1_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_52_0_q = aux_level5_register_file_4x4_0_d_flip_flop_52_0_q_next;
    aux_level5_register_file_4x4_0_d_flip_flop_52_1_q = aux_level5_register_file_4x4_0_d_flip_flop_52_1_q_next;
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
    input_switch9_val = digitalRead(input_switch9);
    input_switch10_val = digitalRead(input_switch10);
    input_switch11_val = digitalRead(input_switch11);
    input_switch12_val = digitalRead(input_switch12);

    // Updating clocks. //

    g_sample = true;
    for (int s = 0; s < 10; s++) { computeLogic(); }
    commitFlipFlops();
    g_sample = false;
    for (int s = 0; s < 10; s++) { computeLogic(); }

    // Writing output data. //
    digitalWrite(led1_1, aux_level5_register_file_4x4_0_readdata10);
    digitalWrite(led2_1, aux_level5_register_file_4x4_0_readdata11_1);
    digitalWrite(led3_1, aux_level5_register_file_4x4_0_readdata12_2);
    digitalWrite(led4_1, aux_level5_register_file_4x4_0_readdata13_3);
    digitalWrite(led5_1, aux_level5_register_file_4x4_0_readdata20_4);
    digitalWrite(led6_1, aux_level5_register_file_4x4_0_readdata21_5);
    digitalWrite(led7_1, aux_level5_register_file_4x4_0_readdata22_6);
    digitalWrite(led8_1, aux_level5_register_file_4x4_0_readdata23_7);
}
