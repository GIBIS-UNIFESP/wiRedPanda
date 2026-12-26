// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for BIT 0 (generated from level3_register_1bit.panda)
module level3_register_1bit (
    input data,
    input clock,
    input writeenable,
    input reset,
    output q,
    output q_bar
);

reg aux_mux_1 = 1'b0;
reg aux_d_flip_flop_2_0_q = 1'b0;
reg aux_d_flip_flop_2_1_q = 1'b1;
wire aux_not_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;

// Internal logic
    //Multiplexer
    always @(*)
    begin
        case({aux_node_4})
            1'd0: aux_mux_1 = aux_node_11;
            1'd1: aux_mux_1 = data;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_6 or negedge aux_node_7)
    begin
        if (~aux_node_7)
        begin
            aux_d_flip_flop_2_0_q <= 1'b0;
            aux_d_flip_flop_2_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_2_0_q <= aux_mux_1;
            aux_d_flip_flop_2_1_q <= ~aux_mux_1;
        end
    end
    //End of D FlipFlop
assign aux_not_3 = ~reset;
assign aux_node_4 = writeenable;
assign aux_node_5 = clock;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_not_3;
assign aux_node_8 = aux_d_flip_flop_2_0_q;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_d_flip_flop_2_1_q;
assign aux_node_13 = aux_node_12;

assign q = aux_node_8;
assign q_bar = aux_node_13;
endmodule

// Module for INSTRUCTION (generated from level6_register_8bit.panda)
module level6_register_8bit (
    input data0,
    input data1,
    input data2,
    input data3,
    input data4,
    input data5,
    input data6,
    input data7,
    input clock,
    input writeenable,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3,
    output q4,
    output q5,
    output q6,
    output q7
);

// IC instance: BIT 0 (level3_register_1bit)
wire w_level3_register_1bit_inst_1_q;
wire w_level3_register_1bit_inst_1_q_bar;
// IC instance: BIT 1 (level3_register_1bit)
wire w_level3_register_1bit_inst_2_q;
wire w_level3_register_1bit_inst_2_q_bar;
// IC instance: BIT 2 (level3_register_1bit)
wire w_level3_register_1bit_inst_3_q;
wire w_level3_register_1bit_inst_3_q_bar;
// IC instance: BIT 3 (level3_register_1bit)
wire w_level3_register_1bit_inst_4_q;
wire w_level3_register_1bit_inst_4_q_bar;
// IC instance: BIT 4 (level3_register_1bit)
wire w_level3_register_1bit_inst_5_q;
wire w_level3_register_1bit_inst_5_q_bar;
// IC instance: BIT 5 (level3_register_1bit)
wire w_level3_register_1bit_inst_6_q;
wire w_level3_register_1bit_inst_6_q_bar;
// IC instance: BIT 6 (level3_register_1bit)
wire w_level3_register_1bit_inst_7_q;
wire w_level3_register_1bit_inst_7_q_bar;
// IC instance: BIT 7 (level3_register_1bit)
wire w_level3_register_1bit_inst_8_q;
wire w_level3_register_1bit_inst_8_q_bar;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_node_33;
wire aux_node_34;
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
wire aux_node_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;

// Internal logic
level3_register_1bit level3_register_1bit_inst_1 (
    .data(aux_node_10),
    .clock(aux_node_33),
    .writeenable(aux_node_42),
    .reset(aux_node_51),
    .q(w_level3_register_1bit_inst_1_q),
    .q_bar(w_level3_register_1bit_inst_1_q_bar)
);
level3_register_1bit level3_register_1bit_inst_2 (
    .data(aux_node_12),
    .clock(aux_node_32),
    .writeenable(aux_node_41),
    .reset(aux_node_50),
    .q(w_level3_register_1bit_inst_2_q),
    .q_bar(w_level3_register_1bit_inst_2_q_bar)
);
level3_register_1bit level3_register_1bit_inst_3 (
    .data(aux_node_14),
    .clock(aux_node_31),
    .writeenable(aux_node_40),
    .reset(aux_node_49),
    .q(w_level3_register_1bit_inst_3_q),
    .q_bar(w_level3_register_1bit_inst_3_q_bar)
);
level3_register_1bit level3_register_1bit_inst_4 (
    .data(aux_node_16),
    .clock(aux_node_30),
    .writeenable(aux_node_39),
    .reset(aux_node_48),
    .q(w_level3_register_1bit_inst_4_q),
    .q_bar(w_level3_register_1bit_inst_4_q_bar)
);
level3_register_1bit level3_register_1bit_inst_5 (
    .data(aux_node_18),
    .clock(aux_node_29),
    .writeenable(aux_node_38),
    .reset(aux_node_47),
    .q(w_level3_register_1bit_inst_5_q),
    .q_bar(w_level3_register_1bit_inst_5_q_bar)
);
level3_register_1bit level3_register_1bit_inst_6 (
    .data(aux_node_20),
    .clock(aux_node_28),
    .writeenable(aux_node_37),
    .reset(aux_node_46),
    .q(w_level3_register_1bit_inst_6_q),
    .q_bar(w_level3_register_1bit_inst_6_q_bar)
);
level3_register_1bit level3_register_1bit_inst_7 (
    .data(aux_node_22),
    .clock(aux_node_27),
    .writeenable(aux_node_36),
    .reset(aux_node_45),
    .q(w_level3_register_1bit_inst_7_q),
    .q_bar(w_level3_register_1bit_inst_7_q_bar)
);
level3_register_1bit level3_register_1bit_inst_8 (
    .data(aux_node_24),
    .clock(aux_node_26),
    .writeenable(aux_node_35),
    .reset(aux_node_44),
    .q(w_level3_register_1bit_inst_8_q),
    .q_bar(w_level3_register_1bit_inst_8_q_bar)
);
assign aux_node_9 = data0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = data1;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = data2;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = data3;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = data4;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = data5;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = data6;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = data7;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = clock;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = writeenable;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = reset;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;

