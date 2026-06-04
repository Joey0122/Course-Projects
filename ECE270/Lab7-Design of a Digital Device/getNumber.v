`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/28 09:44:50
// Design Name: 
// Module Name: getNumber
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


module getNumber(
input clk_1, reset, M, P,
output [3:0] x1,x2,x3,x4
    );
    wire [3:0] num[0:13];
    assign num[0] = 15;         //"-"
    assign num[1] = 5;
    assign num[2] = 2;
    assign num[3] = 1;
    assign num[4] = 3;
    assign num[5] = 7;
    assign num[6] = 0;
    assign num[7] = 9;
    assign num[8] = 1;
    assign num[9] = 0;
    assign num[10] = (P) ? 1 : 0;
    assign num[11] = (P) ? 2 : 7;
    assign num[12] = (P) ? 5 : 8;
    assign num[13] = 15;         //"-"
    
    reg [3:0] n; reg f;
    
    always @ (posedge clk_1) begin
        if (reset) begin n = 0; f = 0; end else begin
            if (n == 0 || n == 10) f = ~f;
            if (f) n = n + 1;
            else n = n - 1;
        end
    end

    assign x1 = num[n];
    assign x2 = num[n+1];
    assign x3 = num[n+2];
    assign x4 = num[n+3];
endmodule
