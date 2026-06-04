`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/28 09:30:05
// Design Name: 
// Module Name: disp4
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


module disp4(
input clk_500,
input [3:0] x1,x2,x3,x4,
output [3:0] AN,
output reg [6:0] d,
output DP
    );
    wire [6:0] d1, d2, d3, d4;
        
    Ring_Counter rc1(clk_500, AN);
    
    Display n1(x1, d1, DP);
    Display n2(x2, d2, DP);
    Display n3(x3, d3, DP);
    Display n4(x4, d4, DP);

    always @ (AN)
        if (AN==4'b0111) d = d1;
        else if (AN==4'b1011) d = d2;
        else if (AN==4'b1101) d = d3;
        else d = d4;
endmodule
