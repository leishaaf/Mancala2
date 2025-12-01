#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "mancala.h"

// Initialize board
void init(struct Mancala* board){
    board->scoreA = 0;
    board->scoreB = 0;
    board->gameOver = 0;
    for(int i = 0; i < NUM_ROWS; i++){
        for(int j = 0; j < NUM_COLS; j++){
            board->board[i][j] = 5; // initial seeds
        }
    }
}

// Check if game over and collect remaining seeds
void gameOver(struct Mancala* board){
    int emptyA = 1;
    int emptyB = 1;
    for(int j = 0; j < NUM_COLS; j++){
        if(board->board[B_SIDE][j] != 0){ emptyB = 0; break; }
    }
    for(int j = 0; j < NUM_COLS; j++){
        if(board->board[A_SIDE][j] != 0){ emptyA = 0; break; }
    }
    if(emptyA || emptyB){
        if(emptyA){
            for(int j = 0; j < NUM_COLS; j++){
                board->scoreB += board->board[B_SIDE][j];
                board->board[B_SIDE][j] = 0;
            }
        }
        if(emptyB){
            for(int j = 0; j < NUM_COLS; j++){
                board->scoreA += board->board[A_SIDE][j];
                board->board[A_SIDE][j] = 0;
            }
        }
        board->gameOver = 1;
    }
}

// Handle capturing seeds
int handleCapture(struct Mancala* board, int* playerATurn, int* seedsToDrop, int* row, int* col){
    printf("Capture!!!\n");
    if(!*playerATurn){ // player B
        printf("empty. opting out of capturing. col %d\n", *col);
        if (board->board[A_SIDE][*col] == 0){ printf("empty. opting out of capturing. col %d\n", *col);return 0;}
        board->scoreB += board->board[A_SIDE][*col] + board->board[*row][*col];
        board->board[A_SIDE][*col] = 0;
    } else { // player A
        if (board->board[B_SIDE][*col] == 0){ printf("empty. opting out of capturing\n");return 0;} // don't want to capture if it's empty on the other side
        board->scoreA += board->board[B_SIDE][*col] + board->board[*row][*col];
        board->board[B_SIDE][*col] = 0;
    }
    board->board[*row][*col] = 0;
    return 1; // capture successful
}

// Calculate and perform a turn
//int *captureAt, int *extraTurnAt

int calculateTurn(struct Mancala* board, int playerATurn, int move, struct CapturePossibility *tempPos, struct ExtraPossibility *extraPos){
    int row, col;
    if(playerATurn){
        row = A_SIDE;
        col = move - 1;
    } else {
        row = B_SIDE;
        col = NUM_COLS - move;
    }
    // col =move;
    int seedsToDrop = board->board[row][col];
    if(seedsToDrop == 0){
        // printf("You chose an empty bin. Please choose again.\n");
        return playerATurn;
    }
    // printf("Seeds to drop: %d move: %d", seedsToDrop, move);
    board->board[row][col] = 0;
    while(seedsToDrop > 0){
        if(row == A_SIDE){
            col++;
            if(col > 5){
                if(playerATurn){ board->scoreA++; seedsToDrop--; }
                if(seedsToDrop == 0){
                    // printf("Extra turn!\n");
                    extraPos->extraPossible = 1;
                    extraPos->extraAt = move; // extra turn at this index for player A
                    // printf("returning\n");
                    return playerATurn;
                }
                row = B_SIDE;
                col = 5;
            }
        } else {
            col--;
            if(col < 0){
                if(!playerATurn){ board->scoreB++; seedsToDrop--; }
                if(seedsToDrop == 0)
                {
                    // printf("Extra turn!\n"); // extraTurnAt doesn't matter for opponent
                    return playerATurn;
                }
                row = A_SIDE;
                col = 0;
            }
        }
        if(seedsToDrop > 0){
            board->board[row][col]++;
            seedsToDrop--;
            if(seedsToDrop == 0 && ((playerATurn && row == A_SIDE) || (!playerATurn && row == B_SIDE)) && board->board[row][col] == 1){
                if (handleCapture(board, &playerATurn, &seedsToDrop, &row, &col)){
                    // printf("returned and can handle capture\n");
                    tempPos->capturePossible = 1;
                    tempPos->captureAt = move;
                    // ths method is used to measure if opponent or we can capture depending on context so always populate it correctly
                }else{
                    // printf("returned and couldn't handle capture. opting out of capturing\n");
                    tempPos->capturePossible = 0;
                    tempPos->captureAt = -1;
                }
                // if capture wasn't on an empty side for playerA
            }
        }
    }
    return playerATurn ? 0 : 1;
}

