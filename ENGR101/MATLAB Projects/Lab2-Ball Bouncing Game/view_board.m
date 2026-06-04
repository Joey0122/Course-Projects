function view_board(board)
%hold off
%board = update_board();
rows = size(board, 1);
cols = size(board, 2);
hold on
axis equal
axis padded
for i = 1:rows
    for j = 1:cols
        if i == 1 || i == rows || j == cols || j == 1
            scatter(i,j,1100,'black','s','filled');
        elseif board(i,j) > 5
            scatter(i,j,700,[1 0.2 1],'filled');
        elseif board(i,j) > 0
            scatter(i,j,1100,'black','s');
            health = num2str(board(i,j));
            text(i,j,health,'FontSize',14,'HorizontalAlignment','center');
        end
    end
end
hold off
pause(0.1);
clf
end