assign q0 = w_level3_register_1bit_inst_1_q;
assign q1 = w_level3_register_1bit_inst_2_q;
assign q2 = w_level3_register_1bit_inst_3_q;
assign q3 = w_level3_register_1bit_inst_4_q;
assign q4 = w_level3_register_1bit_inst_5_q;
assign q5 = w_level3_register_1bit_inst_6_q;
assign q6 = w_level3_register_1bit_inst_7_q;
assign q7 = w_level3_register_1bit_inst_8_q;
endmodule

// Module for LEVEL7_INSTRUCTION_REGISTER_8BIT (generated from level7_instruction_register_8bit.panda)
module level7_instruction_register_8bit_ic (
    input data0,
    input data1,
    input data2,
    input data3,
    input data4,
    input data5,
    input data6,
    input data7,
    input clock,
    input load,
    input reset,
    output instruction0,
    output instruction1,
    output instruction2,
    output instruction3,
    output instruction4,
    output instruction5,
    output instruction6,
    output instruction7,
    output opcode0,
    output opcode1,
    output opcode2,
    output opcode3,
    output opcode4,
    output registeraddr0,
    output registeraddr1,
    output registeraddr2
);

// IC instance: INSTRUCTION (level6_register_8bit)
wire w_level6_register_8bit_inst_1_q0;
wire w_level6_register_8bit_inst_1_q1;
wire w_level6_register_8bit_inst_1_q2;
wire w_level6_register_8bit_inst_1_q3;
wire w_level6_register_8bit_inst_1_q4;
wire w_level6_register_8bit_inst_1_q5;
wire w_level6_register_8bit_inst_1_q6;
wire w_level6_register_8bit_inst_1_q7;
wire aux_node_2;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_node_33;
wire aux_node_34;
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
wire aux_node_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_node_47;

// Internal logic
level6_register_8bit level6_register_8bit_inst_1 (
    .data0(aux_node_3),
    .data1(aux_node_5),
    .data2(aux_node_7),
    .data3(aux_node_9),
    .data4(aux_node_11),
    .data5(aux_node_13),
    .data6(aux_node_15),
    .data7(aux_node_17),
    .clock(aux_node_19),
    .writeenable(aux_node_21),
    .reset(aux_node_23),
    .q0(w_level6_register_8bit_inst_1_q0),
    .q1(w_level6_register_8bit_inst_1_q1),
    .q2(w_level6_register_8bit_inst_1_q2),
    .q3(w_level6_register_8bit_inst_1_q3),
    .q4(w_level6_register_8bit_inst_1_q4),
    .q5(w_level6_register_8bit_inst_1_q5),
    .q6(w_level6_register_8bit_inst_1_q6),
    .q7(w_level6_register_8bit_inst_1_q7)
);
assign aux_node_2 = data0;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = data1;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = data2;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = data3;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = data4;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = data5;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = data6;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = data7;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = clock;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = load;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = reset;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = w_level6_register_8bit_inst_1_q0;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_24;
assign aux_node_27 = w_level6_register_8bit_inst_1_q1;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_27;
assign aux_node_30 = w_level6_register_8bit_inst_1_q2;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_30;
assign aux_node_33 = w_level6_register_8bit_inst_1_q3;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_33;
assign aux_node_36 = w_level6_register_8bit_inst_1_q4;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_36;
assign aux_node_39 = w_level6_register_8bit_inst_1_q5;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_39;
assign aux_node_42 = w_level6_register_8bit_inst_1_q6;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_42;
assign aux_node_45 = w_level6_register_8bit_inst_1_q7;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_45;

assign instruction0 = aux_node_25;
assign instruction1 = aux_node_28;
assign instruction2 = aux_node_31;
assign instruction3 = aux_node_34;
assign instruction4 = aux_node_37;
assign instruction5 = aux_node_40;
assign instruction6 = aux_node_43;
assign instruction7 = aux_node_46;
assign opcode0 = aux_node_35;
assign opcode1 = aux_node_38;
assign opcode2 = aux_node_41;
assign opcode3 = aux_node_44;
assign opcode4 = aux_node_47;
assign registeraddr0 = aux_node_26;
assign registeraddr1 = aux_node_29;
assign registeraddr2 = aux_node_32;
endmodule

