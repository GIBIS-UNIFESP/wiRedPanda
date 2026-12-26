// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL3_REGISTER_1BIT (generated from level3_register_1bit.panda)
module level3_register_1bit_ic (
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

module level3_register_1bit (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,

/* ========= Outputs ========== */
output led1_1,
output led2_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL3_REGISTER_1BIT (level3_register_1bit_ic)
wire w_level3_register_1bit_ic_inst_1_q;
wire w_level3_register_1bit_ic_inst_1_q_bar;


// Assigning aux variables. //
level3_register_1bit_ic level3_register_1bit_ic_inst_1 (
    .data(input_switch1),
    .clock(input_switch2),
    .writeenable(input_switch3),
    .reset(input_switch4),
    .q(w_level3_register_1bit_ic_inst_1_q),
    .q_bar(w_level3_register_1bit_ic_inst_1_q_bar)
);

// Writing output data. //
assign led1_1 = w_level3_register_1bit_ic_inst_1_q;
assign led2_1 = w_level3_register_1bit_ic_inst_1_q_bar;
endmodule
