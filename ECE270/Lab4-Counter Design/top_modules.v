// 文件名: top3.v
// 功能: 一个 4 位 (0-F) 的加/减计数器，带 7 段数码管驱动。

module top_modules (
    output reg [3:0] Out,    // 4位计数输出
    output reg [6:0] SSD,    // 7段数码管段码输出 (a-g)
    output reg [3:0] Anode,  // 4位阳极驱动（固定点亮第0位）
    input updown,            // 1'b1 = 向上计数, 1'b0 = 向下计数
    input clock,             // 时钟信号
    input reset              // 异步复位信号
);

    parameter N = 4; // 参数N=4，定义了Out和Anode的宽度

    // --- 1. 时序逻辑：计数器 ---
    // 异步复位，时钟上升沿触发
    always @(posedge clock or posedge reset) begin
        if (reset == 1'b1) begin
            Out <= 4'b0000; // 复位时，Out清零
        end else begin
            if (updown == 1'b1)
                Out <= Out + 1'b1; // 向上计数
            else
                Out <= Out - 1'b1; // 向下计数
        end
    end

    // --- 2. 7段数码管段码定义 ---
    // 假设是共阳极数码管 (低电平点亮)
    localparam [6:0]
        SEG_0 = 7'b0000001, // 0
        SEG_1 = 7'b1001111, // 1
        SEG_2 = 7'b0010010, // 2
        SEG_3 = 7'b0000110, // 3
        SEG_4 = 7'b1001100, // 4
        SEG_5 = 7'b0100100, // 5
        SEG_6 = 7'b0100000, // 6
        SEG_7 = 7'b0001111, // 7
        SEG_8 = 7'b0000000, // 8
        SEG_9 = 7'b0000100, // 9
        SEG_A = 7'b0001000, // A
        SEG_B = 7'b1100000, // b
        SEG_C = 7'b0110001, // C
        SEG_D = 7'b1000010, // d
        SEG_E = 7'b0110000, // E
        SEG_F = 7'b0111000; // F
     
    // --- 3. 组合逻辑：SSD译码和Anode驱动 ---
    // 监听Out的变化
    always @(*) begin // 使用 always @(*) 是现代Verilog的推荐写法
        // 阳极驱动：固定点亮第0位 (Anode[0]=0, 假定共阳极)
        Anode = 4'b0111; // 保持您原有的赋值

        // 根据计数器的值 (Out) 输出对应的段码 (SSD)
        case (Out)
            4'h0:    SSD = SEG_0;
            4'h1:    SSD = SEG_1;
            4'h2:    SSD = SEG_2;
            4'h3:    SSD = SEG_3;
            4'h4:    SSD = SEG_4;
            4'h5:    SSD = SEG_5;
            4'h6:    SSD = SEG_6;
            4'h7:    SSD = SEG_7;
            4'h8:    SSD = SEG_8;
            4'h9:    SSD = SEG_9;
            4'hA:    SSD = SEG_A;
            4'hB:    SSD = SEG_B;
            4'hC:    SSD = SEG_C;
            4'hD:    SSD = SEG_D;
            4'hE:    SSD = SEG_E;
            4'hF:    SSD = SEG_F;
            default: SSD = SEG_F; // 默认值是F
        endcase
    end
endmodule