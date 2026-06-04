`timescale 1ms / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/28 09:29:45
// Design Name: 
// Module Name: lab7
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


module lab7(
input clk_100M, M, P, buttonIn,
input [3:0] numIn,
output [3:0] AN,
output [6:0] d,
output DP,
output overFlow
    );
    wire clk_500, clk_1;
    wire [3:0] x1,x2,x3,x4, numResult;
    wire equal, DPRoll, DPCalc;
    wire [3:0] ANRoll, ANCalc;
    wire [6:0] dRoll, dCalc;
    
    Clock_Divider cd1(100000, clk_100M, clk_500);
    Clock_Divider cd2(250, clk_500, clk_1);
    button b1(clk_500, buttonIn, equal);
    
    getNumber gn1(clk_1,M,M,P,x1,x2,x3,x4);
    disp4 dp1(clk_500,x1,x2,x3,x4,ANRoll,dRoll,DPRoll);
    
    calculator c1(clk_500, !M, equal, numIn, numResult, overFlow);
    dispCalc dc1(clk_500, !M, numResult, ANCalc, dCalc, DPCalc);
    
    assign AN = (M) ? ANCalc:ANRoll;
    assign d = (M) ? dCalc:dRoll;
    assign DP = (M) ? DPCalc:DPRoll;
endmodule
