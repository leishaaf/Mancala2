
// include file for mancala project
#ifndef MANCALA_H
#define MANCALA_H
#define NUM_ROWS 2
#define NUM_COLS 6
#define A_SIDE 1
#define B_SIDE 0
#define MOVE_OPTIONS 2
#define EXTRA_TURN_INDEX 1
#define CAPTURE_INDEX 0


struct Mancala {
    int scoreA;
    int scoreB;
    int board[NUM_ROWS][NUM_COLS]; // to represent the bins
    int gameOver;
};
struct CapturePossibility{
    int captureAt;
    int capturePossible;
};
struct ExtraPossibility{
    int extraAt;
    int extraPossible;
};

void init(struct Mancala* board);
int calculateTurn(struct Mancala* board, int playerATurn, int move, struct CapturePossibility * capPos, struct ExtraPossibility *extraPos);
void printScore(struct Mancala* board);
void printBoard(struct Mancala* board);
int switchTurns(struct Mancala* board, int playerATurn);
void gameOver(struct Mancala* board);
int handleCapture(struct Mancala* board, int* playerATurn, int* seedsToDrop, int* row, int* col);

#endif // guards