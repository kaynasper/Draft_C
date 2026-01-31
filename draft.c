//nasper
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

//Board size has to be an even number and of course < 10 ..
#define BOARD_SIZE (6)

char board[BOARD_SIZE][BOARD_SIZE];


int initialise() {
        int number = (BOARD_SIZE/2) - 1;

        for (int a=0 ; a<BOARD_SIZE ; a++) {
                char character = 'o';

                if (a > (number-1)) character = ' ';
                if (a >= (BOARD_SIZE-(number))) character = 'x';

                for (int b=0 ; b<BOARD_SIZE ; b++) {
                        board[a][b] = character;
                }   
        }
    
        return 0;
}


int display() {
        printf("\n");
        for (int k=0 ; k<BOARD_SIZE ; k++) {
                printf("  %i ", k+1);
        }
        printf("\n\n");

        for (int i=0 ; i<BOARD_SIZE ; i++) {
                printf("|");

                for (int j=0 ; j<BOARD_SIZE ; j++) {
                        printf(" %c |", board[i][j]);
                }

                printf("\n");
        }

        printf("\n");
        for (int k=0 ; k<BOARD_SIZE ; k++) {
                printf("  %i ", k+1);
        }
        printf("\n\n");
        
        return 0;
}


int move_pin(int x, int y, int player) {
        //PIN MOVEMENTS and Clearing..
        if (player == 0) {
                //P1
                if (x > 0 && y < (BOARD_SIZE-1) && board[x-1][y+1] == 'o') {
                        board[x-1][y+1] = board[x][y];
                        board[x][y] = ' ';
                }
                else if (x > 0 && y > 0 && board[x-1][y-1] == 'o') {
                        board[x-1][y-1] = board[x][y];
                        board[x][y] = ' ';
                }
                else {
                        if (x == 0 || board[x-1][y] == 'x' || board[x-1][y] == 'o') {
                                printf("\033[1mCan't move that pin..\033[0m\n\n");
                                return 1;
                        }
                        else {
                                board[x-1][y] = board[x][y];
                                board[x][y] = ' ';
                        }
                }
        }
        else {
                //P2
                if (y > 0 && x < (BOARD_SIZE-1) && board[x+1][y-1] == 'x') {
                        board[x+1][y-1] = board[x][y];
                        board[x][y] = ' ';
                }
                else if (y < (BOARD_SIZE-1) && x < (BOARD_SIZE-1) && board[x+1][y+1] == 'x') {
                        board[x+1][y+1] = board[x][y];
                        board[x][y] = ' ';
                }
                else {
                        if (x == (BOARD_SIZE-1) || board[x+1][y] == 'o' || board[x+1][y] == 'x') {
                                printf("\033[1mCan't move that pin..\033[0m\n\n");
                                return 1;
                        }
                                else {
                                board[x+1][y] = board[x][y];
                                board[x][y] = ' ';
                        }
                }
        }

        display();

        return 0;
}


int format_cell(int cell, int pin, int player) {
        int location = 0, track = 0;
        int keep[6] = {0};

        for (int x=0 ; x<BOARD_SIZE ; x++) {
                if (player == 0) {
                        if (board[x][cell-1] == 'x') {
                                location = x;
                                keep[track++] = location+25;
                        }

                        if (x == (BOARD_SIZE-1) && location == 0) {
                                printf("\033[1mNo pins in cell..\033[0m\n\n");
                                return 1;
                        }
                }
                else {
                        if (board[BOARD_SIZE-1-x][cell-1] == 'o') {
                                location = BOARD_SIZE-1-x;
                                keep[track++] = location+25;
                        }

                        if (x == (BOARD_SIZE-1) && location == 0 && board[0][cell-1] != 'o') {
                                printf("\033[1mNo pins in cell..\033[0m\n\n");
                                return 1;
                        }
                }
        }

        int x = 0;

        //X - Selection
        if (keep[pin-1] < 20) {
                (track == 0) ? printf("\033[1mNo pins in cell..\033[0m\n\n") : printf("\033[1mOnly %i pin in cell..\033[0m\n\n", track);
                return 1;
        }
        else {
                x = keep[pin-1]-25;
        }

        //Y - Selection
        int y = (cell-1);

        return move_pin(x, y, player);
}


