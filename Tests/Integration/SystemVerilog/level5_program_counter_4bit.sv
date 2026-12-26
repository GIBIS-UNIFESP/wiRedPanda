// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for FA0 (generated from level2_full_adder_1bit.panda)
module level2_full_adder_1bit (
    input a,
    input b,
    input carryin,
    output sum,
    output carryout
);

wire aux_xor_1;
wire aux_and_2;
wire aux_xor_3;
wire aux_and_4;
wire aux_or_5;

// Internal logic
assign aux_xor_1 = (a ^ b);
assign aux_and_2 = (a & b);
assign aux_xor_3 = (aux_xor_1 ^ carryin);
assign aux_and_4 = (aux_xor_1 & carryin);
assign aux_or_5 = (aux_and_2 | aux_and_4);

assign sum = aux_xor_3;
assign carryout = aux_or_5;
endmodule

// Module for Mux0 (generated from level2_mux_2to1.panda)
module level2_mux_2to1 (
    input data0,
    input data1,
    input sel0,
    input enable,
    output out
);

reg aux_mux_1 = 1'b0;
wire aux_and_2;

// Internal logic
    //Multiplexer
    always @(*)
    begin
        case({sel0})
            1'd0: aux_mux_1 = data0;
            1'd1: aux_mux_1 = data1;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_and_2 = (aux_mux_1 & enable);

assign out = aux_and_2;
endmodule

// Module for LoadMux (generated from level4_bus_mux_4bit.panda)
module level4_bus_mux_4bit (
    input in00,
    input in01,
    input in02,
    input in03,
    input in10,
    input in11,
    input in12,
    input in13,
    input sel,
    output out0,
    output out1,
    output out2,
    output out3
);

// IC instance: Mux0 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_1_out;
// IC instance: Mux1 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_2_out;
// IC instance: Mux2 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_3_out;
// IC instance: Mux3 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_4_out;

// Internal logic
level2_mux_2to1 level2_mux_2to1_inst_1 (
    .data0(in00),
    .data1(in10),
    .sel0(sel),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_1_out)
);
level2_mux_2to1 level2_mux_2to1_inst_2 (
    .data0(in01),
    .data1(in11),
    .sel0(sel),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_2_out)
);
level2_mux_2to1 level2_mux_2to1_inst_3 (
    .data0(in02),
    .data1(in12),
    .sel0(sel),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_3_out)
);
level2_mux_2to1 level2_mux_2to1_inst_4 (
    .data0(in03),
    .data1(in13),
    .sel0(sel),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_4_out)
);

assign out0 = w_level2_mux_2to1_inst_1_out;
assign out1 = w_level2_mux_2to1_inst_2_out;
assign out2 = w_level2_mux_2to1_inst_3_out;
assign out3 = w_level2_mux_2to1_inst_4_out;
endmodule

// Module for Register (generated from level4_register_4bit.panda)
module level4_register_4bit (
    input data0,
    input data1,
    input data2,
    input data3,
    input clock,
    input writeenable,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3
);

// IC instance: WriteMux (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
wire aux_not_2;
reg aux_d_flip_flop_3_0_q = 1'b0;
reg aux_d_flip_flop_3_1_q = 1'b1;
reg aux_d_flip_flop_4_0_q = 1'b0;
reg aux_d_flip_flop_4_1_q = 1'b1;
reg aux_d_flip_flop_5_0_q = 1'b0;
reg aux_d_flip_flop_5_1_q = 1'b1;
reg aux_d_flip_flop_6_0_q = 1'b0;
reg aux_d_flip_flop_6_1_q = 1'b1;

// Internal logic
level4_bus_mux_4bit level4_bus_mux_4bit_inst_1 (
    .in00(aux_d_flip_flop_3_0_q),
    .in01(aux_d_flip_flop_4_0_q),
    .in02(aux_d_flip_flop_5_0_q),
    .in03(aux_d_flip_flop_6_0_q),
    .in10(data0),
    .in11(data1),
    .in12(data2),
    .in13(data3),
    .sel(writeenable),
    .out0(w_level4_bus_mux_4bit_inst_1_out0),
    .out1(w_level4_bus_mux_4bit_inst_1_out1),
    .out2(w_level4_bus_mux_4bit_inst_1_out2),
    .out3(w_level4_bus_mux_4bit_inst_1_out3)
);
assign aux_not_2 = ~reset;
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_3_0_q <= 1'b0;
            aux_d_flip_flop_3_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_3_0_q <= w_level4_bus_mux_4bit_inst_1_out0;
            aux_d_flip_flop_3_1_q <= ~w_level4_bus_mux_4bit_inst_1_out0;
        end
    end
    //End of D FlipFlop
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
            aux_d_flip_flop_4_0_q <= w_level4_bus_mux_4bit_inst_1_out1;
            aux_d_flip_flop_4_1_q <= ~w_level4_bus_mux_4bit_inst_1_out1;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_5_0_q <= 1'b0;
            aux_d_flip_flop_5_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_5_0_q <= w_level4_bus_mux_4bit_inst_1_out2;
            aux_d_flip_flop_5_1_q <= ~w_level4_bus_mux_4bit_inst_1_out2;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_6_0_q <= 1'b0;
            aux_d_flip_flop_6_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_6_0_q <= w_level4_bus_mux_4bit_inst_1_out3;
            aux_d_flip_flop_6_1_q <= ~w_level4_bus_mux_4bit_inst_1_out3;
        end
    end
    //End of D FlipFlop