// Print current score
void printScore(struct Mancala* board){
    printf("Final Score:\n");
    printf("A: %d\n", board->scoreA);
    printf("B: %d\n", board->scoreB);
}

// Print the board
void printBoard(struct Mancala* board){
    printf("\n%6d%4d%4d%4d%4d%4d\n",6,5,4,3,2,1);
    printf("B:");
    for(int j = 0; j < NUM_COLS; j++){ printf("%4d", board->board[0][j]); }
    printf("\n");
    printf("%d%26c%4d\n", board->scoreB, ' ', board->scoreA);
    for(int j = 0; j < NUM_COLS; j++){
        if(j == 0) printf("%6d", board->board[1][j]);
        else printf("%4d", board->board[1][j]);
    }
    printf(" :A\n");
    printf("%6d%4d%4d%4d%4d%4d\n",1,2,3,4,5,6);
}

// --- AI Helper Functions ---
int currMoveEmpty(struct Mancala *board, int checkPlayerASide, int move){
    int row =0;
    if (checkPlayerASide){
        row = A_SIDE;
    }else{
        row = B_SIDE;
    }
    return (board->board[row][move] == 0);
}
int capturePossible(struct Mancala *board, int *move, int playerAturn){
    struct CapturePossibility capPos = {.capturePossible = 0, .captureAt = -1}; // initialize
    struct ExtraPossibility extraPos = {.extraPossible = 0, .extraAt = -1};
    for(int j = 0; j < NUM_COLS; j++){
        if (playerAturn){
            if (board->board[A_SIDE][j] == 0){continue;}
        }else{
            if (board->board[B_SIDE][j] == 0){continue;}
        }
        struct Mancala mockBoard = *board; // makes a copy of the current board
        struct CapturePossibility tempPos = {.capturePossible = 0, .captureAt = -1};
        if (playerAturn)
        {
            calculateTurn(&mockBoard, playerAturn, j + 1, &tempPos, &extraPos); // send the current index to see if a capture is possible
        }else{
            calculateTurn(&mockBoard, playerAturn, NUM_COLS - j, &tempPos, &extraPos); // send the current index to see if a capture is possible
        }
        if (tempPos.capturePossible){
            if (currMoveEmpty(board,playerAturn == 1 ? 0 : 1, tempPos.captureAt))
            capPos = tempPos; // copy all the info from temp possibility to return type possibility
            break;
        }
    }
    if (capPos.captureAt >= 0 && capPos.capturePossible){
        // printf("capturing, can capture if chose move %d\n", capPos.captureAt);
        *move = capPos.captureAt;
        return 1;
    }
    // printf("\n cant capture\n");
    return 0;; // return 0;
}


int extraTurnPossible(struct Mancala *board, int *move){
    struct CapturePossibility capPos = {.capturePossible = 0, .captureAt = -1}; // initialize
    struct ExtraPossibility extraPos = {.extraPossible = 0, .extraAt = -1};
    for(int j = 0; j < NUM_COLS; j++){
        struct Mancala mockBoard = *board; // makes a copy of the current board
        struct ExtraPossibility tempExtraPos = {.extraPossible = 0, .extraAt = -1};
        calculateTurn(&mockBoard, 1, j + 1, &capPos, &tempExtraPos); // send the current index to see if a capture is possible
        if (tempExtraPos.extraPossible){
            if (currMoveEmpty(board,1, tempExtraPos.extraAt)){continue;}
            extraPos = tempExtraPos;
            break;
        }
    }
    if (extraPos.extraAt >= 0 && extraPos.extraPossible){
        *move = extraPos.extraAt; //
        return 1; // true
    }
    return extraPos.extraPossible; // return 0;
}

