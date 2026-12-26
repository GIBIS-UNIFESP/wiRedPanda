// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 13/18 pins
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
const int led3_1 = 3;
const int led4_1 = 4;
const int led5_1 = 5;
const int led6_1 = 6;
const int led7_1 = 7;
const int led8_1 = 8;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
// IC: LEVEL5_CLOCK_GATED_DECODER
bool aux_level5_clock_gated_decoder_0_out0 = LOW;
bool aux_level5_clock_gated_decoder_0_out1_1 = LOW;
bool aux_level5_clock_gated_decoder_0_out2_2 = LOW;
bool aux_level5_clock_gated_decoder_0_out3_3 = LOW;
bool aux_level5_clock_gated_decoder_0_out4_4 = LOW;
bool aux_level5_clock_gated_decoder_0_out5_5 = LOW;
bool aux_level5_clock_gated_decoder_0_out6_6 = LOW;
bool aux_level5_clock_gated_decoder_0_out7_7 = LOW;
// IC: WHICH ONE
bool aux_level5_clock_gated_decoder_0_which_one_0_out0 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_out1_1 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_out2_2 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_out3_3 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_out4_4 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_out5_5 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_out6_6 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_out7_7 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_0 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_1 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_2 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_3 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_and_4 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_and_5 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_and_6 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_and_7 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_and_8 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_and_9 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_and_10 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_and_11 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_12 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_not_13 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_14 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_15 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_16 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_17 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_18 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_19 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_20 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_21 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_22 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_not_23 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_24 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_25 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_26 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_27 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_28 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_29 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_30 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_31 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_32 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_not_33 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_34 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_35 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_36 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_37 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_38 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_39 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_40 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_41 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_42 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_43 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_44 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_45 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_46 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_47 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_48 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_49 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_50 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_51 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_52 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_53 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_54 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_55 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_56 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_57 = LOW;
bool aux_level5_clock_gated_decoder_0_which_one_0_node_58 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_which_one_0_0 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_which_one_0_1 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_which_one_0_2 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_which_one_0_3 = LOW;
// End IC: WHICH ONE
bool aux_level5_clock_gated_decoder_0_node_1 = LOW;
bool aux_level5_clock_gated_decoder_0_node_2 = LOW;
bool aux_level5_clock_gated_decoder_0_node_3 = LOW;
bool aux_level5_clock_gated_decoder_0_node_4 = LOW;
bool aux_level5_clock_gated_decoder_0_node_5 = LOW;
bool aux_level5_clock_gated_decoder_0_node_6 = LOW;
bool aux_level5_clock_gated_decoder_0_node_7 = LOW;
bool aux_level5_clock_gated_decoder_0_node_8 = LOW;
bool aux_level5_clock_gated_decoder_0_node_9 = LOW;
bool aux_level5_clock_gated_decoder_0_node_10 = LOW;
bool aux_level5_clock_gated_decoder_0_node_11 = LOW;
bool aux_level5_clock_gated_decoder_0_and_12 = LOW;
bool aux_level5_clock_gated_decoder_0_and_13 = LOW;
bool aux_level5_clock_gated_decoder_0_and_14 = LOW;
bool aux_level5_clock_gated_decoder_0_and_15 = LOW;
bool aux_level5_clock_gated_decoder_0_and_16 = LOW;
bool aux_level5_clock_gated_decoder_0_and_17 = LOW;
bool aux_level5_clock_gated_decoder_0_and_18 = LOW;
bool aux_level5_clock_gated_decoder_0_and_19 = LOW;
bool aux_level5_clock_gated_decoder_0_node_20 = LOW;
bool aux_level5_clock_gated_decoder_0_node_21 = LOW;
bool aux_level5_clock_gated_decoder_0_node_22 = LOW;
bool aux_level5_clock_gated_decoder_0_node_23 = LOW;
bool aux_level5_clock_gated_decoder_0_node_24 = LOW;
bool aux_level5_clock_gated_decoder_0_node_25 = LOW;
bool aux_level5_clock_gated_decoder_0_node_26 = LOW;
bool aux_level5_clock_gated_decoder_0_node_27 = LOW;
bool aux_level5_clock_gated_decoder_0_node_28 = LOW;
bool aux_level5_clock_gated_decoder_0_node_29 = LOW;
bool aux_level5_clock_gated_decoder_0_node_30 = LOW;
bool aux_level5_clock_gated_decoder_0_node_31 = LOW;
bool aux_level5_clock_gated_decoder_0_node_32 = LOW;
bool aux_level5_clock_gated_decoder_0_node_33 = LOW;
bool aux_level5_clock_gated_decoder_0_node_34 = LOW;
bool aux_level5_clock_gated_decoder_0_node_35 = LOW;
bool aux_level5_clock_gated_decoder_0_node_36 = LOW;
bool aux_level5_clock_gated_decoder_0_node_37 = LOW;
bool aux_level5_clock_gated_decoder_0_node_38 = LOW;
bool aux_level5_clock_gated_decoder_0_node_39 = LOW;
bool aux_level5_clock_gated_decoder_0_node_40 = LOW;
bool aux_level5_clock_gated_decoder_0_node_41 = LOW;
bool aux_level5_clock_gated_decoder_0_node_42 = LOW;
bool aux_level5_clock_gated_decoder_0_node_43 = LOW;
bool aux_level5_clock_gated_decoder_0_node_44 = LOW;
bool aux_level5_clock_gated_decoder_0_node_45 = LOW;
bool aux_level5_clock_gated_decoder_0_node_46 = LOW;
bool aux_level5_clock_gated_decoder_0_node_47 = LOW;
bool aux_level5_clock_gated_decoder_0_node_48 = LOW;
bool aux_level5_clock_gated_decoder_0_node_49 = LOW;
bool aux_level5_clock_gated_decoder_0_node_50 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_0 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_1 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_2 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_3 = LOW;
bool aux_ic_input_level5_clock_gated_decoder_0_4 = LOW;
// End IC: LEVEL5_CLOCK_GATED_DECODER

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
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
    // IC: LEVEL5_CLOCK_GATED_DECODER
    aux_ic_input_level5_clock_gated_decoder_0_0 = input_switch1_val;
    aux_ic_input_level5_clock_gated_decoder_0_1 = input_switch2_val;
    aux_ic_input_level5_clock_gated_decoder_0_2 = input_switch3_val;
    aux_ic_input_level5_clock_gated_decoder_0_3 = input_switch4_val;
    aux_ic_input_level5_clock_gated_decoder_0_4 = input_switch5_val;
    aux_level5_clock_gated_decoder_0_node_5 = aux_ic_input_level5_clock_gated_decoder_0_4;
    aux_level5_clock_gated_decoder_0_node_2 = aux_ic_input_level5_clock_gated_decoder_0_1;
    aux_level5_clock_gated_decoder_0_node_3 = aux_ic_input_level5_clock_gated_decoder_0_2;
    aux_level5_clock_gated_decoder_0_node_4 = aux_ic_input_level5_clock_gated_decoder_0_3;
    aux_level5_clock_gated_decoder_0_node_1 = aux_ic_input_level5_clock_gated_decoder_0_0;
    aux_level5_clock_gated_decoder_0_node_34 = aux_level5_clock_gated_decoder_0_node_5;
    aux_level5_clock_gated_decoder_0_node_35 = aux_level5_clock_gated_decoder_0_node_34;
    aux_level5_clock_gated_decoder_0_node_36 = aux_level5_clock_gated_decoder_0_node_35;
    aux_level5_clock_gated_decoder_0_node_37 = aux_level5_clock_gated_decoder_0_node_36;
    aux_level5_clock_gated_decoder_0_node_6 = aux_level5_clock_gated_decoder_0_node_2;
    aux_level5_clock_gated_decoder_0_node_8 = aux_level5_clock_gated_decoder_0_node_3;
    aux_level5_clock_gated_decoder_0_node_10 = aux_level5_clock_gated_decoder_0_node_4;
    aux_level5_clock_gated_decoder_0_node_38 = aux_level5_clock_gated_decoder_0_node_37;
    aux_level5_clock_gated_decoder_0_node_7 = aux_level5_clock_gated_decoder_0_node_6;
    aux_level5_clock_gated_decoder_0_node_9 = aux_level5_clock_gated_decoder_0_node_8;
    aux_level5_clock_gated_decoder_0_node_11 = aux_level5_clock_gated_decoder_0_node_10;
    aux_level5_clock_gated_decoder_0_node_39 = aux_level5_clock_gated_decoder_0_node_38;
    // IC: WHICH ONE
    aux_ic_input_level5_clock_gated_decoder_0_which_one_0_0 = aux_level5_clock_gated_decoder_0_node_1;
    aux_ic_input_level5_clock_gated_decoder_0_which_one_0_1 = aux_level5_clock_gated_decoder_0_node_7;
    aux_ic_input_level5_clock_gated_decoder_0_which_one_0_2 = aux_level5_clock_gated_decoder_0_node_9;
    aux_ic_input_level5_clock_gated_decoder_0_which_one_0_3 = aux_level5_clock_gated_decoder_0_node_11;
    aux_level5_clock_gated_decoder_0_which_one_0_node_3 = aux_ic_input_level5_clock_gated_decoder_0_which_one_0_3;
    aux_level5_clock_gated_decoder_0_which_one_0_node_0 = aux_ic_input_level5_clock_gated_decoder_0_which_one_0_0;
    aux_level5_clock_gated_decoder_0_which_one_0_node_1 = aux_ic_input_level5_clock_gated_decoder_0_which_one_0_1;
    aux_level5_clock_gated_decoder_0_which_one_0_node_2 = aux_ic_input_level5_clock_gated_decoder_0_which_one_0_2;
    aux_level5_clock_gated_decoder_0_which_one_0_node_42 = aux_level5_clock_gated_decoder_0_which_one_0_node_3;
    aux_level5_clock_gated_decoder_0_which_one_0_node_43 = aux_level5_clock_gated_decoder_0_which_one_0_node_42;
    aux_level5_clock_gated_decoder_0_which_one_0_node_44 = aux_level5_clock_gated_decoder_0_which_one_0_node_43;
    aux_level5_clock_gated_decoder_0_which_one_0_node_12 = aux_level5_clock_gated_decoder_0_which_one_0_node_0;
    aux_level5_clock_gated_decoder_0_which_one_0_node_22 = aux_level5_clock_gated_decoder_0_which_one_0_node_1;
    aux_level5_clock_gated_decoder_0_which_one_0_node_32 = aux_level5_clock_gated_decoder_0_which_one_0_node_2;
    aux_level5_clock_gated_decoder_0_which_one_0_node_45 = aux_level5_clock_gated_decoder_0_which_one_0_node_44;
    aux_level5_clock_gated_decoder_0_which_one_0_not_13 = !aux_level5_clock_gated_decoder_0_which_one_0_node_12;
    aux_level5_clock_gated_decoder_0_which_one_0_not_23 = !aux_level5_clock_gated_decoder_0_which_one_0_node_22;
    aux_level5_clock_gated_decoder_0_which_one_0_not_33 = !aux_level5_clock_gated_decoder_0_which_one_0_node_32;
    aux_level5_clock_gated_decoder_0_which_one_0_node_46 = aux_level5_clock_gated_decoder_0_which_one_0_node_45;
    aux_level5_clock_gated_decoder_0_which_one_0_node_14 = aux_level5_clock_gated_decoder_0_which_one_0_not_13;
    aux_level5_clock_gated_decoder_0_which_one_0_node_18 = aux_level5_clock_gated_decoder_0_which_one_0_node_12;
    aux_level5_clock_gated_decoder_0_which_one_0_node_24 = aux_level5_clock_gated_decoder_0_which_one_0_not_23;
    aux_level5_clock_gated_decoder_0_which_one_0_node_28 = aux_level5_clock_gated_decoder_0_which_one_0_node_22;
    aux_level5_clock_gated_decoder_0_which_one_0_node_34 = aux_level5_clock_gated_decoder_0_which_one_0_not_33;
    aux_level5_clock_gated_decoder_0_which_one_0_node_38 = aux_level5_clock_gated_decoder_0_which_one_0_node_32;
    aux_level5_clock_gated_decoder_0_which_one_0_node_47 = aux_level5_clock_gated_decoder_0_which_one_0_node_46;
    aux_level5_clock_gated_decoder_0_which_one_0_node_15 = aux_level5_clock_gated_decoder_0_which_one_0_node_14;
    aux_level5_clock_gated_decoder_0_which_one_0_node_19 = aux_level5_clock_gated_decoder_0_which_one_0_node_18;
    aux_level5_clock_gated_decoder_0_which_one_0_node_25 = aux_level5_clock_gated_decoder_0_which_one_0_node_24;
    aux_level5_clock_gated_decoder_0_which_one_0_node_29 = aux_level5_clock_gated_decoder_0_which_one_0_node_28;
    aux_level5_clock_gated_decoder_0_which_one_0_node_35 = aux_level5_clock_gated_decoder_0_which_one_0_node_34;
    aux_level5_clock_gated_decoder_0_which_one_0_node_39 = aux_level5_clock_gated_decoder_0_which_one_0_node_38;
    aux_level5_clock_gated_decoder_0_which_one_0_node_48 = aux_level5_clock_gated_decoder_0_which_one_0_node_47;
    aux_level5_clock_gated_decoder_0_which_one_0_node_16 = aux_level5_clock_gated_decoder_0_which_one_0_node_15;
    aux_level5_clock_gated_decoder_0_which_one_0_node_20 = aux_level5_clock_gated_decoder_0_which_one_0_node_19;
    aux_level5_clock_gated_decoder_0_which_one_0_node_26 = aux_level5_clock_gated_decoder_0_which_one_0_node_25;
    aux_level5_clock_gated_decoder_0_which_one_0_node_30 = aux_level5_clock_gated_decoder_0_which_one_0_node_29;
    aux_level5_clock_gated_decoder_0_which_one_0_node_36 = aux_level5_clock_gated_decoder_0_which_one_0_node_35;
    aux_level5_clock_gated_decoder_0_which_one_0_node_40 = aux_level5_clock_gated_decoder_0_which_one_0_node_39;
    aux_level5_clock_gated_decoder_0_which_one_0_node_49 = aux_level5_clock_gated_decoder_0_which_one_0_node_48;
    aux_level5_clock_gated_decoder_0_which_one_0_node_17 = aux_level5_clock_gated_decoder_0_which_one_0_node_16;
    aux_level5_clock_gated_decoder_0_which_one_0_node_21 = aux_level5_clock_gated_decoder_0_which_one_0_node_20;
    aux_level5_clock_gated_decoder_0_which_one_0_node_27 = aux_level5_clock_gated_decoder_0_which_one_0_node_26;
    aux_level5_clock_gated_decoder_0_which_one_0_node_31 = aux_level5_clock_gated_decoder_0_which_one_0_node_30;
    aux_level5_clock_gated_decoder_0_which_one_0_node_37 = aux_level5_clock_gated_decoder_0_which_one_0_node_36;
    aux_level5_clock_gated_decoder_0_which_one_0_node_41 = aux_level5_clock_gated_decoder_0_which_one_0_node_40;
    aux_level5_clock_gated_decoder_0_which_one_0_node_50 = aux_level5_clock_gated_decoder_0_which_one_0_node_49;
    aux_level5_clock_gated_decoder_0_which_one_0_and_4 = aux_level5_clock_gated_decoder_0_which_one_0_node_14 && aux_level5_clock_gated_decoder_0_which_one_0_node_24 && aux_level5_clock_gated_decoder_0_which_one_0_node_34 && aux_level5_clock_gated_decoder_0_which_one_0_node_43;
    aux_level5_clock_gated_decoder_0_which_one_0_and_5 = aux_level5_clock_gated_decoder_0_which_one_0_node_18 && aux_level5_clock_gated_decoder_0_which_one_0_node_25 && aux_level5_clock_gated_decoder_0_which_one_0_node_35 && aux_level5_clock_gated_decoder_0_which_one_0_node_44;
    aux_level5_clock_gated_decoder_0_which_one_0_and_6 = aux_level5_clock_gated_decoder_0_which_one_0_node_15 && aux_level5_clock_gated_decoder_0_which_one_0_node_28 && aux_level5_clock_gated_decoder_0_which_one_0_node_36 && aux_level5_clock_gated_decoder_0_which_one_0_node_45;
    aux_level5_clock_gated_decoder_0_which_one_0_and_7 = aux_level5_clock_gated_decoder_0_which_one_0_node_19 && aux_level5_clock_gated_decoder_0_which_one_0_node_29 && aux_level5_clock_gated_decoder_0_which_one_0_node_37 && aux_level5_clock_gated_decoder_0_which_one_0_node_46;
    aux_level5_clock_gated_decoder_0_which_one_0_and_8 = aux_level5_clock_gated_decoder_0_which_one_0_node_16 && aux_level5_clock_gated_decoder_0_which_one_0_node_26 && aux_level5_clock_gated_decoder_0_which_one_0_node_38 && aux_level5_clock_gated_decoder_0_which_one_0_node_47;
    aux_level5_clock_gated_decoder_0_which_one_0_and_9 = aux_level5_clock_gated_decoder_0_which_one_0_node_20 && aux_level5_clock_gated_decoder_0_which_one_0_node_27 && aux_level5_clock_gated_decoder_0_which_one_0_node_39 && aux_level5_clock_gated_decoder_0_which_one_0_node_48;
    aux_level5_clock_gated_decoder_0_which_one_0_and_10 = aux_level5_clock_gated_decoder_0_which_one_0_node_17 && aux_level5_clock_gated_decoder_0_which_one_0_node_30 && aux_level5_clock_gated_decoder_0_which_one_0_node_40 && aux_level5_clock_gated_decoder_0_which_one_0_node_49;
    aux_level5_clock_gated_decoder_0_which_one_0_and_11 = aux_level5_clock_gated_decoder_0_which_one_0_node_21 && aux_level5_clock_gated_decoder_0_which_one_0_node_31 && aux_level5_clock_gated_decoder_0_which_one_0_node_41 && aux_level5_clock_gated_decoder_0_which_one_0_node_50;
    aux_level5_clock_gated_decoder_0_which_one_0_node_51 = aux_level5_clock_gated_decoder_0_which_one_0_and_4;
    aux_level5_clock_gated_decoder_0_which_one_0_node_52 = aux_level5_clock_gated_decoder_0_which_one_0_and_5;
    aux_level5_clock_gated_decoder_0_which_one_0_node_53 = aux_level5_clock_gated_decoder_0_which_one_0_and_6;
    aux_level5_clock_gated_decoder_0_which_one_0_node_54 = aux_level5_clock_gated_decoder_0_which_one_0_and_7;
    aux_level5_clock_gated_decoder_0_which_one_0_node_55 = aux_level5_clock_gated_decoder_0_which_one_0_and_8;
    aux_level5_clock_gated_decoder_0_which_one_0_node_56 = aux_level5_clock_gated_decoder_0_which_one_0_and_9;
    aux_level5_clock_gated_decoder_0_which_one_0_node_57 = aux_level5_clock_gated_decoder_0_which_one_0_and_10;
    aux_level5_clock_gated_decoder_0_which_one_0_node_58 = aux_level5_clock_gated_decoder_0_which_one_0_and_11;
    aux_level5_clock_gated_decoder_0_which_one_0_out0 = aux_level5_clock_gated_decoder_0_which_one_0_node_51;
    aux_level5_clock_gated_decoder_0_which_one_0_out1_1 = aux_level5_clock_gated_decoder_0_which_one_0_node_52;
    aux_level5_clock_gated_decoder_0_which_one_0_out2_2 = aux_level5_clock_gated_decoder_0_which_one_0_node_53;
    aux_level5_clock_gated_decoder_0_which_one_0_out3_3 = aux_level5_clock_gated_decoder_0_which_one_0_node_54;
    aux_level5_clock_gated_decoder_0_which_one_0_out4_4 = aux_level5_clock_gated_decoder_0_which_one_0_node_55;
    aux_level5_clock_gated_decoder_0_which_one_0_out5_5 = aux_level5_clock_gated_decoder_0_which_one_0_node_56;
    aux_level5_clock_gated_decoder_0_which_one_0_out6_6 = aux_level5_clock_gated_decoder_0_which_one_0_node_57;
    aux_level5_clock_gated_decoder_0_which_one_0_out7_7 = aux_level5_clock_gated_decoder_0_which_one_0_node_58;
    // End IC: WHICH ONE
    aux_level5_clock_gated_decoder_0_node_40 = aux_level5_clock_gated_decoder_0_node_39;
    aux_level5_clock_gated_decoder_0_node_20 = aux_level5_clock_gated_decoder_0_which_one_0_out0;
    aux_level5_clock_gated_decoder_0_node_22 = aux_level5_clock_gated_decoder_0_which_one_0_out1_1;
    aux_level5_clock_gated_decoder_0_node_24 = aux_level5_clock_gated_decoder_0_which_one_0_out2_2;
    aux_level5_clock_gated_decoder_0_node_26 = aux_level5_clock_gated_decoder_0_which_one_0_out4_4;
    aux_level5_clock_gated_decoder_0_node_28 = aux_level5_clock_gated_decoder_0_which_one_0_out5_5;
    aux_level5_clock_gated_decoder_0_node_30 = aux_level5_clock_gated_decoder_0_which_one_0_out6_6;
    aux_level5_clock_gated_decoder_0_node_32 = aux_level5_clock_gated_decoder_0_which_one_0_out7_7;
    aux_level5_clock_gated_decoder_0_node_41 = aux_level5_clock_gated_decoder_0_node_40;
    aux_level5_clock_gated_decoder_0_node_21 = aux_level5_clock_gated_decoder_0_node_20;
    aux_level5_clock_gated_decoder_0_node_23 = aux_level5_clock_gated_decoder_0_node_22;
    aux_level5_clock_gated_decoder_0_node_25 = aux_level5_clock_gated_decoder_0_node_24;
    aux_level5_clock_gated_decoder_0_node_27 = aux_level5_clock_gated_decoder_0_node_26;
    aux_level5_clock_gated_decoder_0_node_29 = aux_level5_clock_gated_decoder_0_node_28;
    aux_level5_clock_gated_decoder_0_node_31 = aux_level5_clock_gated_decoder_0_node_30;
    aux_level5_clock_gated_decoder_0_node_33 = aux_level5_clock_gated_decoder_0_node_32;
    aux_level5_clock_gated_decoder_0_node_42 = aux_level5_clock_gated_decoder_0_node_41;
    aux_level5_clock_gated_decoder_0_and_12 = aux_level5_clock_gated_decoder_0_node_21 && aux_level5_clock_gated_decoder_0_node_42;
    aux_level5_clock_gated_decoder_0_and_13 = aux_level5_clock_gated_decoder_0_node_23 && aux_level5_clock_gated_decoder_0_node_41;
    aux_level5_clock_gated_decoder_0_and_14 = aux_level5_clock_gated_decoder_0_node_25 && aux_level5_clock_gated_decoder_0_node_40;
    aux_level5_clock_gated_decoder_0_and_15 = aux_level5_clock_gated_decoder_0_which_one_0_out3_3 && aux_level5_clock_gated_decoder_0_node_39;
    aux_level5_clock_gated_decoder_0_and_16 = aux_level5_clock_gated_decoder_0_node_27 && aux_level5_clock_gated_decoder_0_node_38;
    aux_level5_clock_gated_decoder_0_and_17 = aux_level5_clock_gated_decoder_0_node_29 && aux_level5_clock_gated_decoder_0_node_37;
    aux_level5_clock_gated_decoder_0_and_18 = aux_level5_clock_gated_decoder_0_node_31 && aux_level5_clock_gated_decoder_0_node_36;
    aux_level5_clock_gated_decoder_0_and_19 = aux_level5_clock_gated_decoder_0_node_33 && aux_level5_clock_gated_decoder_0_node_35;
    aux_level5_clock_gated_decoder_0_node_43 = aux_level5_clock_gated_decoder_0_and_12;
    aux_level5_clock_gated_decoder_0_node_44 = aux_level5_clock_gated_decoder_0_and_13;
    aux_level5_clock_gated_decoder_0_node_45 = aux_level5_clock_gated_decoder_0_and_14;
    aux_level5_clock_gated_decoder_0_node_46 = aux_level5_clock_gated_decoder_0_and_15;
    aux_level5_clock_gated_decoder_0_node_47 = aux_level5_clock_gated_decoder_0_and_16;
    aux_level5_clock_gated_decoder_0_node_48 = aux_level5_clock_gated_decoder_0_and_17;
    aux_level5_clock_gated_decoder_0_node_49 = aux_level5_clock_gated_decoder_0_and_18;
    aux_level5_clock_gated_decoder_0_node_50 = aux_level5_clock_gated_decoder_0_and_19;
    aux_level5_clock_gated_decoder_0_out0 = aux_level5_clock_gated_decoder_0_node_43;
    aux_level5_clock_gated_decoder_0_out1_1 = aux_level5_clock_gated_decoder_0_node_44;
    aux_level5_clock_gated_decoder_0_out2_2 = aux_level5_clock_gated_decoder_0_node_45;
    aux_level5_clock_gated_decoder_0_out3_3 = aux_level5_clock_gated_decoder_0_node_46;
    aux_level5_clock_gated_decoder_0_out4_4 = aux_level5_clock_gated_decoder_0_node_47;
    aux_level5_clock_gated_decoder_0_out5_5 = aux_level5_clock_gated_decoder_0_node_48;
    aux_level5_clock_gated_decoder_0_out6_6 = aux_level5_clock_gated_decoder_0_node_49;
    aux_level5_clock_gated_decoder_0_out7_7 = aux_level5_clock_gated_decoder_0_node_50;
    // End IC: LEVEL5_CLOCK_GATED_DECODER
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
    digitalWrite(led1_1, aux_level5_clock_gated_decoder_0_out0);
    digitalWrite(led2_1, aux_level5_clock_gated_decoder_0_out1_1);
    digitalWrite(led3_1, aux_level5_clock_gated_decoder_0_out2_2);
    digitalWrite(led4_1, aux_level5_clock_gated_decoder_0_out3_3);
    digitalWrite(led5_1, aux_level5_clock_gated_decoder_0_out4_4);
    digitalWrite(led6_1, aux_level5_clock_gated_decoder_0_out5_5);
    digitalWrite(led7_1, aux_level5_clock_gated_decoder_0_out6_6);
    digitalWrite(led8_1, aux_level5_clock_gated_decoder_0_out7_7);
}
