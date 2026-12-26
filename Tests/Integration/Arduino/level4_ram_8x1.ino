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
// IC: WHICH WORD
bool aux_level4_ram_8x1_0_which_word_7_out0 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_out1_1 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_out2_2 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_out3_3 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_out4_4 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_out5_5 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_out6_6 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_out7_7 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_0 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_1 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_2 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_3 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_and_4 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_and_5 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_and_6 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_and_7 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_and_8 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_and_9 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_and_10 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_and_11 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_12 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_not_13 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_14 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_15 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_16 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_17 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_18 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_19 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_20 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_21 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_22 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_not_23 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_24 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_25 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_26 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_27 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_28 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_29 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_30 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_31 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_32 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_not_33 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_34 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_35 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_36 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_37 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_38 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_39 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_40 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_41 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_42 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_43 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_44 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_45 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_46 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_47 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_48 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_49 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_50 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_51 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_52 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_53 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_54 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_55 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_56 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_57 = LOW;
bool aux_level4_ram_8x1_0_which_word_7_node_58 = LOW;
bool aux_ic_input_level4_ram_8x1_0_which_word_7_0 = LOW;
bool aux_ic_input_level4_ram_8x1_0_which_word_7_1 = LOW;
bool aux_ic_input_level4_ram_8x1_0_which_word_7_2 = LOW;
bool aux_ic_input_level4_ram_8x1_0_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level4_ram_8x1_0_node_8 = LOW;
bool aux_level4_ram_8x1_0_node_9 = LOW;
bool aux_level4_ram_8x1_0_node_10 = LOW;
bool aux_level4_ram_8x1_0_node_11 = LOW;
bool aux_level4_ram_8x1_0_node_12 = LOW;
bool aux_level4_ram_8x1_0_node_13 = LOW;
bool aux_level4_ram_8x1_0_node_14 = LOW;
bool aux_level4_ram_8x1_0_node_15 = LOW;
// IC: READ
bool aux_level4_ram_8x1_0_read_16_out = LOW;
bool aux_level4_ram_8x1_0_read_16_node_0 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_1 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_2 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_3 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_4 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_5 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_6 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_7 = LOW;
bool aux_level4_ram_8x1_0_read_16_mux_8 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_9 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_10 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_11 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_12 = LOW;
bool aux_level4_ram_8x1_0_read_16_and_13 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_14 = LOW;
bool aux_level4_ram_8x1_0_read_16_node_15 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_0 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_1 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_2 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_3 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_4 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_5 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_6 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_7 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_8 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_9 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_10 = LOW;
bool aux_ic_input_level4_ram_8x1_0_read_16_11 = LOW;
// End IC: READ
bool aux_level4_ram_8x1_0_mux_17 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_18_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_18_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_18_0_q_last = LOW;
bool aux_level4_ram_8x1_0_node_19 = LOW;
bool aux_level4_ram_8x1_0_node_20 = LOW;
bool aux_level4_ram_8x1_0_node_21 = LOW;
bool aux_level4_ram_8x1_0_node_22 = LOW;
bool aux_level4_ram_8x1_0_node_23 = LOW;
bool aux_level4_ram_8x1_0_node_24 = LOW;
bool aux_level4_ram_8x1_0_node_25 = LOW;
bool aux_level4_ram_8x1_0_node_26 = LOW;
bool aux_level4_ram_8x1_0_node_27 = LOW;
bool aux_level4_ram_8x1_0_mux_28 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_29_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_29_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_29_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_29_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_29_0_q_last = LOW;
bool aux_level4_ram_8x1_0_node_30 = LOW;
bool aux_level4_ram_8x1_0_node_31 = LOW;
bool aux_level4_ram_8x1_0_node_32 = LOW;
bool aux_level4_ram_8x1_0_node_33 = LOW;
bool aux_level4_ram_8x1_0_node_34 = LOW;
bool aux_level4_ram_8x1_0_node_35 = LOW;
bool aux_level4_ram_8x1_0_node_36 = LOW;
bool aux_level4_ram_8x1_0_node_37 = LOW;
bool aux_level4_ram_8x1_0_node_38 = LOW;
bool aux_level4_ram_8x1_0_mux_39 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_40_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_40_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_40_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_40_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_40_0_q_last = LOW;
bool aux_level4_ram_8x1_0_node_41 = LOW;
bool aux_level4_ram_8x1_0_node_42 = LOW;
bool aux_level4_ram_8x1_0_node_43 = LOW;
bool aux_level4_ram_8x1_0_node_44 = LOW;
bool aux_level4_ram_8x1_0_node_45 = LOW;
bool aux_level4_ram_8x1_0_node_46 = LOW;
bool aux_level4_ram_8x1_0_node_47 = LOW;
bool aux_level4_ram_8x1_0_node_48 = LOW;
bool aux_level4_ram_8x1_0_node_49 = LOW;
bool aux_level4_ram_8x1_0_mux_50 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_51_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_51_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_51_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_51_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_51_0_q_last = LOW;
bool aux_level4_ram_8x1_0_node_52 = LOW;
bool aux_level4_ram_8x1_0_node_53 = LOW;
bool aux_level4_ram_8x1_0_node_54 = LOW;
bool aux_level4_ram_8x1_0_node_55 = LOW;
bool aux_level4_ram_8x1_0_node_56 = LOW;
bool aux_level4_ram_8x1_0_node_57 = LOW;
bool aux_level4_ram_8x1_0_node_58 = LOW;
bool aux_level4_ram_8x1_0_node_59 = LOW;
bool aux_level4_ram_8x1_0_node_60 = LOW;
bool aux_level4_ram_8x1_0_mux_61 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_62_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_62_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_62_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_62_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_62_0_q_last = LOW;
bool aux_level4_ram_8x1_0_node_63 = LOW;
bool aux_level4_ram_8x1_0_node_64 = LOW;
bool aux_level4_ram_8x1_0_node_65 = LOW;
bool aux_level4_ram_8x1_0_node_66 = LOW;
bool aux_level4_ram_8x1_0_node_67 = LOW;
bool aux_level4_ram_8x1_0_node_68 = LOW;
bool aux_level4_ram_8x1_0_node_69 = LOW;
bool aux_level4_ram_8x1_0_node_70 = LOW;
bool aux_level4_ram_8x1_0_node_71 = LOW;
bool aux_level4_ram_8x1_0_mux_72 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_73_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_73_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_73_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_73_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_73_0_q_last = LOW;
bool aux_level4_ram_8x1_0_node_74 = LOW;
bool aux_level4_ram_8x1_0_node_75 = LOW;
bool aux_level4_ram_8x1_0_node_76 = LOW;
bool aux_level4_ram_8x1_0_node_77 = LOW;
bool aux_level4_ram_8x1_0_node_78 = LOW;
bool aux_level4_ram_8x1_0_node_79 = LOW;
bool aux_level4_ram_8x1_0_node_80 = LOW;
bool aux_level4_ram_8x1_0_node_81 = LOW;
bool aux_level4_ram_8x1_0_node_82 = LOW;
bool aux_level4_ram_8x1_0_mux_83 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_84_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_84_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_84_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_84_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_84_0_q_last = LOW;
bool aux_level4_ram_8x1_0_node_85 = LOW;
bool aux_level4_ram_8x1_0_node_86 = LOW;
bool aux_level4_ram_8x1_0_node_87 = LOW;
bool aux_level4_ram_8x1_0_node_88 = LOW;
bool aux_level4_ram_8x1_0_node_89 = LOW;
bool aux_level4_ram_8x1_0_node_90 = LOW;
bool aux_level4_ram_8x1_0_node_91 = LOW;
bool aux_level4_ram_8x1_0_node_92 = LOW;
bool aux_level4_ram_8x1_0_node_93 = LOW;
bool aux_level4_ram_8x1_0_mux_94 = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_95_0_q = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_95_0_q_next = LOW;
bool aux_level4_ram_8x1_0_d_flip_flop_95_1_q = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_95_1_q_next = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level4_ram_8x1_0_d_flip_flop_95_0_q_last = LOW;
bool aux_level4_ram_8x1_0_node_96 = LOW;
bool aux_level4_ram_8x1_0_node_97 = LOW;
bool aux_level4_ram_8x1_0_node_98 = LOW;
bool aux_level4_ram_8x1_0_node_99 = LOW;
bool aux_level4_ram_8x1_0_node_100 = LOW;
bool aux_level4_ram_8x1_0_node_101 = LOW;
bool aux_level4_ram_8x1_0_node_102 = LOW;
bool aux_level4_ram_8x1_0_node_103 = LOW;
bool aux_level4_ram_8x1_0_node_104 = LOW;
bool aux_level4_ram_8x1_0_node_105 = LOW;
bool aux_level4_ram_8x1_0_node_106 = LOW;
bool aux_level4_ram_8x1_0_node_107 = LOW;
bool aux_level4_ram_8x1_0_node_108 = LOW;
bool aux_level4_ram_8x1_0_node_109 = LOW;
bool aux_level4_ram_8x1_0_node_110 = LOW;
bool aux_level4_ram_8x1_0_node_111 = LOW;
bool aux_level4_ram_8x1_0_node_112 = LOW;
bool aux_level4_ram_8x1_0_node_113 = LOW;
bool aux_level4_ram_8x1_0_node_114 = LOW;
bool aux_level4_ram_8x1_0_node_115 = LOW;
bool aux_level4_ram_8x1_0_node_116 = LOW;
bool aux_level4_ram_8x1_0_node_117 = LOW;
bool aux_level4_ram_8x1_0_node_118 = LOW;
bool aux_level4_ram_8x1_0_node_119 = LOW;
bool aux_level4_ram_8x1_0_node_120 = LOW;
bool aux_level4_ram_8x1_0_node_121 = LOW;
bool aux_level4_ram_8x1_0_node_122 = LOW;
bool aux_level4_ram_8x1_0_not_123 = LOW;
bool aux_level4_ram_8x1_0_node_124 = LOW;
bool aux_level4_ram_8x1_0_node_125 = LOW;
bool aux_level4_ram_8x1_0_node_126 = LOW;
bool aux_level4_ram_8x1_0_node_127 = LOW;
bool aux_level4_ram_8x1_0_node_128 = LOW;
bool aux_level4_ram_8x1_0_node_129 = LOW;
bool aux_level4_ram_8x1_0_node_130 = LOW;
bool aux_level4_ram_8x1_0_node_131 = LOW;
bool aux_level4_ram_8x1_0_node_132 = LOW;
bool aux_level4_ram_8x1_0_node_133 = LOW;
bool aux_level4_ram_8x1_0_node_134 = LOW;
bool aux_level4_ram_8x1_0_node_135 = LOW;
bool aux_level4_ram_8x1_0_node_136 = LOW;
bool aux_level4_ram_8x1_0_node_137 = LOW;
bool aux_level4_ram_8x1_0_node_138 = LOW;
bool aux_level4_ram_8x1_0_node_139 = LOW;
bool aux_level4_ram_8x1_0_node_140 = LOW;
bool aux_level4_ram_8x1_0_node_141 = LOW;
bool aux_level4_ram_8x1_0_node_142 = LOW;
bool aux_level4_ram_8x1_0_node_143 = LOW;
bool aux_level4_ram_8x1_0_node_144 = LOW;
bool aux_level4_ram_8x1_0_node_145 = LOW;
bool aux_level4_ram_8x1_0_node_146 = LOW;
bool aux_level4_ram_8x1_0_node_147 = LOW;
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
    aux_level4_ram_8x1_0_node_6 = aux_ic_input_level4_ram_8x1_0_6;
    aux_level4_ram_8x1_0_node_3 = aux_ic_input_level4_ram_8x1_0_3;
    aux_level4_ram_8x1_0_node_5 = aux_ic_input_level4_ram_8x1_0_5;
    aux_level4_ram_8x1_0_node_0 = aux_ic_input_level4_ram_8x1_0_0;
    aux_level4_ram_8x1_0_node_1 = aux_ic_input_level4_ram_8x1_0_1;
    aux_level4_ram_8x1_0_node_2 = aux_ic_input_level4_ram_8x1_0_2;
    aux_level4_ram_8x1_0_node_4 = aux_ic_input_level4_ram_8x1_0_4;
    aux_level4_ram_8x1_0_not_123 = !aux_level4_ram_8x1_0_node_6;
    aux_level4_ram_8x1_0_node_105 = aux_level4_ram_8x1_0_node_3;
    aux_level4_ram_8x1_0_node_124 = aux_level4_ram_8x1_0_not_123;
    aux_level4_ram_8x1_0_node_106 = aux_level4_ram_8x1_0_node_105;
    aux_level4_ram_8x1_0_node_114 = aux_level4_ram_8x1_0_node_5;
    aux_level4_ram_8x1_0_node_125 = aux_level4_ram_8x1_0_node_124;
    aux_level4_ram_8x1_0_node_107 = aux_level4_ram_8x1_0_node_106;
    aux_level4_ram_8x1_0_node_115 = aux_level4_ram_8x1_0_node_114;
    aux_level4_ram_8x1_0_node_127 = aux_level4_ram_8x1_0_node_125;
    aux_level4_ram_8x1_0_node_8 = aux_level4_ram_8x1_0_node_0;
    aux_level4_ram_8x1_0_node_10 = aux_level4_ram_8x1_0_node_1;
    aux_level4_ram_8x1_0_node_12 = aux_level4_ram_8x1_0_node_2;
    aux_level4_ram_8x1_0_node_14 = aux_level4_ram_8x1_0_node_4;
    aux_level4_ram_8x1_0_node_108 = aux_level4_ram_8x1_0_node_107;
    aux_level4_ram_8x1_0_node_116 = aux_level4_ram_8x1_0_node_115;
    aux_level4_ram_8x1_0_node_129 = aux_level4_ram_8x1_0_node_127;
    aux_level4_ram_8x1_0_node_9 = aux_level4_ram_8x1_0_node_8;
    aux_level4_ram_8x1_0_node_11 = aux_level4_ram_8x1_0_node_10;
    aux_level4_ram_8x1_0_node_13 = aux_level4_ram_8x1_0_node_12;
    aux_level4_ram_8x1_0_node_15 = aux_level4_ram_8x1_0_node_14;
    aux_level4_ram_8x1_0_node_109 = aux_level4_ram_8x1_0_node_108;
    aux_level4_ram_8x1_0_node_117 = aux_level4_ram_8x1_0_node_116;
    aux_level4_ram_8x1_0_node_131 = aux_level4_ram_8x1_0_node_129;
    // IC: WHICH WORD
    aux_ic_input_level4_ram_8x1_0_which_word_7_0 = aux_level4_ram_8x1_0_node_9;
    aux_ic_input_level4_ram_8x1_0_which_word_7_1 = aux_level4_ram_8x1_0_node_11;
    aux_ic_input_level4_ram_8x1_0_which_word_7_2 = aux_level4_ram_8x1_0_node_13;
    aux_ic_input_level4_ram_8x1_0_which_word_7_3 = aux_level4_ram_8x1_0_node_15;
    aux_level4_ram_8x1_0_which_word_7_node_3 = aux_ic_input_level4_ram_8x1_0_which_word_7_3;
    aux_level4_ram_8x1_0_which_word_7_node_0 = aux_ic_input_level4_ram_8x1_0_which_word_7_0;
    aux_level4_ram_8x1_0_which_word_7_node_1 = aux_ic_input_level4_ram_8x1_0_which_word_7_1;
    aux_level4_ram_8x1_0_which_word_7_node_2 = aux_ic_input_level4_ram_8x1_0_which_word_7_2;
    aux_level4_ram_8x1_0_which_word_7_node_42 = aux_level4_ram_8x1_0_which_word_7_node_3;
    aux_level4_ram_8x1_0_which_word_7_node_43 = aux_level4_ram_8x1_0_which_word_7_node_42;
    aux_level4_ram_8x1_0_which_word_7_node_44 = aux_level4_ram_8x1_0_which_word_7_node_43;
    aux_level4_ram_8x1_0_which_word_7_node_12 = aux_level4_ram_8x1_0_which_word_7_node_0;
    aux_level4_ram_8x1_0_which_word_7_node_22 = aux_level4_ram_8x1_0_which_word_7_node_1;
    aux_level4_ram_8x1_0_which_word_7_node_32 = aux_level4_ram_8x1_0_which_word_7_node_2;
    aux_level4_ram_8x1_0_which_word_7_node_45 = aux_level4_ram_8x1_0_which_word_7_node_44;
    aux_level4_ram_8x1_0_which_word_7_not_13 = !aux_level4_ram_8x1_0_which_word_7_node_12;
    aux_level4_ram_8x1_0_which_word_7_not_23 = !aux_level4_ram_8x1_0_which_word_7_node_22;
    aux_level4_ram_8x1_0_which_word_7_not_33 = !aux_level4_ram_8x1_0_which_word_7_node_32;
    aux_level4_ram_8x1_0_which_word_7_node_46 = aux_level4_ram_8x1_0_which_word_7_node_45;
    aux_level4_ram_8x1_0_which_word_7_node_14 = aux_level4_ram_8x1_0_which_word_7_not_13;
    aux_level4_ram_8x1_0_which_word_7_node_18 = aux_level4_ram_8x1_0_which_word_7_node_12;
    aux_level4_ram_8x1_0_which_word_7_node_24 = aux_level4_ram_8x1_0_which_word_7_not_23;
    aux_level4_ram_8x1_0_which_word_7_node_28 = aux_level4_ram_8x1_0_which_word_7_node_22;
    aux_level4_ram_8x1_0_which_word_7_node_34 = aux_level4_ram_8x1_0_which_word_7_not_33;
    aux_level4_ram_8x1_0_which_word_7_node_38 = aux_level4_ram_8x1_0_which_word_7_node_32;
    aux_level4_ram_8x1_0_which_word_7_node_47 = aux_level4_ram_8x1_0_which_word_7_node_46;
    aux_level4_ram_8x1_0_which_word_7_node_15 = aux_level4_ram_8x1_0_which_word_7_node_14;
    aux_level4_ram_8x1_0_which_word_7_node_19 = aux_level4_ram_8x1_0_which_word_7_node_18;
    aux_level4_ram_8x1_0_which_word_7_node_25 = aux_level4_ram_8x1_0_which_word_7_node_24;
    aux_level4_ram_8x1_0_which_word_7_node_29 = aux_level4_ram_8x1_0_which_word_7_node_28;
    aux_level4_ram_8x1_0_which_word_7_node_35 = aux_level4_ram_8x1_0_which_word_7_node_34;
    aux_level4_ram_8x1_0_which_word_7_node_39 = aux_level4_ram_8x1_0_which_word_7_node_38;
    aux_level4_ram_8x1_0_which_word_7_node_48 = aux_level4_ram_8x1_0_which_word_7_node_47;
    aux_level4_ram_8x1_0_which_word_7_node_16 = aux_level4_ram_8x1_0_which_word_7_node_15;
    aux_level4_ram_8x1_0_which_word_7_node_20 = aux_level4_ram_8x1_0_which_word_7_node_19;
    aux_level4_ram_8x1_0_which_word_7_node_26 = aux_level4_ram_8x1_0_which_word_7_node_25;
    aux_level4_ram_8x1_0_which_word_7_node_30 = aux_level4_ram_8x1_0_which_word_7_node_29;
    aux_level4_ram_8x1_0_which_word_7_node_36 = aux_level4_ram_8x1_0_which_word_7_node_35;
    aux_level4_ram_8x1_0_which_word_7_node_40 = aux_level4_ram_8x1_0_which_word_7_node_39;
    aux_level4_ram_8x1_0_which_word_7_node_49 = aux_level4_ram_8x1_0_which_word_7_node_48;
    aux_level4_ram_8x1_0_which_word_7_node_17 = aux_level4_ram_8x1_0_which_word_7_node_16;
    aux_level4_ram_8x1_0_which_word_7_node_21 = aux_level4_ram_8x1_0_which_word_7_node_20;
    aux_level4_ram_8x1_0_which_word_7_node_27 = aux_level4_ram_8x1_0_which_word_7_node_26;
    aux_level4_ram_8x1_0_which_word_7_node_31 = aux_level4_ram_8x1_0_which_word_7_node_30;
    aux_level4_ram_8x1_0_which_word_7_node_37 = aux_level4_ram_8x1_0_which_word_7_node_36;
    aux_level4_ram_8x1_0_which_word_7_node_41 = aux_level4_ram_8x1_0_which_word_7_node_40;
    aux_level4_ram_8x1_0_which_word_7_node_50 = aux_level4_ram_8x1_0_which_word_7_node_49;
    aux_level4_ram_8x1_0_which_word_7_and_4 = aux_level4_ram_8x1_0_which_word_7_node_14 && aux_level4_ram_8x1_0_which_word_7_node_24 && aux_level4_ram_8x1_0_which_word_7_node_34 && aux_level4_ram_8x1_0_which_word_7_node_43;
    aux_level4_ram_8x1_0_which_word_7_and_5 = aux_level4_ram_8x1_0_which_word_7_node_18 && aux_level4_ram_8x1_0_which_word_7_node_25 && aux_level4_ram_8x1_0_which_word_7_node_35 && aux_level4_ram_8x1_0_which_word_7_node_44;
    aux_level4_ram_8x1_0_which_word_7_and_6 = aux_level4_ram_8x1_0_which_word_7_node_15 && aux_level4_ram_8x1_0_which_word_7_node_28 && aux_level4_ram_8x1_0_which_word_7_node_36 && aux_level4_ram_8x1_0_which_word_7_node_45;
    aux_level4_ram_8x1_0_which_word_7_and_7 = aux_level4_ram_8x1_0_which_word_7_node_19 && aux_level4_ram_8x1_0_which_word_7_node_29 && aux_level4_ram_8x1_0_which_word_7_node_37 && aux_level4_ram_8x1_0_which_word_7_node_46;
    aux_level4_ram_8x1_0_which_word_7_and_8 = aux_level4_ram_8x1_0_which_word_7_node_16 && aux_level4_ram_8x1_0_which_word_7_node_26 && aux_level4_ram_8x1_0_which_word_7_node_38 && aux_level4_ram_8x1_0_which_word_7_node_47;
    aux_level4_ram_8x1_0_which_word_7_and_9 = aux_level4_ram_8x1_0_which_word_7_node_20 && aux_level4_ram_8x1_0_which_word_7_node_27 && aux_level4_ram_8x1_0_which_word_7_node_39 && aux_level4_ram_8x1_0_which_word_7_node_48;
    aux_level4_ram_8x1_0_which_word_7_and_10 = aux_level4_ram_8x1_0_which_word_7_node_17 && aux_level4_ram_8x1_0_which_word_7_node_30 && aux_level4_ram_8x1_0_which_word_7_node_40 && aux_level4_ram_8x1_0_which_word_7_node_49;
    aux_level4_ram_8x1_0_which_word_7_and_11 = aux_level4_ram_8x1_0_which_word_7_node_21 && aux_level4_ram_8x1_0_which_word_7_node_31 && aux_level4_ram_8x1_0_which_word_7_node_41 && aux_level4_ram_8x1_0_which_word_7_node_50;
    aux_level4_ram_8x1_0_which_word_7_node_51 = aux_level4_ram_8x1_0_which_word_7_and_4;
    aux_level4_ram_8x1_0_which_word_7_node_52 = aux_level4_ram_8x1_0_which_word_7_and_5;
    aux_level4_ram_8x1_0_which_word_7_node_53 = aux_level4_ram_8x1_0_which_word_7_and_6;
    aux_level4_ram_8x1_0_which_word_7_node_54 = aux_level4_ram_8x1_0_which_word_7_and_7;
    aux_level4_ram_8x1_0_which_word_7_node_55 = aux_level4_ram_8x1_0_which_word_7_and_8;
    aux_level4_ram_8x1_0_which_word_7_node_56 = aux_level4_ram_8x1_0_which_word_7_and_9;
    aux_level4_ram_8x1_0_which_word_7_node_57 = aux_level4_ram_8x1_0_which_word_7_and_10;
    aux_level4_ram_8x1_0_which_word_7_node_58 = aux_level4_ram_8x1_0_which_word_7_and_11;
    aux_level4_ram_8x1_0_which_word_7_out0 = aux_level4_ram_8x1_0_which_word_7_node_51;
    aux_level4_ram_8x1_0_which_word_7_out1_1 = aux_level4_ram_8x1_0_which_word_7_node_52;
    aux_level4_ram_8x1_0_which_word_7_out2_2 = aux_level4_ram_8x1_0_which_word_7_node_53;
    aux_level4_ram_8x1_0_which_word_7_out3_3 = aux_level4_ram_8x1_0_which_word_7_node_54;
    aux_level4_ram_8x1_0_which_word_7_out4_4 = aux_level4_ram_8x1_0_which_word_7_node_55;
    aux_level4_ram_8x1_0_which_word_7_out5_5 = aux_level4_ram_8x1_0_which_word_7_node_56;
    aux_level4_ram_8x1_0_which_word_7_out6_6 = aux_level4_ram_8x1_0_which_word_7_node_57;
    aux_level4_ram_8x1_0_which_word_7_out7_7 = aux_level4_ram_8x1_0_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level4_ram_8x1_0_node_110 = aux_level4_ram_8x1_0_node_109;
    aux_level4_ram_8x1_0_node_118 = aux_level4_ram_8x1_0_node_117;
    aux_level4_ram_8x1_0_node_133 = aux_level4_ram_8x1_0_node_131;
    aux_level4_ram_8x1_0_node_19 = aux_level4_ram_8x1_0_which_word_7_out0;
    aux_level4_ram_8x1_0_node_30 = aux_level4_ram_8x1_0_which_word_7_out1_1;
    aux_level4_ram_8x1_0_node_41 = aux_level4_ram_8x1_0_which_word_7_out2_2;
    aux_level4_ram_8x1_0_node_52 = aux_level4_ram_8x1_0_which_word_7_out3_3;
    aux_level4_ram_8x1_0_node_63 = aux_level4_ram_8x1_0_which_word_7_out4_4;
    aux_level4_ram_8x1_0_node_74 = aux_level4_ram_8x1_0_which_word_7_out5_5;
    aux_level4_ram_8x1_0_node_85 = aux_level4_ram_8x1_0_which_word_7_out6_6;
    aux_level4_ram_8x1_0_node_96 = aux_level4_ram_8x1_0_which_word_7_out7_7;
    aux_level4_ram_8x1_0_node_111 = aux_level4_ram_8x1_0_node_110;
    aux_level4_ram_8x1_0_node_119 = aux_level4_ram_8x1_0_node_118;
    aux_level4_ram_8x1_0_node_135 = aux_level4_ram_8x1_0_node_133;
    aux_level4_ram_8x1_0_node_20 = aux_level4_ram_8x1_0_node_19;
    aux_level4_ram_8x1_0_node_31 = aux_level4_ram_8x1_0_node_30;
    aux_level4_ram_8x1_0_node_42 = aux_level4_ram_8x1_0_node_41;
    aux_level4_ram_8x1_0_node_53 = aux_level4_ram_8x1_0_node_52;
    aux_level4_ram_8x1_0_node_64 = aux_level4_ram_8x1_0_node_63;
    aux_level4_ram_8x1_0_node_75 = aux_level4_ram_8x1_0_node_74;
    aux_level4_ram_8x1_0_node_86 = aux_level4_ram_8x1_0_node_85;
    aux_level4_ram_8x1_0_node_97 = aux_level4_ram_8x1_0_node_96;
    aux_level4_ram_8x1_0_node_112 = aux_level4_ram_8x1_0_node_111;
    aux_level4_ram_8x1_0_node_120 = aux_level4_ram_8x1_0_node_119;
    aux_level4_ram_8x1_0_node_137 = aux_level4_ram_8x1_0_node_135;
    aux_level4_ram_8x1_0_node_21 = aux_level4_ram_8x1_0_node_20;
    aux_level4_ram_8x1_0_node_32 = aux_level4_ram_8x1_0_node_31;
    aux_level4_ram_8x1_0_node_43 = aux_level4_ram_8x1_0_node_42;
    aux_level4_ram_8x1_0_node_54 = aux_level4_ram_8x1_0_node_53;
    aux_level4_ram_8x1_0_node_65 = aux_level4_ram_8x1_0_node_64;
    aux_level4_ram_8x1_0_node_76 = aux_level4_ram_8x1_0_node_75;
    aux_level4_ram_8x1_0_node_87 = aux_level4_ram_8x1_0_node_86;
    aux_level4_ram_8x1_0_node_98 = aux_level4_ram_8x1_0_node_97;
    aux_level4_ram_8x1_0_node_113 = aux_level4_ram_8x1_0_node_112;
    aux_level4_ram_8x1_0_node_121 = aux_level4_ram_8x1_0_node_120;
    aux_level4_ram_8x1_0_node_139 = aux_level4_ram_8x1_0_node_137;
    //Multiplexer
    if ((aux_level4_ram_8x1_0_node_21) == 0) {
        aux_level4_ram_8x1_0_mux_17 = aux_level4_ram_8x1_0_node_25;
    } else if ((aux_level4_ram_8x1_0_node_21) == 1) {
        aux_level4_ram_8x1_0_mux_17 = aux_level4_ram_8x1_0_node_113;
    } else {
        aux_level4_ram_8x1_0_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_node_32) == 0) {
        aux_level4_ram_8x1_0_mux_28 = aux_level4_ram_8x1_0_node_36;
    } else if ((aux_level4_ram_8x1_0_node_32) == 1) {
        aux_level4_ram_8x1_0_mux_28 = aux_level4_ram_8x1_0_node_112;
    } else {
        aux_level4_ram_8x1_0_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_node_43) == 0) {
        aux_level4_ram_8x1_0_mux_39 = aux_level4_ram_8x1_0_node_47;
    } else if ((aux_level4_ram_8x1_0_node_43) == 1) {
        aux_level4_ram_8x1_0_mux_39 = aux_level4_ram_8x1_0_node_111;
    } else {
        aux_level4_ram_8x1_0_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_node_54) == 0) {
        aux_level4_ram_8x1_0_mux_50 = aux_level4_ram_8x1_0_node_58;
    } else if ((aux_level4_ram_8x1_0_node_54) == 1) {
        aux_level4_ram_8x1_0_mux_50 = aux_level4_ram_8x1_0_node_110;
    } else {
        aux_level4_ram_8x1_0_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_node_65) == 0) {
        aux_level4_ram_8x1_0_mux_61 = aux_level4_ram_8x1_0_node_69;
    } else if ((aux_level4_ram_8x1_0_node_65) == 1) {
        aux_level4_ram_8x1_0_mux_61 = aux_level4_ram_8x1_0_node_109;
    } else {
        aux_level4_ram_8x1_0_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_node_76) == 0) {
        aux_level4_ram_8x1_0_mux_72 = aux_level4_ram_8x1_0_node_80;
    } else if ((aux_level4_ram_8x1_0_node_76) == 1) {
        aux_level4_ram_8x1_0_mux_72 = aux_level4_ram_8x1_0_node_108;
    } else {
        aux_level4_ram_8x1_0_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_node_87) == 0) {
        aux_level4_ram_8x1_0_mux_83 = aux_level4_ram_8x1_0_node_91;
    } else if ((aux_level4_ram_8x1_0_node_87) == 1) {
        aux_level4_ram_8x1_0_mux_83 = aux_level4_ram_8x1_0_node_107;
    } else {
        aux_level4_ram_8x1_0_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level4_ram_8x1_0_node_98) == 0) {
        aux_level4_ram_8x1_0_mux_94 = aux_level4_ram_8x1_0_node_102;
    } else if ((aux_level4_ram_8x1_0_node_98) == 1) {
        aux_level4_ram_8x1_0_mux_94 = aux_level4_ram_8x1_0_node_106;
    } else {
        aux_level4_ram_8x1_0_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level4_ram_8x1_0_node_122 = aux_level4_ram_8x1_0_node_121;
    aux_level4_ram_8x1_0_node_126 = aux_level4_ram_8x1_0_node_125;
    aux_level4_ram_8x1_0_node_128 = aux_level4_ram_8x1_0_node_127;
    aux_level4_ram_8x1_0_node_130 = aux_level4_ram_8x1_0_node_129;
    aux_level4_ram_8x1_0_node_132 = aux_level4_ram_8x1_0_node_131;
    aux_level4_ram_8x1_0_node_134 = aux_level4_ram_8x1_0_node_133;
    aux_level4_ram_8x1_0_node_136 = aux_level4_ram_8x1_0_node_135;
    aux_level4_ram_8x1_0_node_138 = aux_level4_ram_8x1_0_node_137;
    aux_level4_ram_8x1_0_node_140 = aux_level4_ram_8x1_0_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_18_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_18_1_q;
    if (aux_level4_ram_8x1_0_node_122 && !aux_level4_ram_8x1_0_d_flip_flop_18_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_18_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_node_140) { 
        aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next = !aux_level4_ram_8x1_0_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_29_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_29_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_29_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_29_1_q;
    if (aux_level4_ram_8x1_0_node_121 && !aux_level4_ram_8x1_0_d_flip_flop_29_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_29_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_29_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_29_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_node_138) { 
        aux_level4_ram_8x1_0_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_29_1_q_next = !aux_level4_ram_8x1_0_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_40_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_40_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_40_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_40_1_q;
    if (aux_level4_ram_8x1_0_node_120 && !aux_level4_ram_8x1_0_d_flip_flop_40_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_40_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_40_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_40_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_node_136) { 
        aux_level4_ram_8x1_0_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_40_1_q_next = !aux_level4_ram_8x1_0_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_51_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_51_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_51_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_51_1_q;
    if (aux_level4_ram_8x1_0_node_119 && !aux_level4_ram_8x1_0_d_flip_flop_51_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_51_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_51_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_51_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_node_134) { 
        aux_level4_ram_8x1_0_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_51_1_q_next = !aux_level4_ram_8x1_0_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_62_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_62_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_62_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_62_1_q;
    if (aux_level4_ram_8x1_0_node_118 && !aux_level4_ram_8x1_0_d_flip_flop_62_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_62_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_62_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_62_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_node_132) { 
        aux_level4_ram_8x1_0_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_62_1_q_next = !aux_level4_ram_8x1_0_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_73_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_73_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_73_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_73_1_q;
    if (aux_level4_ram_8x1_0_node_117 && !aux_level4_ram_8x1_0_d_flip_flop_73_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_73_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_73_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_73_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_node_130) { 
        aux_level4_ram_8x1_0_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_73_1_q_next = !aux_level4_ram_8x1_0_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_84_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_84_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_84_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_84_1_q;
    if (aux_level4_ram_8x1_0_node_116 && !aux_level4_ram_8x1_0_d_flip_flop_84_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_84_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_84_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_84_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_node_128) { 
        aux_level4_ram_8x1_0_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_84_1_q_next = !aux_level4_ram_8x1_0_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level4_ram_8x1_0_d_flip_flop_95_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_95_0_q;
    aux_level4_ram_8x1_0_d_flip_flop_95_1_q_next = aux_level4_ram_8x1_0_d_flip_flop_95_1_q;
    if (aux_level4_ram_8x1_0_node_115 && !aux_level4_ram_8x1_0_d_flip_flop_95_0_q_inclk) { 
        aux_level4_ram_8x1_0_d_flip_flop_95_0_q_next = aux_level4_ram_8x1_0_d_flip_flop_95_0_q_last;
        aux_level4_ram_8x1_0_d_flip_flop_95_1_q_next = !aux_level4_ram_8x1_0_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level4_ram_8x1_0_node_126) { 
        aux_level4_ram_8x1_0_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level4_ram_8x1_0_d_flip_flop_95_1_q_next = !aux_level4_ram_8x1_0_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level4_ram_8x1_0_node_22 = aux_level4_ram_8x1_0_d_flip_flop_18_0_q;
    aux_level4_ram_8x1_0_node_33 = aux_level4_ram_8x1_0_d_flip_flop_29_0_q;
    aux_level4_ram_8x1_0_node_44 = aux_level4_ram_8x1_0_d_flip_flop_40_0_q;
    aux_level4_ram_8x1_0_node_55 = aux_level4_ram_8x1_0_d_flip_flop_51_0_q;
    aux_level4_ram_8x1_0_node_66 = aux_level4_ram_8x1_0_d_flip_flop_62_0_q;
    aux_level4_ram_8x1_0_node_77 = aux_level4_ram_8x1_0_d_flip_flop_73_0_q;
    aux_level4_ram_8x1_0_node_88 = aux_level4_ram_8x1_0_d_flip_flop_84_0_q;
    aux_level4_ram_8x1_0_node_99 = aux_level4_ram_8x1_0_d_flip_flop_95_0_q;
    aux_level4_ram_8x1_0_node_26 = aux_level4_ram_8x1_0_node_22;
    aux_level4_ram_8x1_0_node_37 = aux_level4_ram_8x1_0_node_33;
    aux_level4_ram_8x1_0_node_48 = aux_level4_ram_8x1_0_node_44;
    aux_level4_ram_8x1_0_node_59 = aux_level4_ram_8x1_0_node_55;
    aux_level4_ram_8x1_0_node_70 = aux_level4_ram_8x1_0_node_66;
    aux_level4_ram_8x1_0_node_81 = aux_level4_ram_8x1_0_node_77;
    aux_level4_ram_8x1_0_node_92 = aux_level4_ram_8x1_0_node_88;
    aux_level4_ram_8x1_0_node_103 = aux_level4_ram_8x1_0_node_99;
    aux_level4_ram_8x1_0_node_141 = aux_level4_ram_8x1_0_node_8;
    aux_level4_ram_8x1_0_node_143 = aux_level4_ram_8x1_0_node_10;
    aux_level4_ram_8x1_0_node_145 = aux_level4_ram_8x1_0_node_12;
    aux_level4_ram_8x1_0_node_23 = aux_level4_ram_8x1_0_node_22;
    aux_level4_ram_8x1_0_node_27 = aux_level4_ram_8x1_0_node_26;
    aux_level4_ram_8x1_0_node_34 = aux_level4_ram_8x1_0_node_33;
    aux_level4_ram_8x1_0_node_38 = aux_level4_ram_8x1_0_node_37;
    aux_level4_ram_8x1_0_node_45 = aux_level4_ram_8x1_0_node_44;
    aux_level4_ram_8x1_0_node_49 = aux_level4_ram_8x1_0_node_48;
    aux_level4_ram_8x1_0_node_56 = aux_level4_ram_8x1_0_node_55;
    aux_level4_ram_8x1_0_node_60 = aux_level4_ram_8x1_0_node_59;
    aux_level4_ram_8x1_0_node_67 = aux_level4_ram_8x1_0_node_66;
    aux_level4_ram_8x1_0_node_71 = aux_level4_ram_8x1_0_node_70;
    aux_level4_ram_8x1_0_node_78 = aux_level4_ram_8x1_0_node_77;
    aux_level4_ram_8x1_0_node_82 = aux_level4_ram_8x1_0_node_81;
    aux_level4_ram_8x1_0_node_89 = aux_level4_ram_8x1_0_node_88;
    aux_level4_ram_8x1_0_node_93 = aux_level4_ram_8x1_0_node_92;
    aux_level4_ram_8x1_0_node_100 = aux_level4_ram_8x1_0_node_99;
    aux_level4_ram_8x1_0_node_104 = aux_level4_ram_8x1_0_node_103;
    aux_level4_ram_8x1_0_node_142 = aux_level4_ram_8x1_0_node_141;
    aux_level4_ram_8x1_0_node_144 = aux_level4_ram_8x1_0_node_143;
    aux_level4_ram_8x1_0_node_146 = aux_level4_ram_8x1_0_node_145;
    // IC: READ
    aux_ic_input_level4_ram_8x1_0_read_16_0 = aux_level4_ram_8x1_0_node_27;
    aux_ic_input_level4_ram_8x1_0_read_16_1 = aux_level4_ram_8x1_0_node_38;
    aux_ic_input_level4_ram_8x1_0_read_16_2 = aux_level4_ram_8x1_0_node_49;
    aux_ic_input_level4_ram_8x1_0_read_16_3 = aux_level4_ram_8x1_0_node_60;
    aux_ic_input_level4_ram_8x1_0_read_16_4 = aux_level4_ram_8x1_0_node_71;
    aux_ic_input_level4_ram_8x1_0_read_16_5 = aux_level4_ram_8x1_0_node_82;
    aux_ic_input_level4_ram_8x1_0_read_16_6 = aux_level4_ram_8x1_0_node_93;
    aux_ic_input_level4_ram_8x1_0_read_16_7 = aux_level4_ram_8x1_0_node_104;
    aux_ic_input_level4_ram_8x1_0_read_16_8 = aux_level4_ram_8x1_0_node_142;
    aux_ic_input_level4_ram_8x1_0_read_16_9 = aux_level4_ram_8x1_0_node_144;
    aux_ic_input_level4_ram_8x1_0_read_16_10 = aux_level4_ram_8x1_0_node_146;
    aux_ic_input_level4_ram_8x1_0_read_16_11 = HIGH;
    aux_level4_ram_8x1_0_read_16_node_0 = aux_ic_input_level4_ram_8x1_0_read_16_0;
    aux_level4_ram_8x1_0_read_16_node_1 = aux_ic_input_level4_ram_8x1_0_read_16_1;
    aux_level4_ram_8x1_0_read_16_node_2 = aux_ic_input_level4_ram_8x1_0_read_16_2;
    aux_level4_ram_8x1_0_read_16_node_3 = aux_ic_input_level4_ram_8x1_0_read_16_3;
    aux_level4_ram_8x1_0_read_16_node_4 = aux_ic_input_level4_ram_8x1_0_read_16_4;
    aux_level4_ram_8x1_0_read_16_node_5 = aux_ic_input_level4_ram_8x1_0_read_16_5;
    aux_level4_ram_8x1_0_read_16_node_6 = aux_ic_input_level4_ram_8x1_0_read_16_6;
    aux_level4_ram_8x1_0_read_16_node_7 = aux_ic_input_level4_ram_8x1_0_read_16_7;
    aux_level4_ram_8x1_0_read_16_node_9 = aux_ic_input_level4_ram_8x1_0_read_16_8;
    aux_level4_ram_8x1_0_read_16_node_10 = aux_ic_input_level4_ram_8x1_0_read_16_9;
    aux_level4_ram_8x1_0_read_16_node_11 = aux_ic_input_level4_ram_8x1_0_read_16_10;
    aux_level4_ram_8x1_0_read_16_node_12 = aux_ic_input_level4_ram_8x1_0_read_16_11;
    //Multiplexer
    if ((aux_level4_ram_8x1_0_read_16_node_9 + (aux_level4_ram_8x1_0_read_16_node_10 + (aux_level4_ram_8x1_0_read_16_node_11 << 1) << 1)) == 0) {
        aux_level4_ram_8x1_0_read_16_mux_8 = aux_level4_ram_8x1_0_read_16_node_0;
    } else if ((aux_level4_ram_8x1_0_read_16_node_9 + (aux_level4_ram_8x1_0_read_16_node_10 + (aux_level4_ram_8x1_0_read_16_node_11 << 1) << 1)) == 1) {
        aux_level4_ram_8x1_0_read_16_mux_8 = aux_level4_ram_8x1_0_read_16_node_1;
    } else if ((aux_level4_ram_8x1_0_read_16_node_9 + (aux_level4_ram_8x1_0_read_16_node_10 + (aux_level4_ram_8x1_0_read_16_node_11 << 1) << 1)) == 2) {
        aux_level4_ram_8x1_0_read_16_mux_8 = aux_level4_ram_8x1_0_read_16_node_2;
    } else if ((aux_level4_ram_8x1_0_read_16_node_9 + (aux_level4_ram_8x1_0_read_16_node_10 + (aux_level4_ram_8x1_0_read_16_node_11 << 1) << 1)) == 3) {
        aux_level4_ram_8x1_0_read_16_mux_8 = aux_level4_ram_8x1_0_read_16_node_3;
    } else if ((aux_level4_ram_8x1_0_read_16_node_9 + (aux_level4_ram_8x1_0_read_16_node_10 + (aux_level4_ram_8x1_0_read_16_node_11 << 1) << 1)) == 4) {
        aux_level4_ram_8x1_0_read_16_mux_8 = aux_level4_ram_8x1_0_read_16_node_4;
    } else if ((aux_level4_ram_8x1_0_read_16_node_9 + (aux_level4_ram_8x1_0_read_16_node_10 + (aux_level4_ram_8x1_0_read_16_node_11 << 1) << 1)) == 5) {
        aux_level4_ram_8x1_0_read_16_mux_8 = aux_level4_ram_8x1_0_read_16_node_5;
    } else if ((aux_level4_ram_8x1_0_read_16_node_9 + (aux_level4_ram_8x1_0_read_16_node_10 + (aux_level4_ram_8x1_0_read_16_node_11 << 1) << 1)) == 6) {
        aux_level4_ram_8x1_0_read_16_mux_8 = aux_level4_ram_8x1_0_read_16_node_6;
    } else if ((aux_level4_ram_8x1_0_read_16_node_9 + (aux_level4_ram_8x1_0_read_16_node_10 + (aux_level4_ram_8x1_0_read_16_node_11 << 1) << 1)) == 7) {
        aux_level4_ram_8x1_0_read_16_mux_8 = aux_level4_ram_8x1_0_read_16_node_7;
    } else {
        aux_level4_ram_8x1_0_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level4_ram_8x1_0_read_16_node_14 = aux_level4_ram_8x1_0_read_16_node_12;
    aux_level4_ram_8x1_0_read_16_and_13 = aux_level4_ram_8x1_0_read_16_mux_8 && aux_level4_ram_8x1_0_read_16_node_14;
    aux_level4_ram_8x1_0_read_16_node_15 = aux_level4_ram_8x1_0_read_16_and_13;
    aux_level4_ram_8x1_0_read_16_out = aux_level4_ram_8x1_0_read_16_node_15;
    // End IC: READ
    aux_level4_ram_8x1_0_node_24 = aux_level4_ram_8x1_0_node_23;
    aux_level4_ram_8x1_0_node_35 = aux_level4_ram_8x1_0_node_34;
    aux_level4_ram_8x1_0_node_46 = aux_level4_ram_8x1_0_node_45;
    aux_level4_ram_8x1_0_node_57 = aux_level4_ram_8x1_0_node_56;
    aux_level4_ram_8x1_0_node_68 = aux_level4_ram_8x1_0_node_67;
    aux_level4_ram_8x1_0_node_79 = aux_level4_ram_8x1_0_node_78;
    aux_level4_ram_8x1_0_node_90 = aux_level4_ram_8x1_0_node_89;
    aux_level4_ram_8x1_0_node_101 = aux_level4_ram_8x1_0_node_100;
    aux_level4_ram_8x1_0_node_25 = aux_level4_ram_8x1_0_node_24;
    aux_level4_ram_8x1_0_node_36 = aux_level4_ram_8x1_0_node_35;
    aux_level4_ram_8x1_0_node_47 = aux_level4_ram_8x1_0_node_46;
    aux_level4_ram_8x1_0_node_58 = aux_level4_ram_8x1_0_node_57;
    aux_level4_ram_8x1_0_node_69 = aux_level4_ram_8x1_0_node_68;
    aux_level4_ram_8x1_0_node_80 = aux_level4_ram_8x1_0_node_79;
    aux_level4_ram_8x1_0_node_91 = aux_level4_ram_8x1_0_node_90;
    aux_level4_ram_8x1_0_node_102 = aux_level4_ram_8x1_0_node_101;
    aux_level4_ram_8x1_0_node_147 = aux_level4_ram_8x1_0_read_16_out;
    aux_level4_ram_8x1_0_dataout = aux_level4_ram_8x1_0_node_147;
    // End IC: LEVEL4_RAM_8X1
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level4_ram_8x1_0_d_flip_flop_18_0_q_inclk = aux_level4_ram_8x1_0_node_122;
    aux_level4_ram_8x1_0_d_flip_flop_18_0_q_last = aux_level4_ram_8x1_0_mux_17;
    aux_level4_ram_8x1_0_d_flip_flop_29_0_q_inclk = aux_level4_ram_8x1_0_node_121;
    aux_level4_ram_8x1_0_d_flip_flop_29_0_q_last = aux_level4_ram_8x1_0_mux_28;
    aux_level4_ram_8x1_0_d_flip_flop_40_0_q_inclk = aux_level4_ram_8x1_0_node_120;
    aux_level4_ram_8x1_0_d_flip_flop_40_0_q_last = aux_level4_ram_8x1_0_mux_39;
    aux_level4_ram_8x1_0_d_flip_flop_51_0_q_inclk = aux_level4_ram_8x1_0_node_119;
    aux_level4_ram_8x1_0_d_flip_flop_51_0_q_last = aux_level4_ram_8x1_0_mux_50;
    aux_level4_ram_8x1_0_d_flip_flop_62_0_q_inclk = aux_level4_ram_8x1_0_node_118;
    aux_level4_ram_8x1_0_d_flip_flop_62_0_q_last = aux_level4_ram_8x1_0_mux_61;
    aux_level4_ram_8x1_0_d_flip_flop_73_0_q_inclk = aux_level4_ram_8x1_0_node_117;
    aux_level4_ram_8x1_0_d_flip_flop_73_0_q_last = aux_level4_ram_8x1_0_mux_72;
    aux_level4_ram_8x1_0_d_flip_flop_84_0_q_inclk = aux_level4_ram_8x1_0_node_116;
    aux_level4_ram_8x1_0_d_flip_flop_84_0_q_last = aux_level4_ram_8x1_0_mux_83;
    aux_level4_ram_8x1_0_d_flip_flop_95_0_q_inclk = aux_level4_ram_8x1_0_node_115;
    aux_level4_ram_8x1_0_d_flip_flop_95_0_q_last = aux_level4_ram_8x1_0_mux_94;
    // All outputs at once. //
    aux_level4_ram_8x1_0_d_flip_flop_18_0_q = aux_level4_ram_8x1_0_d_flip_flop_18_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_18_1_q = aux_level4_ram_8x1_0_d_flip_flop_18_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_29_0_q = aux_level4_ram_8x1_0_d_flip_flop_29_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_29_1_q = aux_level4_ram_8x1_0_d_flip_flop_29_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_40_0_q = aux_level4_ram_8x1_0_d_flip_flop_40_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_40_1_q = aux_level4_ram_8x1_0_d_flip_flop_40_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_51_0_q = aux_level4_ram_8x1_0_d_flip_flop_51_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_51_1_q = aux_level4_ram_8x1_0_d_flip_flop_51_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_62_0_q = aux_level4_ram_8x1_0_d_flip_flop_62_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_62_1_q = aux_level4_ram_8x1_0_d_flip_flop_62_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_73_0_q = aux_level4_ram_8x1_0_d_flip_flop_73_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_73_1_q = aux_level4_ram_8x1_0_d_flip_flop_73_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_84_0_q = aux_level4_ram_8x1_0_d_flip_flop_84_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_84_1_q = aux_level4_ram_8x1_0_d_flip_flop_84_1_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_95_0_q = aux_level4_ram_8x1_0_d_flip_flop_95_0_q_next;
    aux_level4_ram_8x1_0_d_flip_flop_95_1_q = aux_level4_ram_8x1_0_d_flip_flop_95_1_q_next;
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
