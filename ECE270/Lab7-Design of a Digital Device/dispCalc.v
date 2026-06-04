`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/29 16:50:02
// Design Name: 
// Module Name: dispCalc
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


module dispCalc(
input clk_500, reset,
input [3:0] numResult,
output [3:0] AN,
output [6:0] d,
output DP
    );
    wire [3:0] x1,x2,x3,x4;
    wire [3:0] numNeg;
    assign numNeg = ~numResult + 1;
    assign x1 = 14;
    assign x2 = 14;
    assign x3 = (numResult[3] == 0) ? 14:15;
    assign x4 = (numResult[3] == 0) ? numResult:numNeg;
    disp4 dpc(clk_500, x1, x2, x3, x4, AN, d, DP);
endmodule
