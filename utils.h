#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

#define TRUE 1
#define FALSE 0

#define SQUARES_AMOUNT 64
#define ROWS_AMOUNT 8
#define COLS_AMOUNT ROWS_AMOUNT

typedef int8_t Direction;
typedef enum PieceChar {
	PAWN = 'p',
	ROOK = 'r',
	KNIGHT = 'n',
	BISHOP = 'b',
	QUEEN = 'q',
	KING = 'k'
} Piece;

typedef uint64_t BitBoard;
typedef uint8_t Square;

/** horizontal lines */
typedef uint8_t Row;

/** vertical lines */
typedef uint8_t Column;

/**
 * @brief
 * [0] - is game running
 * [1] - white's/black's turn (1 - white's, 0 - black's)
 * [2] - white win
 * [3] - black win
 * [4] - draw
 * [5] - white allowed to castle
 * [6] - black allowed to castle
 * [7] -
 * comments:
 * - is game running is not need if we store result of wining and draws
 * - these fields probably dont belong to game state anyways
 * - check if castling in both directions for each color is allowed
 * - check if last move was double move pawn and where to easily identify if en passant is allowed
 *
 * other points from last implemenation:
 * - in check?
 * - how many checks?
 * - pins
 * - checkmate
 * - stalemate
 *
 * - make the engine vesasquare and dont make king a static figure which can be placed only on (0, 4) or (7, 4)
 * 		--> (useful for chess960 ig)
 */
typedef uint8_t GameState;

Square allowed_square(Square square);
BitBoard bit_mask_from(Square square);
void print_pieces(BitBoard bits, Piece piece);
void print_pieces_from_back(BitBoard bits, Piece piece);
Row allowed_row(Row row);
Column allowed_column(Column column);
void set_square(BitBoard * board, Square square);
void remove_square(BitBoard * board, Square square);
int not_empty_square(BitBoard board, Square square);

#endif