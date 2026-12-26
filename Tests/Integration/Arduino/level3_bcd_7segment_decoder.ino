// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 11/18 pins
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
const int led5_1 = 4;
const int led6_1 = 5;
const int led7_1 = 6;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
// IC: LEVEL3_BCD_7SEGMENT_DECODER
bool aux_level3_bcd_7segment_decoder_0_segmenta = LOW;
bool aux_level3_bcd_7segment_decoder_0_segmentb_1 = LOW;
bool aux_level3_bcd_7segment_decoder_0_segmentc_2 = LOW;
bool aux_level3_bcd_7segment_decoder_0_segmentd_3 = LOW;
bool aux_level3_bcd_7segment_decoder_0_segmente_4 = LOW;
bool aux_level3_bcd_7segment_decoder_0_segmentf_5 = LOW;
bool aux_level3_bcd_7segment_decoder_0_segmentg_6 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_0 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_1 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_2 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_3 = LOW;
bool aux_level3_bcd_7segment_decoder_0_not_4 = LOW;
bool aux_level3_bcd_7segment_decoder_0_not_5 = LOW;
bool aux_level3_bcd_7segment_decoder_0_not_6 = LOW;
bool aux_level3_bcd_7segment_decoder_0_not_7 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_8 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_9 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_10 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_11 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_12 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_13 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_14 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_15 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_16 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_17 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_18 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_19 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_20 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_21 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_22 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_23 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_24 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_25 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_26 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_27 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_28 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_29 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_30 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_31 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_32 = LOW;
bool aux_ic_input_level3_bcd_7segment_decoder_0_0 = LOW;
bool aux_ic_input_level3_bcd_7segment_decoder_0_1 = LOW;
bool aux_ic_input_level3_bcd_7segment_decoder_0_2 = LOW;
bool aux_ic_input_level3_bcd_7segment_decoder_0_3 = LOW;
// End IC: LEVEL3_BCD_7SEGMENT_DECODER

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
    pinMode(led5_1, OUTPUT);
    pinMode(led6_1, OUTPUT);
    pinMode(led7_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL3_BCD_7SEGMENT_DECODER
    aux_ic_input_level3_bcd_7segment_decoder_0_0 = input_switch1_val;
    aux_ic_input_level3_bcd_7segment_decoder_0_1 = input_switch2_val;
    aux_ic_input_level3_bcd_7segment_decoder_0_2 = input_switch3_val;
    aux_ic_input_level3_bcd_7segment_decoder_0_3 = input_switch4_val;
    aux_level3_bcd_7segment_decoder_0_node_0 = aux_ic_input_level3_bcd_7segment_decoder_0_0;
    aux_level3_bcd_7segment_decoder_0_node_1 = aux_ic_input_level3_bcd_7segment_decoder_0_1;
    aux_level3_bcd_7segment_decoder_0_node_2 = aux_ic_input_level3_bcd_7segment_decoder_0_2;
    aux_level3_bcd_7segment_decoder_0_node_3 = aux_ic_input_level3_bcd_7segment_decoder_0_3;
    aux_level3_bcd_7segment_decoder_0_not_4 = !aux_level3_bcd_7segment_decoder_0_node_0;
    aux_level3_bcd_7segment_decoder_0_not_5 = !aux_level3_bcd_7segment_decoder_0_node_1;
    aux_level3_bcd_7segment_decoder_0_not_6 = !aux_level3_bcd_7segment_decoder_0_node_2;
    aux_level3_bcd_7segment_decoder_0_not_7 = !aux_level3_bcd_7segment_decoder_0_node_3;
    aux_level3_bcd_7segment_decoder_0_and_8 = aux_level3_bcd_7segment_decoder_0_not_4 && aux_level3_bcd_7segment_decoder_0_not_5 && aux_level3_bcd_7segment_decoder_0_not_6 && aux_level3_bcd_7segment_decoder_0_not_7;
    aux_level3_bcd_7segment_decoder_0_and_9 = aux_level3_bcd_7segment_decoder_0_node_0 && aux_level3_bcd_7segment_decoder_0_not_5 && aux_level3_bcd_7segment_decoder_0_not_6 && aux_level3_bcd_7segment_decoder_0_not_7;
    aux_level3_bcd_7segment_decoder_0_and_11 = aux_level3_bcd_7segment_decoder_0_node_0 && aux_level3_bcd_7segment_decoder_0_node_1 && aux_level3_bcd_7segment_decoder_0_not_6 && aux_level3_bcd_7segment_decoder_0_not_7;
    aux_level3_bcd_7segment_decoder_0_and_12 = aux_level3_bcd_7segment_decoder_0_not_4 && aux_level3_bcd_7segment_decoder_0_not_5 && aux_level3_bcd_7segment_decoder_0_node_2 && aux_level3_bcd_7segment_decoder_0_not_7;
    aux_level3_bcd_7segment_decoder_0_and_13 = aux_level3_bcd_7segment_decoder_0_node_0 && aux_level3_bcd_7segment_decoder_0_not_5 && aux_level3_bcd_7segment_decoder_0_node_2 && aux_level3_bcd_7segment_decoder_0_not_7;
    aux_level3_bcd_7segment_decoder_0_and_14 = aux_level3_bcd_7segment_decoder_0_not_4 && aux_level3_bcd_7segment_decoder_0_node_1 && aux_level3_bcd_7segment_decoder_0_node_2 && aux_level3_bcd_7segment_decoder_0_not_7;
    aux_level3_bcd_7segment_decoder_0_and_15 = aux_level3_bcd_7segment_decoder_0_node_0 && aux_level3_bcd_7segment_decoder_0_node_1 && aux_level3_bcd_7segment_decoder_0_node_2 && aux_level3_bcd_7segment_decoder_0_not_7;
    aux_level3_bcd_7segment_decoder_0_and_16 = aux_level3_bcd_7segment_decoder_0_not_4 && aux_level3_bcd_7segment_decoder_0_not_5 && aux_level3_bcd_7segment_decoder_0_not_6 && aux_level3_bcd_7segment_decoder_0_node_3;
    aux_level3_bcd_7segment_decoder_0_and_10 = aux_level3_bcd_7segment_decoder_0_not_4 && aux_level3_bcd_7segment_decoder_0_node_1 && aux_level3_bcd_7segment_decoder_0_not_6 && aux_level3_bcd_7segment_decoder_0_not_7;
    aux_level3_bcd_7segment_decoder_0_and_17 = aux_level3_bcd_7segment_decoder_0_node_0 && aux_level3_bcd_7segment_decoder_0_not_5 && aux_level3_bcd_7segment_decoder_0_not_6 && aux_level3_bcd_7segment_decoder_0_node_3;
    aux_level3_bcd_7segment_decoder_0_or_22 = aux_level3_bcd_7segment_decoder_0_and_8 || aux_level3_bcd_7segment_decoder_0_and_9 || aux_level3_bcd_7segment_decoder_0_and_11 || aux_level3_bcd_7segment_decoder_0_and_12 || aux_level3_bcd_7segment_decoder_0_and_13 || aux_level3_bcd_7segment_decoder_0_and_14 || aux_level3_bcd_7segment_decoder_0_and_15 || aux_level3_bcd_7segment_decoder_0_and_16;
    aux_level3_bcd_7segment_decoder_0_or_18 = aux_level3_bcd_7segment_decoder_0_and_8 || aux_level3_bcd_7segment_decoder_0_and_10 || aux_level3_bcd_7segment_decoder_0_and_11 || aux_level3_bcd_7segment_decoder_0_and_13 || aux_level3_bcd_7segment_decoder_0_and_14 || aux_level3_bcd_7segment_decoder_0_and_15 || aux_level3_bcd_7segment_decoder_0_and_16 || aux_level3_bcd_7segment_decoder_0_and_17;
    aux_level3_bcd_7segment_decoder_0_or_20 = aux_level3_bcd_7segment_decoder_0_and_8 || aux_level3_bcd_7segment_decoder_0_and_9 || aux_level3_bcd_7segment_decoder_0_and_10 || aux_level3_bcd_7segment_decoder_0_and_11 || aux_level3_bcd_7segment_decoder_0_and_12 || aux_level3_bcd_7segment_decoder_0_and_15 || aux_level3_bcd_7segment_decoder_0_and_16 || aux_level3_bcd_7segment_decoder_0_and_17;
    aux_level3_bcd_7segment_decoder_0_or_23 = aux_level3_bcd_7segment_decoder_0_or_22 || aux_level3_bcd_7segment_decoder_0_and_17;
    aux_level3_bcd_7segment_decoder_0_or_25 = aux_level3_bcd_7segment_decoder_0_and_8 || aux_level3_bcd_7segment_decoder_0_and_10 || aux_level3_bcd_7segment_decoder_0_and_11 || aux_level3_bcd_7segment_decoder_0_and_13 || aux_level3_bcd_7segment_decoder_0_and_14 || aux_level3_bcd_7segment_decoder_0_and_16 || aux_level3_bcd_7segment_decoder_0_and_17;
    aux_level3_bcd_7segment_decoder_0_or_27 = aux_level3_bcd_7segment_decoder_0_and_8 || aux_level3_bcd_7segment_decoder_0_and_10 || aux_level3_bcd_7segment_decoder_0_and_14 || aux_level3_bcd_7segment_decoder_0_and_16;
    aux_level3_bcd_7segment_decoder_0_or_29 = aux_level3_bcd_7segment_decoder_0_and_8 || aux_level3_bcd_7segment_decoder_0_and_12 || aux_level3_bcd_7segment_decoder_0_and_13 || aux_level3_bcd_7segment_decoder_0_and_14 || aux_level3_bcd_7segment_decoder_0_and_16 || aux_level3_bcd_7segment_decoder_0_and_17;
    aux_level3_bcd_7segment_decoder_0_or_31 = aux_level3_bcd_7segment_decoder_0_and_10 || aux_level3_bcd_7segment_decoder_0_and_11 || aux_level3_bcd_7segment_decoder_0_and_12 || aux_level3_bcd_7segment_decoder_0_and_13 || aux_level3_bcd_7segment_decoder_0_and_14 || aux_level3_bcd_7segment_decoder_0_and_16 || aux_level3_bcd_7segment_decoder_0_and_17;
    aux_level3_bcd_7segment_decoder_0_node_19 = aux_level3_bcd_7segment_decoder_0_or_18;
    aux_level3_bcd_7segment_decoder_0_node_21 = aux_level3_bcd_7segment_decoder_0_or_20;
    aux_level3_bcd_7segment_decoder_0_node_24 = aux_level3_bcd_7segment_decoder_0_or_23;
    aux_level3_bcd_7segment_decoder_0_node_26 = aux_level3_bcd_7segment_decoder_0_or_25;
    aux_level3_bcd_7segment_decoder_0_node_28 = aux_level3_bcd_7segment_decoder_0_or_27;
    aux_level3_bcd_7segment_decoder_0_node_30 = aux_level3_bcd_7segment_decoder_0_or_29;
    aux_level3_bcd_7segment_decoder_0_node_32 = aux_level3_bcd_7segment_decoder_0_or_31;
    aux_level3_bcd_7segment_decoder_0_segmenta = aux_level3_bcd_7segment_decoder_0_node_19;
    aux_level3_bcd_7segment_decoder_0_segmentb_1 = aux_level3_bcd_7segment_decoder_0_node_21;
    aux_level3_bcd_7segment_decoder_0_segmentc_2 = aux_level3_bcd_7segment_decoder_0_node_24;
    aux_level3_bcd_7segment_decoder_0_segmentd_3 = aux_level3_bcd_7segment_decoder_0_node_26;
    aux_level3_bcd_7segment_decoder_0_segmente_4 = aux_level3_bcd_7segment_decoder_0_node_28;
    aux_level3_bcd_7segment_decoder_0_segmentf_5 = aux_level3_bcd_7segment_decoder_0_node_30;
    aux_level3_bcd_7segment_decoder_0_segmentg_6 = aux_level3_bcd_7segment_decoder_0_node_32;
    // End IC: LEVEL3_BCD_7SEGMENT_DECODER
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
    digitalWrite(led1_1, aux_level3_bcd_7segment_decoder_0_segmenta);
    digitalWrite(led2_1, aux_level3_bcd_7segment_decoder_0_segmentb_1);
    digitalWrite(led3_1, aux_level3_bcd_7segment_decoder_0_segmentc_2);
    digitalWrite(led4_1, aux_level3_bcd_7segment_decoder_0_segmentd_3);
    digitalWrite(led5_1, aux_level3_bcd_7segment_decoder_0_segmente_4);
    digitalWrite(led6_1, aux_level3_bcd_7segment_decoder_0_segmentf_5);
    digitalWrite(led7_1, aux_level3_bcd_7segment_decoder_0_segmentg_6);
}
