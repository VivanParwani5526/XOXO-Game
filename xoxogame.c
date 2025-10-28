#include<stdio.h>
char board[9];
char current_marker;
int current_player;

void reset_board() {
    for (int i = 0; i < 9; i++){
        board[i] = '1' + i;
    }
}

void print_board() {
    printf("\n");

    for (int i = 0; i < 9; i++) {
        printf(" %c ", board[i]);

        if (i % 3 != 2){
            printf("|");
        }
        else if (i != 8){
            printf("\n---|---|---\n");
        }
    }

    printf("\n");
}

void switch_player() {
    if (current_player == 1) {
        current_player = 2;
        current_marker = 'O';
    } else {
        current_player = 1;
        current_marker = 'X';
    }
}

int check_winner() {
    // Check rows
    if (board[0] == current_marker && board[1] == current_marker && board[2] == current_marker){
        return 1;}
    if (board[3] == current_marker && board[4] == current_marker && board[5] == current_marker)
        {return 1;}
    if (board[6] == current_marker && board[7] == current_marker && board[8] == current_marker)
        {return 1;}

    // Check columns
    if (board[0] == current_marker && board[3] == current_marker && board[6] == current_marker)
        {return 1;}
    if (board[1] == current_marker && board[4] == current_marker && board[7] == current_marker)
        {return 1;}
    if (board[2] == current_marker && board[5] == current_marker && board[8] == current_marker)
        {return 1;}

    // Check diagonals
    if (board[0] == current_marker && board[4] == current_marker && board[8] == current_marker)
        {return 1;}
    if (board[2] == current_marker && board[4] == current_marker && board[6] == current_marker)
        {return 1;}

    return 0; // No winner
}

int place_marker(int pos) {
    if (pos < 1 || pos > 9 || board[pos - 1] == 'X' || board[pos - 1] == 'O')
        {
            return 0;
        }
    else{
            board[pos - 1] = current_marker;
            return 1;
    }
}
int main() {
    int pos, moves = 0;

    // Initialize board and first player
    reset_board();
    current_player = 1;
    current_marker = 'X';

    printf("Welcome to Tic-Tac-Toe!\n");

    while (1) {
        print_board();
        printf("Player %d (%c), choose your position from 1-9: ", current_player, current_marker);
        scanf("%d", &pos);

        int temp=place_marker(pos);
        if (temp==0) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        moves++;

        if (check_winner()) {
            print_board();
            printf("Player %d (%c) wins the game!\n", current_player, current_marker);
            break;
        }

        if (moves == 9) {
            print_board();
            printf("It's a draw!\n");
            break;
        }

        switch_player();
    }

    return 0;
}
