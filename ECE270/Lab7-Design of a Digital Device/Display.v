`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2022/11/28 09:37:17
// Design Name: 
// Module Name: Display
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


module Display(
  input [3:0] SW,
  output reg [6:0] a_to_g,
  output DP
  );
  assign DP=1;
  always@(*)
    begin
      case(SW)
        4'b0000:  a_to_g=7'b0000001;    //0
        4'b0001:  a_to_g=7'b1001111;    //1
        4'b0010:  a_to_g=7'b0010010;    //2
        4'b0011:  a_to_g=7'b0000110;    //3
        4'b0100:  a_to_g=7'b1001100;    //4
        4'b0101:  a_to_g=7'b0100100;    //5
        4'b0110:  a_to_g=7'b0100000;    //6
        4'b0111:  a_to_g=7'b0001111;    //7
        4'b1000:  a_to_g=7'b0000000;    //8
        4'b1001:  a_to_g=7'b0000100;    //9
        4'b1010:  a_to_g=7'b0001000;    //A
        4'b1011:  a_to_g=7'b1100000;    //b
        4'b1100:  a_to_g=7'b0110001;    //C
        4'b1101:  a_to_g=7'b1000010;    //d
        4'b1110:  a_to_g=7'b1111111;    //" "
        4'b1111:  a_to_g=7'b1111110;    //-
        default:  a_to_g=7'b1111111;
      endcase
    end
endmodule
