module lab6(clock, reset, row, OR_row, anode, column, cathode, curr_state);
    input clock, reset;
    input [3:0] row;          // Rows input from Keypad
    output OR_row;            // Flag indicating if any key is pressed
    output [3:0] anode;       // SSD Anode control
    output [3:0] column;      // Columns output to Keypad
    output [7:0] cathode;     // SSD Cathode segments
    output [3:0] curr_state;  // Current state for debugging

    // FSM State Parameters (10 States)
    parameter S0 = 4'b0000;
    parameter S1 = 4'b0001;
    parameter S2 = 4'b0010;
    parameter S3 = 4'b0011;
    parameter S4 = 4'b0100;
    parameter S5 = 4'b0101;
    parameter S6 = 4'b0110;
    parameter S7 = 4'b0111;
    parameter S8 = 4'b1000;
    parameter S9 = 4'b1001;

    // Internal Registers
    reg [3:0] current_state, next_state;
    reg [3:0] col_reg;          // Register for column output
    reg reg_load;               // Signal to load the 4-bit register
    reg [3:0] detected_code;    // Decoded 4-bit hex value
    reg [3:0] displayed_digit;  // The 4-bit register holding the value to display
    reg [7:0] cathode_reg;      // SSD decoder output

    wire clk_div; // Slow clock from divider

    // Instantiate Clock Divider
    // Ensure Clock_Divider.v is included in your project
    Clock_Divider One(clk_div, , clock, reset);

    // Continuous Assignments
    assign OR_row = (row != 4'b0000); // 1 if any row is high [cite: 104]
    assign column = col_reg;
    assign curr_state = current_state;
    assign anode = 4'b0111; // Enable rightmost digit (Active Low)
    assign cathode = cathode_reg;

    // 1. FSM Sequential Logic
    always @(posedge clk_div or posedge reset) begin
        if (reset == 1) begin
            current_state <= S0;
            displayed_digit <= 4'b0000; // Reset display to 0
        end
        else begin
            current_state <= next_state;
            // Load register if enabled [cite: 107]
            if (reg_load) begin
                displayed_digit <= detected_code;
            end
        end
    end

    // 2. FSM Next State & Output Logic (Figure 3)
    always @(*) begin
        // Default values
        next_state = current_state;
        col_reg = 4'b1111; 
        reg_load = 0;

        case (current_state)
            // State 0: Assert all cols, wait for press
            S0: begin
                col_reg = 4'b1111;
                if (OR_row) next_state = S1;
                else next_state = S0;
            end

            // State 1: Scan Col 0
            S1: begin
                col_reg = 4'b0001;
                if (OR_row) next_state = S5; // Found in Col 0
                else next_state = S2;        // Check Col 1
            end

            // State 2: Scan Col 1
            S2: begin
                col_reg = 4'b0010;
                if (OR_row) next_state = S6; // Found in Col 1
                else next_state = S3;        // Check Col 2
            end

            // State 3: Scan Col 2
            S3: begin
                col_reg = 4'b0100;
                if (OR_row) next_state = S7; // Found in Col 2
                else next_state = S4;        // Check Col 3
            end

            // State 4: Scan Col 3
            S4: begin
                col_reg = 4'b1000;
                if (OR_row) next_state = S8; // Found in Col 3
                else next_state = S0;        // Start over
            end

            // State 5: Capture Code for Col 0
            S5: begin
                col_reg = 4'b0001; // Maintain column for decoding
                reg_load = 1;      // Load the register
                next_state = S9;
            end

            // State 6: Capture Code for Col 1
            S6: begin
                col_reg = 4'b0010;
                reg_load = 1;
                next_state = S9;
            end

            // State 7: Capture Code for Col 2
            S7: begin
                col_reg = 4'b0100;
                reg_load = 1;
                next_state = S9;
            end

            // State 8: Capture Code for Col 3
            S8: begin
                col_reg = 4'b1000;
                reg_load = 1;
                next_state = S9;
            end

            // State 9: Wait for Release
            S9: begin
                col_reg = 4'b1111; // Assert all to detect release
                reg_load = 0;
                if (OR_row) next_state = S9; // Wait for OR_row to go low
                else next_state = S0;
            end
            
            default: next_state = S0;
        endcase
    end

    // 3. Decoder Logic (Table 1)
    // Converts {row, col} to 4-bit hexadecimal code
    always @(*) begin
        detected_code = 4'b0000;
        case (col_reg)
            4'b0001: begin // Column 0
                if (row[0]) detected_code = 4'h0;
                else if (row[1]) detected_code = 4'h4;
                else if (row[2]) detected_code = 4'h8;
                else if (row[3]) detected_code = 4'hC;
            end
            4'b0010: begin // Column 1
                if (row[0]) detected_code = 4'h1;
                else if (row[1]) detected_code = 4'h5;
                else if (row[2]) detected_code = 4'h9;
                else if (row[3]) detected_code = 4'hD;
            end
            4'b0100: begin // Column 2
                if (row[0]) detected_code = 4'h2;
                else if (row[1]) detected_code = 4'h6;
                else if (row[2]) detected_code = 4'hA;
                else if (row[3]) detected_code = 4'hE;
            end
            4'b1000: begin // Column 3
                if (row[0]) detected_code = 4'h3;
                else if (row[1]) detected_code = 4'h7;
                else if (row[2]) detected_code = 4'hB;
                else if (row[3]) detected_code = 4'hF;
            end
        endcase
    end

    // 4. SSD Driver Logic
    // Decodes the REGISTER value (displayed_digit) to cathode segments
    always @(*) begin
        case (displayed_digit)
            4'h0: cathode_reg = 8'b00000011;
            4'h1: cathode_reg = 8'b10011111;
            4'h2: cathode_reg = 8'b00100101;
            4'h3: cathode_reg = 8'b00001101;
            4'h4: cathode_reg = 8'b10011001;
            4'h5: cathode_reg = 8'b01001001;
            4'h6: cathode_reg = 8'b01000001;
            4'h7: cathode_reg = 8'b00011111;
            4'h8: cathode_reg = 8'b00000001;
            4'h9: cathode_reg = 8'b00001001;
            4'hA: cathode_reg = 8'b00010001;
            4'hB: cathode_reg = 8'b11000001;
            4'hC: cathode_reg = 8'b01100011;
            4'hD: cathode_reg = 8'b10000101;
            4'hE: cathode_reg = 8'b01100001;
            4'hF: cathode_reg = 8'b01110001;
            default: cathode_reg = 8'b11111111; // Off
        endcase
    end

endmodule