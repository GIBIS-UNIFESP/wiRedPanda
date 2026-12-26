// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for ZERO (generated from level3_register_1bit.panda)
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

// Module for LEVEL7_FLAG_REGISTER (generated from level7_flag_register.panda)
module level7_flag_register_ic (
    input zeroin,
    input signin,
    input carryin,
    input overflowin,
    input load,
    input reset,
    input clock,
    output zero,
    output sign,
    output carry,
    output overflow
);

// IC instance: ZERO (level3_register_1bit)
wire w_level3_register_1bit_inst_1_q;
wire w_level3_register_1bit_inst_1_q_bar;
// IC instance: SIGN (level3_register_1bit)
wire w_level3_register_1bit_inst_2_q;
wire w_level3_register_1bit_inst_2_q_bar;
// IC instance: CARRY (level3_register_1bit)
wire w_level3_register_1bit_inst_3_q;
wire w_level3_register_1bit_inst_3_q_bar;
// IC instance: OVERFLOW (level3_register_1bit)
wire w_level3_register_1bit_inst_4_q;
wire w_level3_register_1bit_inst_4_q_bar;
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

// Internal logic
level3_register_1bit level3_register_1bit_inst_1 (
    .data(aux_node_6),
    .clock(aux_node_17),
    .writeenable(aux_node_22),
    .reset(aux_node_27),
    .q(w_level3_register_1bit_inst_1_q),
    .q_bar(w_level3_register_1bit_inst_1_q_bar)
);
level3_register_1bit level3_register_1bit_inst_2 (
    .data(aux_node_8),
    .clock(aux_node_16),
    .writeenable(aux_node_21),
    .reset(aux_node_26),
    .q(w_level3_register_1bit_inst_2_q),
    .q_bar(w_level3_register_1bit_inst_2_q_bar)
);
level3_register_1bit level3_register_1bit_inst_3 (
    .data(aux_node_10),
    .clock(aux_node_15),
    .writeenable(aux_node_20),
    .reset(aux_node_25),
    .q(w_level3_register_1bit_inst_3_q),
    .q_bar(w_level3_register_1bit_inst_3_q_bar)
);
level3_register_1bit level3_register_1bit_inst_4 (
    .data(aux_node_12),
    .clock(aux_node_14),
    .writeenable(aux_node_19),
    .reset(aux_node_24),
    .q(w_level3_register_1bit_inst_4_q),
    .q_bar(w_level3_register_1bit_inst_4_q_bar)
);
assign aux_node_5 = zeroin;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = signin;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = carryin;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = overflowin;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = clock;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = load;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = reset;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;

assign zero = w_level3_register_1bit_inst_1_q;
assign sign = w_level3_register_1bit_inst_2_q;
assign carry = w_level3_register_1bit_inst_3_q;
assign overflow = w_level3_register_1bit_inst_4_q;
endmodule

module level7_flag_register (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,
input input_switch7,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL7_FLAG_REGISTER (level7_flag_register_ic)
wire w_level7_flag_register_ic_inst_1_zero;
wire w_level7_flag_register_ic_inst_1_sign;
wire w_level7_flag_register_ic_inst_1_carry;
wire w_level7_flag_register_ic_inst_1_overflow;


// Assigning aux variables. //
level7_flag_register_ic level7_flag_register_ic_inst_1 (
    .zeroin(input_switch1),
    .signin(input_switch2),
    .carryin(input_switch3),
    .overflowin(input_switch4),
    .load(input_switch5),
    .reset(input_switch6),
    .clock(input_switch7),
    .zero(w_level7_flag_register_ic_inst_1_zero),
    .sign(w_level7_flag_register_ic_inst_1_sign),
    .carry(w_level7_flag_register_ic_inst_1_carry),
    .overflow(w_level7_flag_register_ic_inst_1_overflow)
);

// Writing output data. //
assign led1_1 = w_level7_flag_register_ic_inst_1_zero;
assign led2_1 = w_level7_flag_register_ic_inst_1_sign;
assign led3_1 = w_level7_flag_register_ic_inst_1_carry;
assign led4_1 = w_level7_flag_register_ic_inst_1_overflow;
endmodule