void choseSafestOption(struct Mancala *board, int *move){
    // want to find a way that we can set ourselves up for captures
    // REQUIRED: "computer strategy should look for the possibility of a capture by opponent"
    if (capturePossible(board, move, 0)){ // send as if it was playerB's turn since we're checking their moves
        return 1;
    }
    // return 0; // placeholder
}
// Make play for Player A (computer)
int makePlay(struct Mancala *board){
    printf("in make plan for Player A (computer)\n");
    int move = 0;
    if (capturePossible(board, &move, 1)){
        printf("Player A can capture! Chose move %d\n", move);
    }else if (extraTurnPossible(board, &move)){
        printf("Player A can get an extra turn! Chose move %d\n", move);
    }else {
        if (choseSafestOption(board, &move))
        {
            printf("player B can capture, chosing %d to prevent it.\n", move);
        }else{
            int validMove = 0;
            while(!validMove){
                printf("No capture possible. Enter a move 1-6 for Player A: \n");
                char line[10];
                if(fgets(line, sizeof(line), stdin) != NULL){
                    if(sscanf(line, "%d", &move) == 1){
                        int col = move - 1;
                        if(move >= 1 && move <= 6){
                            if(board->board[A_SIDE][col] == 0){
                                printf("That bin is empty. Pick another.\n");
                            } else {
                                validMove = 1; // good move
                            }
                        } else {
                            printf("Invalid move. Enter 1-6.\n");
                        }
                    } else {
                        printf("Invalid input.\n");
                    }
                }
            }
        }
    }

    printf("AI (Player A) chose move %d\n", move);
    return move;
}

// Switch turns (human vs computer)
int switchTurns(struct Mancala* board, int playerATurn){
    int move;
    int result;
    if(playerATurn){
        // Player A: computer
        printf("Player A (computer) is making a move...\n");
        move = makePlay(board);
        struct CapturePossibility capPos = {.capturePossible = 0, .captureAt = -1}; // initialize
        struct ExtraPossibility extraPos = {.extraPossible = 0, .extraAt = -1};
        playerATurn = calculateTurn(board, playerATurn, move, &capPos, &extraPos);
        printBoard(board);
    } else {
        // Player B: human
        do {
            printf("Player B, make a play! Enter a digit 1-6 for nonempty bin: ");
            result = scanf("%d", &move);
            if(result == EOF){
                printScore(board);
                _Exit(1);
            } else if(result != 1){
                printf("Invalid input.\n");
                char ch; while((ch=getchar())!='\n'&&ch!=EOF);
            } else if(move >= 1 && move <= 6){
                struct CapturePossibility capPos = {.capturePossible = 0, .captureAt = -1}; // initialize https://en.cppreference.com/w/c/language/struct_initialization.html
                struct ExtraPossibility extraPos = {.extraPossible = 0, .extraAt = -1};
                playerATurn = calculateTurn(board, playerATurn, move, &capPos, &extraPos);
                printBoard(board);
            } else {
                printf("Invalid move. Enter 1-6.\n");
            }
        } while(result != 1 || move < 1 || move > 6);
    }

    return playerATurn;
}

// Main function
int main(){
    srand(time(NULL));
    struct Mancala board;
    init(&board);
    int playerATurn = 1; // Player A (computer) goes first
    printBoard(&board);

    while(!board.gameOver){
        playerATurn = switchTurns(&board, playerATurn);
        gameOver(&board);
    }

    printf("Final Board:\n");
    printBoard(&board);
    printScore(&board);

    return 0;
}