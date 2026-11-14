/*
 * Problem 06 - Minimax with Alpha-Beta Pruning (AI: adversarial search)
 *
 * Given a Tic-Tac-Toe position where it is X's turn, find the best move
 * for X assuming O also plays perfectly. Then let the AI play a full
 * game against itself from the empty board (perfect play -> draw).
 *
 * Scoring from X's point of view:
 *   X wins  -> +10 - depth   (prefer faster wins)
 *   O wins  -> -10 + depth   (prefer slower losses)
 *   draw    ->  0
 *
 * Alpha-beta prunes branches that cannot change the final decision,
 * giving the same answer as plain minimax while visiting fewer nodes.
 *
 * Time:  O(b^d) worst case, ~O(b^(d/2)) with good move ordering
 *
 * Build: gcc -Wall -O2 solution.c -o solution
 */
#include <stdio.h>

static long nodes_visited = 0;

static char winner(const char b[9])
{
    static const int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},   /* rows */
        {0,3,6},{1,4,7},{2,5,8},   /* columns */
        {0,4,8},{2,4,6}            /* diagonals */
    };
    for (int i = 0; i < 8; i++) {
        char a = b[lines[i][0]];
        if (a != ' ' && a == b[lines[i][1]] && a == b[lines[i][2]])
            return a;
    }
    return 0;
}

static int board_full(const char b[9])
{
    for (int i = 0; i < 9; i++) if (b[i] == ' ') return 0;
    return 1;
}

static int minimax(char b[9], int depth, int maximizing, int alpha, int beta)
{
    nodes_visited++;
    char w = winner(b);
    if (w == 'X') return 10 - depth;
    if (w == 'O') return depth - 10;
    if (board_full(b)) return 0;

    if (maximizing) {                          /* X's turn */
        int best = -1000;
        for (int i = 0; i < 9; i++) {
            if (b[i] != ' ') continue;
            b[i] = 'X';
            int score = minimax(b, depth + 1, 0, alpha, beta);
            b[i] = ' ';
            if (score > best) best = score;
            if (best > alpha) alpha = best;
            if (alpha >= beta) break;          /* beta cut-off */
        }
        return best;
    } else {                                   /* O's turn */
        int best = 1000;
        for (int i = 0; i < 9; i++) {
            if (b[i] != ' ') continue;
            b[i] = 'O';
            int score = minimax(b, depth + 1, 1, alpha, beta);
            b[i] = ' ';
            if (score < best) best = score;
            if (best < beta) beta = best;
            if (alpha >= beta) break;          /* alpha cut-off */
        }
        return best;
    }
}

/* returns the index (0-8) of the best move for `player` */
static int best_move(char b[9], char player)
{
    int maximizing = (player == 'X');
    int best_idx = -1;
    int best_score = maximizing ? -1000 : 1000;

    for (int i = 0; i < 9; i++) {
        if (b[i] != ' ') continue;
        b[i] = player;
        int score = minimax(b, 0, !maximizing, -1000, 1000);
        b[i] = ' ';
        if ((maximizing && score > best_score) || (!maximizing && score < best_score)) {
            best_score = score;
            best_idx = i;
        }
    }
    return best_idx;
}

static void print_board(const char b[9])
{
    for (int r = 0; r < 3; r++) {
        printf("   %c | %c | %c\n", b[r*3], b[r*3+1], b[r*3+2]);
        if (r < 2) printf("  ---+---+---\n");
    }
    printf("\n");
}

int main(void)
{
    /* Part 1: puzzle position, X to move */
    char puzzle[9] = {
        'X', 'O', 'X',
        ' ', 'O', ' ',
        ' ', ' ', ' ',
    };
    printf("Puzzle (X to move):\n");
    print_board(puzzle);
    nodes_visited = 0;
    int mv = best_move(puzzle, 'X');
    printf("Best move for X: cell %d (row %d, col %d)  [%ld nodes searched]\n\n",
           mv, mv / 3, mv % 3, nodes_visited);

    /* Part 2: AI vs AI from an empty board */
    char b[9] = {' ',' ',' ',' ',' ',' ',' ',' ',' '};
    char turn = 'X';
    printf("AI vs AI (perfect play):\n\n");
    while (!winner(b) && !board_full(b)) {
        int m = best_move(b, turn);
        b[m] = turn;
        turn = (turn == 'X') ? 'O' : 'X';
    }
    print_board(b);
    char w = winner(b);
    if (w) printf("Result: %c wins\n", w);
    else   printf("Result: draw (as expected with perfect play)\n");
    return 0;
}
