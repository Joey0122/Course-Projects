module Cathode(Input,cathode);
parameter N = 4;
input [N-1:0]Input;
output [7:0]cathode;
reg [7:0]cathode;
always @(Input) begin
    case (Input)
        4'd0:  cathode <= 8'b00000011; 
        4'd1:  cathode <= 8'b10011111; 
        4'd2:  cathode <= 8'b00100101; 
        4'd3:  cathode <= 8'b00001101; 
        4'd4:  cathode <= 8'b10011001; 
        4'd5:  cathode <= 8'b01001001; 
        4'd6:  cathode <= 8'b01000001; 
        4'd7:  cathode <= 8'b00011111; 
        4'd8:  cathode <= 8'b00000001; 
        4'd9:  cathode <= 8'b00001001; 
        4'd10: cathode <= 8'b00010001; 
        4'd11: cathode <= 8'b11000001; 
        4'd12: cathode <= 8'b01100011; 
        4'd13: cathode <= 8'b10000101; 
        4'd14: cathode <= 8'b01100001; 
        default: cathode <= 8'b01110001; 
    endcase
end
endmodule