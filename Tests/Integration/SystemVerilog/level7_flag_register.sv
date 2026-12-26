// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for ZeroReg (generated from level3_register_1bit.panda)
module level3_register_1bit (
    input data,
    input clock,
    input writeenable,
    input reset,
    output q,
    output q_bar
);

reg aux_mux_1 = 1'b0;
wire aux_not_2;
reg aux_d_flip_flop_4_0_q = 1'b0;
reg aux_d_flip_flop_4_1_q = 1'b1;

// Internal logic
    //Multiplexer
    always @(*)
    begin
        case({writeenable})
            1'd0: aux_mux_1 = aux_d_flip_flop_4_0_q;
            1'd1: aux_mux_1 = data;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_not_2 = ~reset;
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_4_0_q <= 1'b0;
            aux_d_flip_flop_4_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_4_0_q <= aux_mux_1;
            aux_d_flip_flop_4_1_q <= ~aux_mux_1;
        end
    end
    //End of D FlipFlop

assign q = aux_d_flip_flop_4_0_q;
assign q_bar = aux_d_flip_flop_4_1_q;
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

// IC instance: ZeroReg (level3_register_1bit)
wire w_level3_register_1bit_inst_1_q;
wire w_level3_register_1bit_inst_1_q_bar;
// IC instance: SignReg (level3_register_1bit)
wire w_level3_register_1bit_inst_2_q;
wire w_level3_register_1bit_inst_2_q_bar;
// IC instance: CarryReg (level3_register_1bit)
wire w_level3_register_1bit_inst_3_q;
wire w_level3_register_1bit_inst_3_q_bar;
// IC instance: OverflowReg (level3_register_1bit)
wire w_level3_register_1bit_inst_4_q;
wire w_level3_register_1bit_inst_4_q_bar;

// Internal logic
level3_register_1bit level3_register_1bit_inst_1 (
    .data(zeroin),
    .clock(clock),
    .writeenable(load),
    .reset(reset),
    .q(w_level3_register_1bit_inst_1_q),
    .q_bar(w_level3_register_1bit_inst_1_q_bar)
);
level3_register_1bit level3_register_1bit_inst_2 (
    .data(signin),
    .clock(clock),
    .writeenable(load),
    .reset(reset),
    .q(w_level3_register_1bit_inst_2_q),
    .q_bar(w_level3_register_1bit_inst_2_q_bar)
);
level3_register_1bit level3_register_1bit_inst_3 (
    .data(carryin),
    .clock(clock),
    .writeenable(load),
    .reset(reset),
    .q(w_level3_register_1bit_inst_3_q),
    .q_bar(w_level3_register_1bit_inst_3_q_bar)
);
level3_register_1bit level3_register_1bit_inst_4 (
    .data(overflowin),
    .clock(clock),
    .writeenable(load),
    .reset(reset),
    .q(w_level3_register_1bit_inst_4_q),
    .q_bar(w_level3_register_1bit_inst_4_q_bar)
);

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
