function board = init_board()
a = input('row = ');
if a < 5
    a = 5;
    disp('too small, row is fixed at 5');%输入并检查a
end
b = input('column = ');
if b < 5
    b = 5;
    disp('too small, column is fixed at 5');%输入并检查b
end
p = input('block generation rate = ');
if p < 0.1 || p > 0.9
    disp('too small or too large, range[0.1,0.9]');
    p = input('block generation rate = ');%输入并检查p
end
n0 = floor(a*b*p);%可消除的方块数量
n1 = a*b-n0;%board0里空位数量
void = randperm(a*b, n1);%生成赋0区域的索引
board0 = randi([1, 5], a, b);%游戏区域a行b列（不含边
board0(void) = 0;%赋0区域赋0
board = zeros(a+2,b+2);%整个游戏区域（含边
board(1,:) = 5;%row1
board(end,:) = 5;%rowa
board(:,1) = 5;%column1
board(:,end) = 5;%columnb
board(2:a+1, 2:b+1) = board0;%边缘和内部整合
%板子放好了,下面放球
direction0 = randi([6,9]);%初始运动方向
zerosposition = find(board == 0);%找到哪里有0，zerosposition中一共length个数
ballsposition = randi(length(zerosposition));%随机猜一个zerosp里面的位置放球
ball_start = zerosposition(ballsposition);
board(ball_start) = direction0;%把那个地方的0换成球
end