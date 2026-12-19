#include <stdint.h>
#include <assert.h>
#include <stdio.h>

#define TRUE 1
#define FALSE 0

#define PLAYERS_PAWNS_ROW 1
#define ENGINES_PAWNS_ROW 6

#define PLAYERS_PAWNS_DIR 1
#define ENGINES_PAWNS_DIR -1

#define SINGLE_PAWN_MOVE 1
#define DOUBLE_PAWN_MOVE 2

#define MAX_SQUARE 64
#define MAX_ROW 8
#define MAX_COL MAX_ROW

typedef int8_t Direction;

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

Square allowed_square(Square square) {
	return square < MAX_SQUARE;
}

BitBoard bit_mask_from(Square square) {
	assert(allowed_square(square));
	return ((BitBoard)1) << square;
}

void print_bits(BitBoard bits) {
	for (Square s = MAX_SQUARE; s > 0; s--) {
		BitBoard check = bit_mask_from(s - 1);
		if ((bits & check) == check) {
			fprintf(stdout, "1");
		} else {
			fprintf(stdout, "0");
		}
		if ((s - 1) % 8 == 0) {
			fprintf(stdout, "\n");
		}
	}
	fprintf(stdout, "\n");
}

void print_bits_from_back(BitBoard bits) {
	for (Square s = 0; s < MAX_SQUARE; s++) {
		if ((bits & 1) == 1) {
			fprintf(stdout, "1");
		} else {
			fprintf(stdout, "0");
		}
		bits >>= 1;
		if ((s + 1) % 8 == 0) {
			fprintf(stdout, "\n");
		}
	}
	fprintf(stdout, "\n");
}

Row allowed_row(Row row) {
	return row < MAX_ROW;
}

Column allowed_column(Column column) {
	return column < MAX_COL;
}

void set_square(BitBoard * board, Square square) {
	assert(allowed_square(square));
	*board |= bit_mask_from(square);
}

void remove_square(BitBoard * board, Square square) {
	assert(allowed_square(square));
	*board &= ~bit_mask_from(square);
}

void set_pawns_rows(BitBoard * pawns, Row rank) {
	//TODO: make it O(1) (set a number directly instead of using bit mask)
	for (int i = 0; i < MAX_COL; i++) {
		*pawns |= bit_mask_from(i + rank * MAX_COL);
	}
}

int allowed_direction(Direction dir) {
	return dir == PLAYERS_PAWNS_DIR || dir == ENGINES_PAWNS_DIR;
}

int not_empty_square(BitBoard board, Square square) {
	BitBoard mask = bit_mask_from(square);
	return (board & mask) == mask;
}

int allowed_square_moves_for_pawn(uint8_t times) {
	return times == SINGLE_PAWN_MOVE || times == DOUBLE_PAWN_MOVE;
}

void move_pawn(BitBoard * pawns, Square square, Direction dir, uint8_t times) {
	assert(allowed_direction(dir));
	assert(not_empty_square(*pawns, square));
	assert(allowed_square_moves_for_pawn(times));

	remove_square(pawns, square);
	set_square(pawns, square + dir * MAX_COL * times);
}

void double_pawn_move(BitBoard * pawns, Square square, Direction dir) {
	move_pawn(pawns, square, dir, DOUBLE_PAWN_MOVE);
}
void single_pawn_move(BitBoard * pawns, Square square, Direction dir) {
	move_pawn(pawns, square, dir, SINGLE_PAWN_MOVE);
}

int main(void) {
	BitBoard players_pawns = 0;
	BitBoard engines_pawns = 0;

	set_pawns_rows(&engines_pawns, ENGINES_PAWNS_ROW);
	set_pawns_rows(&players_pawns, PLAYERS_PAWNS_ROW);

	single_pawn_move(&engines_pawns, 8*ENGINES_PAWNS_ROW + 1, ENGINES_PAWNS_DIR);
	double_pawn_move(&players_pawns, 8*PLAYERS_PAWNS_ROW + 2, PLAYERS_PAWNS_DIR);

	print_bits(engines_pawns);
	print_bits_from_back(engines_pawns);
	print_bits(players_pawns);
	print_bits_from_back(players_pawns);

	return 0;
}
