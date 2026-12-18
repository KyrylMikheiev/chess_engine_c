#include <stdint.h>
#include <assert.h>
#include <stdio.h>

#define TRUE 1
#define FALSE 0

#define PLAYERS_PAWNS_ROW 1
#define ENGINES_PAWNS_ROW 6

#define MAX_TILE 63
#define MAX_ROW 7
#define MAX_COL MAX_ROW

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

BitBoard bit_mask(Square square) {
	return ((BitBoard)1) << square;
}

void print_bits() {
	
}

Square allowed_square(Square square) {
	return square >= 0 && square <= MAX_TILE;
}

Row allowed_row(Row row) {
	return row >= 0 && row <= MAX_ROW;
}

Column allowed_column(Column column) {
	return column >= 0 && column <= MAX_COL;
}

void set_square(BitBoard * board, Square square) {
	assert(allowed_square(square));
	*board |= bit_mask(square);
}

void set_pawns_rows(BitBoard * pawns, Row rank) {
	for (int i = 0; i < 8; i++) {
		*pawns |= bit_mask(i + rank);
	}
}

void main(void) {
	BitBoard players_pawns = 0;
	BitBoard engines_pawns = 0;

	set_pawns_rows(&players_pawns, PLAYERS_PAWNS_ROW);
	set_pawns_rows(&engines_pawns, ENGINES_PAWNS_ROW);

	print_bits(players_pawns);
	print_bits(engines_pawns);

	return 0;
}
