//hmw4

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

//I create a 9x9 board in dynamic memory

int **create_board(void)
{
    int **board;
    int i;
    int j;

    board = (int **) malloc(9 * sizeof(int *));
    if (board == NULL){
        return NULL;
    }    

    for (i = 0; i < 9; i=i+1) {
        board[i] = (int *) malloc(9 *sizeof(int));
        if (board[i] == NULL) {
            for (j = 0; j < i; j=j+1){
                free(board[j]);
            }    
            free(board);
            return NULL;
        }
        for (j = 0; j < 9; j=j+1){
            board[i][j] = 0;
        }    
    }
    return board;
}

//this gives the memory of the board back
void free_board(int **board)
{
    int i;

    for (i = 0; i < 9; i=i+1){
        free(board[i]);
    }    
    free(board);
}
//new board 
int **copy_board(int**board){
    int **copy;
    int i;
    int j;
    copy = create_board();
    if(copy == NULL){
        return NULL;
    }
    for( i=0;i<9;i=i+1){
        for(j=0;j<9;j=j+1){
            copy[i][j] = board[i][j];
        }
    }
    return copy;
}
//return 1 if there isn't any empty cell, otherwise 0
int board_is_full(int **board){
    int i;
    int j;
    for(i=0; i<9; i=i+1){
        for( j=0; j<9; j=j+1){
            if(board[i][j] == 0){
                return 0;
            }
        }
    }
    return 1;
}
//this prints the board, empty cells (0) are shown as a dot
void print_board(int **board)
{
    int i;
    int j;
    printf("    1 2 3   4 5 6   7 8 9\n");
    for (i = 0; i < 9; i=i+1) {
        printf("%d |", i + 1);
        for (j = 0; j < 9; j=j+1) {
            if (board[i][j] == 0){
                printf(" .");
            }else {
                printf(" %d", board[i][j]);
            }
            if (j % 3 == 2){
                printf(" |");
            }    
        }
        printf("\n");
        if (i % 3 == 2){
            printf("  ---------+-------+--------\n");
        }    
    }
}
int is_valid(int**board, int row, int column, int num){
    for (int i=0; i<9; i=i+1){
        if(i != column && board[row][i]==num){
            return 0;
        }
    }
    for(int j=0; j<9; j=j+1){
        
            if(j != row && board[j][column]==num){
                return 0;
            }
    }
    for(int i=(row/3)*3; i<(row/3)*3 +3; i=i+1){
        for(int j=(column/3)*3; j<(column/3)*3 +3; j=j+1){
            if(i != row && j != column && board[i][j]==num){
                return 0;
            }
        }
    }
    return 1;

}
int board_is_valid(int **board){
    for(int i=0; i<9; i=i+1){
        for(int j=0; j<9; j=j+1){
            if(board[i][j] != 0 && !is_valid(board, i, j, board[i][j])){
                return 0;
            }
        }
    }
    return 1;
}

//reads the puzzle file, 9 lines 9 digits in each line
//returns 1 if the file is correct otherwise 0
int read_puzzle(FILE *f, int **board)
{
    int i;
    int j;  
    char line[MAX_LEN];
    for (i = 0; i < 9; i=i+1) {
        if (fgets(line, MAX_LEN, f) == NULL){
            return 0;
        }  

        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) != 9){
            return 0;
        }    
        for (j = 0; j < 9; j=j+1) {
            if (line[j] < '0' || line[j] > '9'){
                return 0;
            }    
            board[i][j] = line[j] - '0';

        }
    }
    return board_is_valid(board);
}

int find_empty(int **board, int *row, int *column){
    for(int i=0; i<9; i=i+1){
        for(int j=0; j<9; j=j+1){
            if(board[i][j] == 0){
                *row = i;
                *column = j;
                return 1;
            }
        }
    }
    return 0;
}
int solve_puzzle(int **board){
    int row;
    int column;
    if(find_empty(board, &row, &column)== 0){
        return 1;
    }
    for(int num=1; num<=9; num=num+1){
        if(is_valid(board, row, column, num)== 1){
            board[row][column] = num;
            if(solve_puzzle(board)== 1){
                return 1;
                                
            }
            board[row][column] = 0;
        }
    }
    return 0;
}
int main(void){
    char name[MAX_LEN];
    char command[MAX_LEN];
    FILE *f;
    int **board;
    int **given;
    int r;
    int c;
    int v;

    while (1) {
        printf("Enter puzzle file name (empty line to exit): ");
        if (fgets(name, MAX_LEN, stdin) == NULL) {
            break;
        }
        name[strcspn(name, "\r\n")] = '\0';
        if (name[0] == '\0') {
            break;
        }

        f = fopen(name, "r");
        if (f == NULL) {
            printf("Error: cannot open file.\n");
            continue;
        }
        board = create_board();
        if (board == NULL) {
            printf("Error: out of memory.\n");
            fclose(f);
            return 1;
        }
        if (!read_puzzle(f, board)) {
            printf("Error: invalid puzzle file.\n");
            free_board(board);
            fclose(f);
            continue;
        }
        fclose(f);
        print_board(board);

        given = copy_board(board);
        if(given == NULL){
            printf("Error: out of memory.\n");
            free_board(board);
            return 1;
        }

        while (1) {
            printf("commands: r c v, s=solve, q=quit\n");
            printf("> ");
            if (fgets(command, MAX_LEN, stdin) == NULL) {
                break;
            }
            int len= strlen(command);
            if(len>0 && command[len-1]== '\n'){
                command[len-1]= '\0';
            }

            if (command[0] == 'q') {
                break;
            } else if (command[0] == 's') {
                if (solve_puzzle(given) == 1){
                    print_board(given);
                    printf("Solved by the program.\n");
                    break;
                } else {
                    printf("This puzzle has no solutions.\n");
                }
            } else if (sscanf(command, "%d %d %d", &r, &c, &v) == 3) {
                if (r < 1 || r > 9 || c < 1 || c > 9 || v < 0 || v > 9) {
                    printf("Row and column must be 1-9, value must be 0-9.\n");
                }else if( given[r-1][c-1]!= 0 ){
                    printf("This cell is given in the puzzle and cannot be changed.\n");
                } else if (v != 0 && !is_valid(board, r - 1, c - 1, v)) {
                    printf("Not allowed: this digit already appears in the row, column or box.\n");
                } else {
                    board[r - 1][c - 1] = v;
                    print_board(board);
                    if(board_is_full(board)){
                        printf("Congratulations! You solved the puzzle.\n");
                        break;
                    }
                }
            } else {
                printf("Unknown command.\n");
            }
        }
        free_board(given);
        free_board(board);
        break;
    }
    printf("Goodbye.\n");
    return 0;
}