assign q0 = aux_d_flip_flop_3_0_q;
assign q1 = aux_d_flip_flop_4_0_q;
assign q2 = aux_d_flip_flop_5_0_q;
assign q3 = aux_d_flip_flop_6_0_q;
endmodule

// Module for PlusOne (generated from level4_ripple_adder_4bit.panda)
module level4_ripple_adder_4bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    input carryin,
    output sum0,
    output sum1,
    output sum2,
    output sum3,
    output carryout
);

// IC instance: FA0 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_1_sum;
wire w_level2_full_adder_1bit_inst_1_carryout;
// IC instance: FA1 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_2_sum;
wire w_level2_full_adder_1bit_inst_2_carryout;
// IC instance: FA2 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_3_sum;
wire w_level2_full_adder_1bit_inst_3_carryout;
// IC instance: FA3 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_4_sum;
wire w_level2_full_adder_1bit_inst_4_carryout;

// Internal logic
level2_full_adder_1bit level2_full_adder_1bit_inst_1 (
    .a(a0),
    .b(b0),
    .carryin(carryin),
    .sum(w_level2_full_adder_1bit_inst_1_sum),
    .carryout(w_level2_full_adder_1bit_inst_1_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_2 (
    .a(a1),
    .b(b1),
    .carryin(w_level2_full_adder_1bit_inst_1_carryout),
    .sum(w_level2_full_adder_1bit_inst_2_sum),
    .carryout(w_level2_full_adder_1bit_inst_2_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_3 (
    .a(a2),
    .b(b2),
    .carryin(w_level2_full_adder_1bit_inst_2_carryout),
    .sum(w_level2_full_adder_1bit_inst_3_sum),
    .carryout(w_level2_full_adder_1bit_inst_3_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_4 (
    .a(a3),
    .b(b3),
    .carryin(w_level2_full_adder_1bit_inst_3_carryout),
    .sum(w_level2_full_adder_1bit_inst_4_sum),
    .carryout(w_level2_full_adder_1bit_inst_4_carryout)
);

assign sum0 = w_level2_full_adder_1bit_inst_1_sum;
assign sum1 = w_level2_full_adder_1bit_inst_2_sum;
assign sum2 = w_level2_full_adder_1bit_inst_3_sum;
assign sum3 = w_level2_full_adder_1bit_inst_4_sum;
assign carryout = w_level2_full_adder_1bit_inst_4_carryout;
endmodule

// Module for LEVEL5_PROGRAM_COUNTER_4BIT (generated from level5_program_counter_4bit.panda)
module level5_program_counter_4bit_ic (
    input loadvalue0,
    input loadvalue1,
    input loadvalue2,
    input loadvalue3,
    input load,
    input inc,
    input reset,
    input clock,
    output pc0,
    output pc1,
    output pc2,
    output pc3,
    output pcplus10,
    output pcplus11,
    output pcplus12,
    output pcplus13
);

// IC instance: LoadMux (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
// IC instance: Register (level4_register_4bit)
wire w_level4_register_4bit_inst_2_q0;
wire w_level4_register_4bit_inst_2_q1;
wire w_level4_register_4bit_inst_2_q2;
wire w_level4_register_4bit_inst_2_q3;
// IC instance: PlusOne (level4_ripple_adder_4bit)
wire w_level4_ripple_adder_4bit_inst_3_sum0;
wire w_level4_ripple_adder_4bit_inst_3_sum1;
wire w_level4_ripple_adder_4bit_inst_3_sum2;
wire w_level4_ripple_adder_4bit_inst_3_sum3;
wire w_level4_ripple_adder_4bit_inst_3_carryout;
wire aux_or_4;

// Internal logic
level4_bus_mux_4bit level4_bus_mux_4bit_inst_1 (
    .in00(w_level4_ripple_adder_4bit_inst_3_sum0),
    .in01(w_level4_ripple_adder_4bit_inst_3_sum1),
    .in02(w_level4_ripple_adder_4bit_inst_3_sum2),
    .in03(w_level4_ripple_adder_4bit_inst_3_sum3),
    .in10(loadvalue0),
    .in11(loadvalue1),
    .in12(loadvalue2),
    .in13(loadvalue3),
    .sel(load),
    .out0(w_level4_bus_mux_4bit_inst_1_out0),
    .out1(w_level4_bus_mux_4bit_inst_1_out1),
    .out2(w_level4_bus_mux_4bit_inst_1_out2),
    .out3(w_level4_bus_mux_4bit_inst_1_out3)
);
level4_register_4bit level4_register_4bit_inst_2 (
    .data0(w_level4_bus_mux_4bit_inst_1_out0),
    .data1(w_level4_bus_mux_4bit_inst_1_out1),
    .data2(w_level4_bus_mux_4bit_inst_1_out2),
    .data3(w_level4_bus_mux_4bit_inst_1_out3),
    .clock(clock),
    .writeenable(aux_or_4),
    .reset(reset),
    .q0(w_level4_register_4bit_inst_2_q0),
    .q1(w_level4_register_4bit_inst_2_q1),
    .q2(w_level4_register_4bit_inst_2_q2),
    .q3(w_level4_register_4bit_inst_2_q3)
);
level4_ripple_adder_4bit level4_ripple_adder_4bit_inst_3 (
    .a0(w_level4_register_4bit_inst_2_q0),
    .a1(w_level4_register_4bit_inst_2_q1),
    .a2(w_level4_register_4bit_inst_2_q2),
    .a3(w_level4_register_4bit_inst_2_q3),
    .b0(1'b1),
    .b1(1'b0),
    .b2(1'b0),
    .b3(1'b0),
    .carryin(1'b0),
    .sum0(w_level4_ripple_adder_4bit_inst_3_sum0),
    .sum1(w_level4_ripple_adder_4bit_inst_3_sum1),
    .sum2(w_level4_ripple_adder_4bit_inst_3_sum2),
    .sum3(w_level4_ripple_adder_4bit_inst_3_sum3),
    .carryout(w_level4_ripple_adder_4bit_inst_3_carryout)
);
assign aux_or_4 = (load | inc);

assign pc0 = w_level4_register_4bit_inst_2_q0;
assign pc1 = w_level4_register_4bit_inst_2_q1;
assign pc2 = w_level4_register_4bit_inst_2_q2;
assign pc3 = w_level4_register_4bit_inst_2_q3;
assign pcplus10 = w_level4_ripple_adder_4bit_inst_3_sum0;
assign pcplus11 = w_level4_ripple_adder_4bit_inst_3_sum1;
assign pcplus12 = w_level4_ripple_adder_4bit_inst_3_sum2;
assign pcplus13 = w_level4_ripple_adder_4bit_inst_3_sum3;
endmodule

module level5_program_counter_4bit (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,
input input_switch7,
input input_switch8,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1,
output led6_1,
output led7_1,
output led8_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL5_PROGRAM_COUNTER_4BIT (level5_program_counter_4bit_ic)
wire w_level5_program_counter_4bit_ic_inst_1_pc0;
wire w_level5_program_counter_4bit_ic_inst_1_pc1;
wire w_level5_program_counter_4bit_ic_inst_1_pc2;
wire w_level5_program_counter_4bit_ic_inst_1_pc3;
wire w_level5_program_counter_4bit_ic_inst_1_pcplus10;
wire w_level5_program_counter_4bit_ic_inst_1_pcplus11;
wire w_level5_program_counter_4bit_ic_inst_1_pcplus12;
wire w_level5_program_counter_4bit_ic_inst_1_pcplus13;


// Assigning aux variables. //
level5_program_counter_4bit_ic level5_program_counter_4bit_ic_inst_1 (
    .loadvalue0(input_switch1),
    .loadvalue1(input_switch2),
    .loadvalue2(input_switch3),
    .loadvalue3(input_switch4),
    .load(input_switch5),
    .inc(input_switch6),
    .reset(input_switch7),
    .clock(input_switch8),
    .pc0(w_level5_program_counter_4bit_ic_inst_1_pc0),
    .pc1(w_level5_program_counter_4bit_ic_inst_1_pc1),
    .pc2(w_level5_program_counter_4bit_ic_inst_1_pc2),
    .pc3(w_level5_program_counter_4bit_ic_inst_1_pc3),
    .pcplus10(w_level5_program_counter_4bit_ic_inst_1_pcplus10),
    .pcplus11(w_level5_program_counter_4bit_ic_inst_1_pcplus11),
    .pcplus12(w_level5_program_counter_4bit_ic_inst_1_pcplus12),
    .pcplus13(w_level5_program_counter_4bit_ic_inst_1_pcplus13)
);

// Writing output data. //
assign led1_1 = w_level5_program_counter_4bit_ic_inst_1_pc0;
assign led2_1 = w_level5_program_counter_4bit_ic_inst_1_pc1;
assign led3_1 = w_level5_program_counter_4bit_ic_inst_1_pc2;
assign led4_1 = w_level5_program_counter_4bit_ic_inst_1_pc3;
assign led5_1 = w_level5_program_counter_4bit_ic_inst_1_pcplus10;
assign led6_1 = w_level5_program_counter_4bit_ic_inst_1_pcplus11;
assign led7_1 = w_level5_program_counter_4bit_ic_inst_1_pcplus12;
assign led8_1 = w_level5_program_counter_4bit_ic_inst_1_pcplus13;
endmodule
