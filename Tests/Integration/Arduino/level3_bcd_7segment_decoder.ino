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
bool aux_level3_bcd_7segment_decoder_0_and_0 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_1 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_2 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_3 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_4 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_5 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_6 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_7 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_8 = LOW;
bool aux_level3_bcd_7segment_decoder_0_and_9 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_10 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_11 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_12 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_13 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_14 = LOW;
bool aux_level3_bcd_7segment_decoder_0_not_15 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_16 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_17 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_18 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_19 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_20 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_21 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_22 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_23 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_24 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_25 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_26 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_27 = LOW;
bool aux_level3_bcd_7segment_decoder_0_not_28 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_29 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_30 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_31 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_32 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_33 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_34 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_35 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_36 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_37 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_38 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_39 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_40 = LOW;
bool aux_level3_bcd_7segment_decoder_0_not_41 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_42 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_43 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_44 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_45 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_46 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_47 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_48 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_49 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_50 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_51 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_52 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_53 = LOW;
bool aux_level3_bcd_7segment_decoder_0_not_54 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_55 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_56 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_57 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_58 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_59 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_60 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_61 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_62 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_63 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_64 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_65 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_66 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_67 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_68 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_69 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_70 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_71 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_72 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_73 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_74 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_75 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_76 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_77 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_78 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_79 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_80 = LOW;
bool aux_level3_bcd_7segment_decoder_0_or_81 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_82 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_83 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_84 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_85 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_86 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_87 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_88 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_89 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_90 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_91 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_92 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_93 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_94 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_95 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_96 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_97 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_98 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_99 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_100 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_101 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_102 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_103 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_104 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_105 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_106 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_107 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_108 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_109 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_110 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_111 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_112 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_113 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_114 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_115 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_116 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_117 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_118 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_119 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_120 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_121 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_122 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_123 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_124 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_125 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_126 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_127 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_128 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_129 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_130 = LOW;
bool aux_level3_bcd_7segment_decoder_0_node_131 = LOW;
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
    aux_level3_bcd_7segment_decoder_0_node_13 = aux_ic_input_level3_bcd_7segment_decoder_0_3;
    aux_level3_bcd_7segment_decoder_0_node_10 = aux_ic_input_level3_bcd_7segment_decoder_0_0;
    aux_level3_bcd_7segment_decoder_0_node_11 = aux_ic_input_level3_bcd_7segment_decoder_0_1;
    aux_level3_bcd_7segment_decoder_0_node_12 = aux_ic_input_level3_bcd_7segment_decoder_0_2;
    aux_level3_bcd_7segment_decoder_0_node_53 = aux_level3_bcd_7segment_decoder_0_node_13;
    aux_level3_bcd_7segment_decoder_0_node_14 = aux_level3_bcd_7segment_decoder_0_node_10;
    aux_level3_bcd_7segment_decoder_0_node_27 = aux_level3_bcd_7segment_decoder_0_node_11;
    aux_level3_bcd_7segment_decoder_0_node_40 = aux_level3_bcd_7segment_decoder_0_node_12;
    aux_level3_bcd_7segment_decoder_0_node_55 = aux_level3_bcd_7segment_decoder_0_node_53;
    aux_level3_bcd_7segment_decoder_0_node_16 = aux_level3_bcd_7segment_decoder_0_node_14;
    aux_level3_bcd_7segment_decoder_0_node_29 = aux_level3_bcd_7segment_decoder_0_node_27;
    aux_level3_bcd_7segment_decoder_0_node_42 = aux_level3_bcd_7segment_decoder_0_node_40;
    aux_level3_bcd_7segment_decoder_0_not_54 = !aux_level3_bcd_7segment_decoder_0_node_55;
    aux_level3_bcd_7segment_decoder_0_not_15 = !aux_level3_bcd_7segment_decoder_0_node_16;
    aux_level3_bcd_7segment_decoder_0_not_28 = !aux_level3_bcd_7segment_decoder_0_node_29;
    aux_level3_bcd_7segment_decoder_0_not_41 = !aux_level3_bcd_7segment_decoder_0_node_42;
    aux_level3_bcd_7segment_decoder_0_node_56 = aux_level3_bcd_7segment_decoder_0_not_54;
    aux_level3_bcd_7segment_decoder_0_node_17 = aux_level3_bcd_7segment_decoder_0_not_15;
    aux_level3_bcd_7segment_decoder_0_node_30 = aux_level3_bcd_7segment_decoder_0_not_28;
    aux_level3_bcd_7segment_decoder_0_node_43 = aux_level3_bcd_7segment_decoder_0_not_41;
    aux_level3_bcd_7segment_decoder_0_node_57 = aux_level3_bcd_7segment_decoder_0_node_56;
    aux_level3_bcd_7segment_decoder_0_node_18 = aux_level3_bcd_7segment_decoder_0_node_17;
    aux_level3_bcd_7segment_decoder_0_node_22 = aux_level3_bcd_7segment_decoder_0_node_14;
    aux_level3_bcd_7segment_decoder_0_node_31 = aux_level3_bcd_7segment_decoder_0_node_30;
    aux_level3_bcd_7segment_decoder_0_node_44 = aux_level3_bcd_7segment_decoder_0_node_43;
    aux_level3_bcd_7segment_decoder_0_node_58 = aux_level3_bcd_7segment_decoder_0_node_57;
    aux_level3_bcd_7segment_decoder_0_node_19 = aux_level3_bcd_7segment_decoder_0_node_18;
    aux_level3_bcd_7segment_decoder_0_node_23 = aux_level3_bcd_7segment_decoder_0_node_22;
    aux_level3_bcd_7segment_decoder_0_node_32 = aux_level3_bcd_7segment_decoder_0_node_31;
    aux_level3_bcd_7segment_decoder_0_node_45 = aux_level3_bcd_7segment_decoder_0_node_44;
    aux_level3_bcd_7segment_decoder_0_node_59 = aux_level3_bcd_7segment_decoder_0_node_58;
    aux_level3_bcd_7segment_decoder_0_node_20 = aux_level3_bcd_7segment_decoder_0_node_19;
    aux_level3_bcd_7segment_decoder_0_node_24 = aux_level3_bcd_7segment_decoder_0_node_23;
    aux_level3_bcd_7segment_decoder_0_node_33 = aux_level3_bcd_7segment_decoder_0_node_32;
    aux_level3_bcd_7segment_decoder_0_node_36 = aux_level3_bcd_7segment_decoder_0_node_27;
    aux_level3_bcd_7segment_decoder_0_node_46 = aux_level3_bcd_7segment_decoder_0_node_45;
    aux_level3_bcd_7segment_decoder_0_node_49 = aux_level3_bcd_7segment_decoder_0_node_40;
    aux_level3_bcd_7segment_decoder_0_node_60 = aux_level3_bcd_7segment_decoder_0_node_59;
    aux_level3_bcd_7segment_decoder_0_node_21 = aux_level3_bcd_7segment_decoder_0_node_20;
    aux_level3_bcd_7segment_decoder_0_node_25 = aux_level3_bcd_7segment_decoder_0_node_24;
    aux_level3_bcd_7segment_decoder_0_node_34 = aux_level3_bcd_7segment_decoder_0_node_33;
    aux_level3_bcd_7segment_decoder_0_node_37 = aux_level3_bcd_7segment_decoder_0_node_36;
    aux_level3_bcd_7segment_decoder_0_node_47 = aux_level3_bcd_7segment_decoder_0_node_46;
    aux_level3_bcd_7segment_decoder_0_node_50 = aux_level3_bcd_7segment_decoder_0_node_49;
    aux_level3_bcd_7segment_decoder_0_node_61 = aux_level3_bcd_7segment_decoder_0_node_60;
    aux_level3_bcd_7segment_decoder_0_node_64 = aux_level3_bcd_7segment_decoder_0_node_53;
    aux_level3_bcd_7segment_decoder_0_and_8 = aux_level3_bcd_7segment_decoder_0_node_21 && aux_level3_bcd_7segment_decoder_0_node_34 && aux_level3_bcd_7segment_decoder_0_node_47 && aux_level3_bcd_7segment_decoder_0_node_64;
    aux_level3_bcd_7segment_decoder_0_node_26 = aux_level3_bcd_7segment_decoder_0_node_25;
    aux_level3_bcd_7segment_decoder_0_node_35 = aux_level3_bcd_7segment_decoder_0_node_34;
    aux_level3_bcd_7segment_decoder_0_node_38 = aux_level3_bcd_7segment_decoder_0_node_37;
    aux_level3_bcd_7segment_decoder_0_node_48 = aux_level3_bcd_7segment_decoder_0_node_47;
    aux_level3_bcd_7segment_decoder_0_node_51 = aux_level3_bcd_7segment_decoder_0_node_50;
    aux_level3_bcd_7segment_decoder_0_node_62 = aux_level3_bcd_7segment_decoder_0_node_61;
    aux_level3_bcd_7segment_decoder_0_node_65 = aux_level3_bcd_7segment_decoder_0_node_64;
    aux_level3_bcd_7segment_decoder_0_and_0 = aux_level3_bcd_7segment_decoder_0_node_17 && aux_level3_bcd_7segment_decoder_0_node_30 && aux_level3_bcd_7segment_decoder_0_node_43 && aux_level3_bcd_7segment_decoder_0_node_56;
    aux_level3_bcd_7segment_decoder_0_and_6 = aux_level3_bcd_7segment_decoder_0_node_20 && aux_level3_bcd_7segment_decoder_0_node_38 && aux_level3_bcd_7segment_decoder_0_node_51 && aux_level3_bcd_7segment_decoder_0_node_62;
    aux_level3_bcd_7segment_decoder_0_and_9 = aux_level3_bcd_7segment_decoder_0_node_26 && aux_level3_bcd_7segment_decoder_0_node_35 && aux_level3_bcd_7segment_decoder_0_node_48 && aux_level3_bcd_7segment_decoder_0_node_65;
    aux_level3_bcd_7segment_decoder_0_node_119 = aux_level3_bcd_7segment_decoder_0_and_8;
    aux_level3_bcd_7segment_decoder_0_and_2 = aux_level3_bcd_7segment_decoder_0_node_18 && aux_level3_bcd_7segment_decoder_0_node_36 && aux_level3_bcd_7segment_decoder_0_node_45 && aux_level3_bcd_7segment_decoder_0_node_58;
    aux_level3_bcd_7segment_decoder_0_and_3 = aux_level3_bcd_7segment_decoder_0_node_23 && aux_level3_bcd_7segment_decoder_0_node_37 && aux_level3_bcd_7segment_decoder_0_node_46 && aux_level3_bcd_7segment_decoder_0_node_59;
    aux_level3_bcd_7segment_decoder_0_and_5 = aux_level3_bcd_7segment_decoder_0_node_24 && aux_level3_bcd_7segment_decoder_0_node_33 && aux_level3_bcd_7segment_decoder_0_node_50 && aux_level3_bcd_7segment_decoder_0_node_61;
    aux_level3_bcd_7segment_decoder_0_node_39 = aux_level3_bcd_7segment_decoder_0_node_38;
    aux_level3_bcd_7segment_decoder_0_node_52 = aux_level3_bcd_7segment_decoder_0_node_51;
    aux_level3_bcd_7segment_decoder_0_node_63 = aux_level3_bcd_7segment_decoder_0_node_62;
    aux_level3_bcd_7segment_decoder_0_node_83 = aux_level3_bcd_7segment_decoder_0_and_0;
    aux_level3_bcd_7segment_decoder_0_node_110 = aux_level3_bcd_7segment_decoder_0_and_6;
    aux_level3_bcd_7segment_decoder_0_node_120 = aux_level3_bcd_7segment_decoder_0_node_119;
    aux_level3_bcd_7segment_decoder_0_node_126 = aux_level3_bcd_7segment_decoder_0_and_9;
    aux_level3_bcd_7segment_decoder_0_and_4 = aux_level3_bcd_7segment_decoder_0_node_19 && aux_level3_bcd_7segment_decoder_0_node_32 && aux_level3_bcd_7segment_decoder_0_node_49 && aux_level3_bcd_7segment_decoder_0_node_60;
    aux_level3_bcd_7segment_decoder_0_and_7 = aux_level3_bcd_7segment_decoder_0_node_25 && aux_level3_bcd_7segment_decoder_0_node_39 && aux_level3_bcd_7segment_decoder_0_node_52 && aux_level3_bcd_7segment_decoder_0_node_63;
    aux_level3_bcd_7segment_decoder_0_node_84 = aux_level3_bcd_7segment_decoder_0_node_83;
    aux_level3_bcd_7segment_decoder_0_node_91 = aux_level3_bcd_7segment_decoder_0_and_2;
    aux_level3_bcd_7segment_decoder_0_node_96 = aux_level3_bcd_7segment_decoder_0_and_3;
    aux_level3_bcd_7segment_decoder_0_node_105 = aux_level3_bcd_7segment_decoder_0_and_5;
    aux_level3_bcd_7segment_decoder_0_node_111 = aux_level3_bcd_7segment_decoder_0_node_110;
    aux_level3_bcd_7segment_decoder_0_node_121 = aux_level3_bcd_7segment_decoder_0_node_120;
    aux_level3_bcd_7segment_decoder_0_node_127 = aux_level3_bcd_7segment_decoder_0_node_126;
    aux_level3_bcd_7segment_decoder_0_and_1 = aux_level3_bcd_7segment_decoder_0_node_22 && aux_level3_bcd_7segment_decoder_0_node_31 && aux_level3_bcd_7segment_decoder_0_node_44 && aux_level3_bcd_7segment_decoder_0_node_57;
    aux_level3_bcd_7segment_decoder_0_node_85 = aux_level3_bcd_7segment_decoder_0_node_84;
    aux_level3_bcd_7segment_decoder_0_node_92 = aux_level3_bcd_7segment_decoder_0_node_91;
    aux_level3_bcd_7segment_decoder_0_node_97 = aux_level3_bcd_7segment_decoder_0_node_96;
    aux_level3_bcd_7segment_decoder_0_node_101 = aux_level3_bcd_7segment_decoder_0_and_4;
    aux_level3_bcd_7segment_decoder_0_node_106 = aux_level3_bcd_7segment_decoder_0_node_105;
    aux_level3_bcd_7segment_decoder_0_node_112 = aux_level3_bcd_7segment_decoder_0_node_111;
    aux_level3_bcd_7segment_decoder_0_node_116 = aux_level3_bcd_7segment_decoder_0_and_7;
    aux_level3_bcd_7segment_decoder_0_node_122 = aux_level3_bcd_7segment_decoder_0_node_121;
    aux_level3_bcd_7segment_decoder_0_node_128 = aux_level3_bcd_7segment_decoder_0_node_127;
    aux_level3_bcd_7segment_decoder_0_node_86 = aux_level3_bcd_7segment_decoder_0_node_85;
    aux_level3_bcd_7segment_decoder_0_node_89 = aux_level3_bcd_7segment_decoder_0_and_1;
    aux_level3_bcd_7segment_decoder_0_node_93 = aux_level3_bcd_7segment_decoder_0_node_92;
    aux_level3_bcd_7segment_decoder_0_node_98 = aux_level3_bcd_7segment_decoder_0_node_97;
    aux_level3_bcd_7segment_decoder_0_node_102 = aux_level3_bcd_7segment_decoder_0_node_101;
    aux_level3_bcd_7segment_decoder_0_node_107 = aux_level3_bcd_7segment_decoder_0_node_106;
    aux_level3_bcd_7segment_decoder_0_node_113 = aux_level3_bcd_7segment_decoder_0_node_112;
    aux_level3_bcd_7segment_decoder_0_node_117 = aux_level3_bcd_7segment_decoder_0_node_116;
    aux_level3_bcd_7segment_decoder_0_node_123 = aux_level3_bcd_7segment_decoder_0_node_122;
    aux_level3_bcd_7segment_decoder_0_node_129 = aux_level3_bcd_7segment_decoder_0_node_128;
    aux_level3_bcd_7segment_decoder_0_node_72 = aux_level3_bcd_7segment_decoder_0_node_85;
    aux_level3_bcd_7segment_decoder_0_node_87 = aux_level3_bcd_7segment_decoder_0_node_86;
    aux_level3_bcd_7segment_decoder_0_node_90 = aux_level3_bcd_7segment_decoder_0_node_89;
    aux_level3_bcd_7segment_decoder_0_node_94 = aux_level3_bcd_7segment_decoder_0_node_93;
    aux_level3_bcd_7segment_decoder_0_node_99 = aux_level3_bcd_7segment_decoder_0_node_98;
    aux_level3_bcd_7segment_decoder_0_node_103 = aux_level3_bcd_7segment_decoder_0_node_102;
    aux_level3_bcd_7segment_decoder_0_node_108 = aux_level3_bcd_7segment_decoder_0_node_107;
    aux_level3_bcd_7segment_decoder_0_node_114 = aux_level3_bcd_7segment_decoder_0_node_113;
    aux_level3_bcd_7segment_decoder_0_node_118 = aux_level3_bcd_7segment_decoder_0_node_117;
    aux_level3_bcd_7segment_decoder_0_node_124 = aux_level3_bcd_7segment_decoder_0_node_123;
    aux_level3_bcd_7segment_decoder_0_node_130 = aux_level3_bcd_7segment_decoder_0_node_129;
    aux_level3_bcd_7segment_decoder_0_or_70 = aux_level3_bcd_7segment_decoder_0_node_128 || aux_level3_bcd_7segment_decoder_0_node_121 || aux_level3_bcd_7segment_decoder_0_node_118 || aux_level3_bcd_7segment_decoder_0_node_111 || aux_level3_bcd_7segment_decoder_0_node_106 || aux_level3_bcd_7segment_decoder_0_node_102 || aux_level3_bcd_7segment_decoder_0_node_98 || aux_level3_bcd_7segment_decoder_0_node_90;
    aux_level3_bcd_7segment_decoder_0_node_73 = aux_level3_bcd_7segment_decoder_0_node_72;
    aux_level3_bcd_7segment_decoder_0_node_88 = aux_level3_bcd_7segment_decoder_0_node_87;
    aux_level3_bcd_7segment_decoder_0_node_95 = aux_level3_bcd_7segment_decoder_0_node_94;
    aux_level3_bcd_7segment_decoder_0_node_100 = aux_level3_bcd_7segment_decoder_0_node_99;
    aux_level3_bcd_7segment_decoder_0_node_104 = aux_level3_bcd_7segment_decoder_0_node_103;
    aux_level3_bcd_7segment_decoder_0_node_109 = aux_level3_bcd_7segment_decoder_0_node_108;
    aux_level3_bcd_7segment_decoder_0_node_115 = aux_level3_bcd_7segment_decoder_0_node_114;
    aux_level3_bcd_7segment_decoder_0_node_125 = aux_level3_bcd_7segment_decoder_0_node_124;
    aux_level3_bcd_7segment_decoder_0_node_131 = aux_level3_bcd_7segment_decoder_0_node_130;
    aux_level3_bcd_7segment_decoder_0_or_66 = aux_level3_bcd_7segment_decoder_0_node_126 || aux_level3_bcd_7segment_decoder_0_node_119 || aux_level3_bcd_7segment_decoder_0_node_116 || aux_level3_bcd_7segment_decoder_0_node_110 || aux_level3_bcd_7segment_decoder_0_node_105 || aux_level3_bcd_7segment_decoder_0_node_96 || aux_level3_bcd_7segment_decoder_0_node_91 || aux_level3_bcd_7segment_decoder_0_node_83;
    aux_level3_bcd_7segment_decoder_0_or_68 = aux_level3_bcd_7segment_decoder_0_node_127 || aux_level3_bcd_7segment_decoder_0_node_120 || aux_level3_bcd_7segment_decoder_0_node_117 || aux_level3_bcd_7segment_decoder_0_node_101 || aux_level3_bcd_7segment_decoder_0_node_97 || aux_level3_bcd_7segment_decoder_0_node_92 || aux_level3_bcd_7segment_decoder_0_node_89 || aux_level3_bcd_7segment_decoder_0_node_84;
    aux_level3_bcd_7segment_decoder_0_or_71 = aux_level3_bcd_7segment_decoder_0_or_70 || aux_level3_bcd_7segment_decoder_0_node_73;
    aux_level3_bcd_7segment_decoder_0_or_75 = aux_level3_bcd_7segment_decoder_0_node_129 || aux_level3_bcd_7segment_decoder_0_node_122 || aux_level3_bcd_7segment_decoder_0_node_112 || aux_level3_bcd_7segment_decoder_0_node_107 || aux_level3_bcd_7segment_decoder_0_node_99 || aux_level3_bcd_7segment_decoder_0_node_93 || aux_level3_bcd_7segment_decoder_0_node_86;
    aux_level3_bcd_7segment_decoder_0_or_77 = aux_level3_bcd_7segment_decoder_0_node_123 || aux_level3_bcd_7segment_decoder_0_node_113 || aux_level3_bcd_7segment_decoder_0_node_94 || aux_level3_bcd_7segment_decoder_0_node_87;
    aux_level3_bcd_7segment_decoder_0_or_79 = aux_level3_bcd_7segment_decoder_0_node_130 || aux_level3_bcd_7segment_decoder_0_node_124 || aux_level3_bcd_7segment_decoder_0_node_114 || aux_level3_bcd_7segment_decoder_0_node_108 || aux_level3_bcd_7segment_decoder_0_node_103 || aux_level3_bcd_7segment_decoder_0_node_88;
    aux_level3_bcd_7segment_decoder_0_or_81 = aux_level3_bcd_7segment_decoder_0_node_131 || aux_level3_bcd_7segment_decoder_0_node_125 || aux_level3_bcd_7segment_decoder_0_node_115 || aux_level3_bcd_7segment_decoder_0_node_109 || aux_level3_bcd_7segment_decoder_0_node_104 || aux_level3_bcd_7segment_decoder_0_node_100 || aux_level3_bcd_7segment_decoder_0_node_95;
    aux_level3_bcd_7segment_decoder_0_node_67 = aux_level3_bcd_7segment_decoder_0_or_66;
    aux_level3_bcd_7segment_decoder_0_node_69 = aux_level3_bcd_7segment_decoder_0_or_68;
    aux_level3_bcd_7segment_decoder_0_node_74 = aux_level3_bcd_7segment_decoder_0_or_71;
    aux_level3_bcd_7segment_decoder_0_node_76 = aux_level3_bcd_7segment_decoder_0_or_75;
    aux_level3_bcd_7segment_decoder_0_node_78 = aux_level3_bcd_7segment_decoder_0_or_77;
    aux_level3_bcd_7segment_decoder_0_node_80 = aux_level3_bcd_7segment_decoder_0_or_79;
    aux_level3_bcd_7segment_decoder_0_node_82 = aux_level3_bcd_7segment_decoder_0_or_81;
    aux_level3_bcd_7segment_decoder_0_segmenta = aux_level3_bcd_7segment_decoder_0_node_67;
    aux_level3_bcd_7segment_decoder_0_segmentb_1 = aux_level3_bcd_7segment_decoder_0_node_69;
    aux_level3_bcd_7segment_decoder_0_segmentc_2 = aux_level3_bcd_7segment_decoder_0_node_74;
    aux_level3_bcd_7segment_decoder_0_segmentd_3 = aux_level3_bcd_7segment_decoder_0_node_76;
    aux_level3_bcd_7segment_decoder_0_segmente_4 = aux_level3_bcd_7segment_decoder_0_node_78;
    aux_level3_bcd_7segment_decoder_0_segmentf_5 = aux_level3_bcd_7segment_decoder_0_node_80;
    aux_level3_bcd_7segment_decoder_0_segmentg_6 = aux_level3_bcd_7segment_decoder_0_node_82;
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