module level7_instruction_register_8bit (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,
input input_switch7,
input input_switch8,
input input_switch9,
input input_switch10,
input input_switch11,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1,
output led6_1,
output led7_1,
output led8_1,
output led9_1,
output led10_1,
output led11_1,
output led12_1,
output led13_1,
output led14_1,
output led15_1,
output led16_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL7_INSTRUCTION_REGISTER_8BIT (level7_instruction_register_8bit_ic)
wire w_level7_instruction_register_8bit_ic_inst_1_instruction0;
wire w_level7_instruction_register_8bit_ic_inst_1_instruction1;
wire w_level7_instruction_register_8bit_ic_inst_1_instruction2;
wire w_level7_instruction_register_8bit_ic_inst_1_instruction3;
wire w_level7_instruction_register_8bit_ic_inst_1_instruction4;
wire w_level7_instruction_register_8bit_ic_inst_1_instruction5;
wire w_level7_instruction_register_8bit_ic_inst_1_instruction6;
wire w_level7_instruction_register_8bit_ic_inst_1_instruction7;
wire w_level7_instruction_register_8bit_ic_inst_1_opcode0;
wire w_level7_instruction_register_8bit_ic_inst_1_opcode1;
wire w_level7_instruction_register_8bit_ic_inst_1_opcode2;
wire w_level7_instruction_register_8bit_ic_inst_1_opcode3;
wire w_level7_instruction_register_8bit_ic_inst_1_opcode4;
wire w_level7_instruction_register_8bit_ic_inst_1_registeraddr0;
wire w_level7_instruction_register_8bit_ic_inst_1_registeraddr1;
wire w_level7_instruction_register_8bit_ic_inst_1_registeraddr2;


// Assigning aux variables. //
level7_instruction_register_8bit_ic level7_instruction_register_8bit_ic_inst_1 (
    .data0(input_switch1),
    .data1(input_switch2),
    .data2(input_switch3),
    .data3(input_switch4),
    .data4(input_switch5),
    .data5(input_switch6),
    .data6(input_switch7),
    .data7(input_switch8),
    .clock(input_switch9),
    .load(input_switch10),
    .reset(input_switch11),
    .instruction0(w_level7_instruction_register_8bit_ic_inst_1_instruction0),
    .instruction1(w_level7_instruction_register_8bit_ic_inst_1_instruction1),
    .instruction2(w_level7_instruction_register_8bit_ic_inst_1_instruction2),
    .instruction3(w_level7_instruction_register_8bit_ic_inst_1_instruction3),
    .instruction4(w_level7_instruction_register_8bit_ic_inst_1_instruction4),
    .instruction5(w_level7_instruction_register_8bit_ic_inst_1_instruction5),
    .instruction6(w_level7_instruction_register_8bit_ic_inst_1_instruction6),
    .instruction7(w_level7_instruction_register_8bit_ic_inst_1_instruction7),
    .opcode0(w_level7_instruction_register_8bit_ic_inst_1_opcode0),
    .opcode1(w_level7_instruction_register_8bit_ic_inst_1_opcode1),
    .opcode2(w_level7_instruction_register_8bit_ic_inst_1_opcode2),
    .opcode3(w_level7_instruction_register_8bit_ic_inst_1_opcode3),
    .opcode4(w_level7_instruction_register_8bit_ic_inst_1_opcode4),
    .registeraddr0(w_level7_instruction_register_8bit_ic_inst_1_registeraddr0),
    .registeraddr1(w_level7_instruction_register_8bit_ic_inst_1_registeraddr1),
    .registeraddr2(w_level7_instruction_register_8bit_ic_inst_1_registeraddr2)
);

// Writing output data. //
assign led1_1 = w_level7_instruction_register_8bit_ic_inst_1_instruction0;
assign led2_1 = w_level7_instruction_register_8bit_ic_inst_1_instruction1;
assign led3_1 = w_level7_instruction_register_8bit_ic_inst_1_instruction2;
assign led4_1 = w_level7_instruction_register_8bit_ic_inst_1_instruction3;
assign led5_1 = w_level7_instruction_register_8bit_ic_inst_1_instruction4;
assign led6_1 = w_level7_instruction_register_8bit_ic_inst_1_instruction5;
assign led7_1 = w_level7_instruction_register_8bit_ic_inst_1_instruction6;
assign led8_1 = w_level7_instruction_register_8bit_ic_inst_1_instruction7;
assign led9_1 = w_level7_instruction_register_8bit_ic_inst_1_opcode0;
assign led10_1 = w_level7_instruction_register_8bit_ic_inst_1_opcode1;
assign led11_1 = w_level7_instruction_register_8bit_ic_inst_1_opcode2;
assign led12_1 = w_level7_instruction_register_8bit_ic_inst_1_opcode3;
assign led13_1 = w_level7_instruction_register_8bit_ic_inst_1_opcode4;
assign led14_1 = w_level7_instruction_register_8bit_ic_inst_1_registeraddr0;
assign led15_1 = w_level7_instruction_register_8bit_ic_inst_1_registeraddr1;
assign led16_1 = w_level7_instruction_register_8bit_ic_inst_1_registeraddr2;
endmodule
