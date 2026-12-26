// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL2_MUX_2TO1 (generated from level2_mux_2to1.panda)
module level2_mux_2to1_ic (
    input data0,
    input data1,
    input sel0,
    input enable,
    output out
);

reg aux_mux_1 = 1'b0;
wire aux_and_2;
wire aux_node_3;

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
assign aux_and_2 = (aux_mux_1 & aux_node_3);
assign aux_node_3 = enable;

assign out = aux_and_2;
endmodule

module level2_mux_2to1 (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,

/* ========= Outputs ========== */
output led1_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL2_MUX_2TO1 (level2_mux_2to1_ic)
wire w_level2_mux_2to1_ic_inst_1_out;


// Assigning aux variables. //
level2_mux_2to1_ic level2_mux_2to1_ic_inst_1 (
    .data0(input_switch1),
    .data1(input_switch2),
    .sel0(input_switch3),
    .enable(input_switch4),
    .out(w_level2_mux_2to1_ic_inst_1_out)
);

// Writing output data. //
assign led1_1 = w_level2_mux_2to1_ic_inst_1_out;
endmodule
