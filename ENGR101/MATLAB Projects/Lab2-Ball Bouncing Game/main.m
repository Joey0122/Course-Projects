board = init_board();
while true
    board = update_board(board);
    view_board(board);
end