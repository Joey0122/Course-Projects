`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/28 09:36:26
// Design Name: 
// Module Name: Ring_Counter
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


module Ring_Counter(
input clock,
output reg [3:0] A
    );
    always @ (posedge clock)
        case (A)
        4'b1110: A = 4'b0111;
        4'b0111: A = 4'b1011;
        4'b1011: A = 4'b1101;
        4'b1101: A = 4'b1110;
        default: A = 4'b0111;
        endcase
endmodule
