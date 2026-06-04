function board = update_board(board)
[row, col] = find(board > 5);
max_value = board(row,col);
switch max_value
    case 6
        if board(row-1,col-1) > 0
            if board(row-1,col)<=0 && board(row,col-1)<=0
                board(row, col) = 8;%图例1碰撞球不变位置
                board(row-1,col-1) = board(row-1,col-1)-1;
            elseif board(row-1,col) > 0 && board(row,col-1)>0 
                board(row, col) = 8;%图例2碰撞球不变位置
                board(row-1,col) = board(row-1,col)-1;
                board(row,col-1) = board(row,col-1)-1;
                board(row-1,col-1) = board(row-1,col-1)-1;
            elseif board(row-1,col)<=0 && board(row,col-1)>0
                board(row-1, col) = 7;
                board(row,col) = 0;%图例3"|"碰撞球位置改变
                board(row-1,col-1) = board(row-1,col-1)-1;
                board(row,col-1) = board(row,col-1)-1;
            elseif board(row-1,col)>0 && board(row,col-1)<=0
                board(row, col-1) = 9;
                board(row,col) = 0;%图例3"——"碰撞球位置改变
                board(row-1,col-1) = board(row-1,col-1)-1;
                board(row-1,col) = board(row-1,col)-1;
            else
                fprintf('wrong in case 6');
            end
        else%不碰撞
            board(row-1,col-1) = 6;
            board(row,col) = 0;
        end
    case 7
        if board(row-1,col+1) > 0%发生碰撞
            if board(row-1,col)<=0 && board(row,col+1)<=0
                board(row, col) = 9;%图例1碰撞球不变位置
                board(row-1,col+1) = board(row-1,col+1)-1;
            elseif board(row-1,col)>0 && board(row,col+1)>0
                board(row, col) = 9;%图例2碰撞球不变位置
                board(row-1,col+1) = board(row-1,col+1)-1;
                board(row-1,col) = board(row-1,col)-1;
                board(row,col+1) = board(row,col+1)-1;
            elseif board(row-1,col)<=0 && board(row,col+1)>0
                board(row-1, col) = 6;
                board(row,col) = 0;%图例3"|"碰撞球位置改变
                board(row-1,col+1) = board(row-1,col+1)-1;
                board(row,col+1) = board(row,col+1)-1;
            elseif board(row-1,col)>0 && board(row,col+1)<=0
                board(row, col+1) = 8;
                board(row,col) = 0;%图例3"——"碰撞球位置改变
                board(row-1,col+1) = board(row-1,col+1)-1;
                board(row-1,col) = board(row-1,col)-1;
            else
                fprintf('wrong in case 7');
            end
        else%不碰撞
            board(row-1,col+1) = 7;
            board(row,col) = 0;
        end
    case 9
        if board(row+1,col-1) > 0%发生碰撞
            if board(row+1,col)<=0 && board(row,col-1)<=0
                board(row, col) = 7;%图例1碰撞球不变位置
                board(row+1,col-1) = board(row+1,col-1)-1;
            elseif board(row+1,col)>0 && board(row,col-1)>0
                board(row, col) = 7;%图例2碰撞球不变位置
                board(row+1,col-1) = board(row+1,col-1)-1;
                board(row+1,col) = board(row+1,col)-1;
                board(row,col-1) = board(row,col-1)-1;
            elseif board(row+1,col)<=0 && board(row,col-1)>0
                board(row+1, col) = 8;
                board(row,col) = 0;%图例3"|"碰撞球位置改变
                board(row+1,col-1) = board(row+1,col-1)-1;
                board(row,col-1) = board(row,col-1)-1;
            elseif board(row+1,col)>0 && board(row,col-1)<=0
                board(row, col-1) = 6;
                board(row,col) = 0;%图例3"——"碰撞球位置改变
                board(row+1,col-1) = board(row+1,col-1)-1;
                board(row+1,col) = board(row+1,col)-1;
                else
                fprintf('wrong in case 9');
            end
        else%不碰撞
            board(row+1,col-1) = 9;
            board(row,col) = 0;
        end
     case 8
        if board(row+1,col+1) > 0%发生碰撞
            if board(row+1,col)<=0 && board(row,col+1)<=0
                board(row, col) = 6;%图例1碰撞球不变位置
                board(row+1,col+1) = board(row+1,col+1)-1;
            elseif board(row+1,col)>0 && board(row,col+1)>0
                board(row, col) = 6;%图例2碰撞球不变位置
                board(row+1,col+1) = board(row+1,col+1)-1;
                board(row+1,col) = board(row+1,col)-1;
                board(row,col+1) = board(row,col+1)-1;
            elseif board(row+1,col)<=0 && board(row,col+1)>0
                board(row+1, col) = 9;
                board(row,col) = 0;%图例3"|"碰撞球位置改变
                board(row+1,col+1) = board(row+1,col+1)-1;
                board(row,col+1) = board(row,col+1)-1;
            elseif board(row+1,col)>0 && board(row,col+1)<=0
                board(row, col+1) = 7;
                board(row,col) = 0;%图例3"——"碰撞球位置改变
                board(row+1,col+1) = board(row+1,col+1)-1;
                board(row+1,col) = board(row+1,col)-1;
                else
                fprintf('wrong in case 8');
            end
        else%不碰撞
            board(row+1,col+1) = 8;
            board(row,col) = 0;
        end
end
for i = [1,size(board,1)]
    board(i,:) = 5;
end
for j = [1,size(board,2)]
    board(:,j) = 5;
end
end