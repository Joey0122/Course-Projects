`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/28 09:40:57
// Design Name: 
// Module Name: Clock_Divider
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


module Clock_Divider(
input [31:0] N,
input clk,
output reg c
    );
    reg [31:0] Q;
    initial #0 Q = 0;
    always @ (posedge clk)
        if (Q==2*N) Q = 0;
        else Q = Q + 1;
    always @ (Q)
        if (Q == 0) c = 0;
        else if (Q == N) c = 1;
endmodule