int blocked(int user) {
// Blocked Algorithm for all players

        int player = user ? 0 : 1;

        for (int k=0 ; k<2 ; k++) {
                int blocked = 0, how_many_left = 0;
                char mark;
                
                (player) ? (mark = 'o') : (mark = 'x');

                for (int z=0 ; z<BOARD_SIZE ; z++) {
                        for (int i=0 ; i<BOARD_SIZE ; i++) {
                                if (board[z][i] == mark) {
                                        how_many_left++;
                                }

                        }
                }

                if (player == 0) {
                        for (int k=0 ; k< BOARD_SIZE ; k++) {
                                for (int z=0 ; z< BOARD_SIZE ; z++) {
                                        if (board[k][z] == 'x' && k>0) {
                                                if (z==0) {
                                                        if (board[k-1][z] != ' ' && board[k-1][z+1] != 'o') blocked++;
                                                }
                                                else if (z==(BOARD_SIZE-1)) {
                                                        if (board[k-1][z] != ' ' && board[k-1][z-1] != 'o') blocked++;
                                                }
                                                else {
                                                        if (board[k-1][z] != ' ' && board[k-1][z-1] != 'o' && board[k-1][z+1] != 'o') blocked++;
                                                }
                                        }
                                }
                        }
                }
                else {
                        for (int i=0 ; i< BOARD_SIZE ; i++) {
                                for (int j=0 ; j< BOARD_SIZE ; j++) {
                                        if (board[i][j] == 'o' && i<(BOARD_SIZE-2)) {
                                                if (j==0) {
                                                        if (board[i+1][j] != ' ' && board[i+1][j+1] != 'x') blocked++;
                                                }
                                                else if (j==(BOARD_SIZE-1)) {
                                                        if (board[i+1][j] != ' ' && board[i+1][j-1] != 'x') blocked++;
                                                }
                                                else {
                                                        if (board[i+1][j] != ' ' && board[i+1][j-1] != 'x' && board[i+1][j+1] != 'x') blocked++;
                                                }
                                        }
                                }
                        }
                }

                //printf("Player %i How many left, %d\n", player+1, how_many_left);
                //printf("Player %i blocked, %d\n", player+1, blocked);

                player = player ? 0 : 1;

                if (how_many_left == blocked) return 1;
        }

        return 0;
}


int detect_win(int player)
{
        int win = 0;
        for (int y=0 ; y<BOARD_SIZE ; y++) {
                if (player == 0) {
                        if (board[0][y] == 'x') {
                                win++;
                        }
                }
                else {
                        if (board[BOARD_SIZE-1][y] == 'o') {
                                win++;
                        }  
                }
        }

        return win;
}


// MAIN
//-Player 1 clearing handled -
//-Player 2 clearing handled -
int main()
{
        char entry1[5];
        char entry2[5];
        int select1, select2, player = 0, run = 1;

        initialise();
        display();

        while (run) {
        //Display PLAYER turn
                (player == 0) ? (printf("\n\n//- \033[1mPLAYER 1\033[0m -//")) : (printf("\n\n\t\t//- \033[1mPLAYER 2\033[0m -//"));

                printf("\nWhich Cell: ");
                scanf("%4s", entry1);
                entry1[2] = '\0';

                printf("Pin: ");
                scanf("%4s", entry2);
                entry2[2] = '\0';

        //Check user input for wrong input
                if (!isdigit(entry1[0])) {printf("\033[1mWrong input..\033[0m\n"); continue;};
                if (!isdigit(entry2[0])) {printf("\033[1mWrong input..\033[0m\n"); continue;};

                select1 = atoi(entry1);
                select2 = atoi(entry2);

        //Check if user selection is not out of range
                if (select1 > BOARD_SIZE || select2 > ((BOARD_SIZE/2)+1) || select1 < 1 || select2 < 1) {
                        printf("\033[1mOut of range..\033[0m\n\n");
                        continue;
                }

                if (format_cell(select1, select2, player) != 0) continue;


        //GAME Conditions
                if (detect_win(player) == 1) {
                        printf("\n\033[1mPlayer %i WON!!..\033[0m\nCongratulations!!..\n\n\n", player+1);
                        break;
                }

                if (blocked(player) == 1) {
                        printf("\nGame Over!..\n\033[1mPlayer %i WON!!..\033[0m\n\n\n", player+1);
                        break;
                }


        //Switch player
                (player == 1) ? (player = 0) : (player = 1);
        }

        return 0;
}
