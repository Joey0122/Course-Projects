`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/29 17:52:11
// Design Name: 
// Module Name: button
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////


module button(
input clk, buttonIn,
output equal
    );
    reg [1:0] curr_state, next_state;
    parameter s0 = 2'b00; parameter s1 = 2'b01; parameter s2 = 2'b10;
    always @ (posedge clk) curr_state <= next_state;
    always @ (curr_state)
        case (curr_state)
            s0: if (buttonIn == 0) next_state <= s0; else if (buttonIn == 1) next_state <= s1;
            s1: if (buttonIn == 0) next_state <= s0; else if (buttonIn == 1) next_state <= s2;
            s2: if (buttonIn == 0) next_state <= s0; else if (buttonIn == 1) next_state <= s2;
            default: next_state <= s0;
        endcase
    assign equal = (curr_state == s1) ? 1:0;
endmodule
