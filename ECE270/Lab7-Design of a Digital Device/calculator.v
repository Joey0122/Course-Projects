`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/29 15:38:10
// Design Name: 
// Module Name: calculator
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


module calculator(
input clk_500, reset, equal,
input [3:0] numIn,
output reg [3:0] numResult,
output reg overFlow
    );
    reg [3:0] oldResult;
    
    always @ (posedge clk_500)
        if (reset) begin numResult = 0; overFlow = 0; end
        else if (equal == 1) begin
            oldResult = numResult;
            numResult = oldResult + numIn;
            overFlow = ((oldResult[3] == 0 && numIn[3] == 0 && numResult[3] == 1) ||
                 (oldResult[3] == 1 && numIn[3] == 1 && numResult[3] == 0));
        end
    
endmodule
