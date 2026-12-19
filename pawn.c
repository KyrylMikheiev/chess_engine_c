#include <stdint.h>
#include <assert.h>

#include "pawn.h"
#include "utils.h"

void set_pawns_rows(BitBoard * pawns, Row rank) {
	// TODO: make it O(1) (set a number directly instead of using bit mask)
	for (int i = 0; i < COLS_AMOUNT; i++) {
		*pawns |= bit_mask_from(i + rank * COLS_AMOUNT);
	}
}

int allowed_pawn_direction(Direction dir) {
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
	assert(allowed_pawn_direction(dir));
	assert(not_empty_square(*pawns, square));
	assert(allowed_square_moves_for_pawn(times));

	remove_square(pawns, square);
	set_square(pawns, square + dir * COLS_AMOUNT * times);
}

void double_pawn_move(BitBoard * pawns, Square square, Direction dir) {
	move_pawn(pawns, square, dir, DOUBLE_PAWN_MOVE);
}
void single_pawn_move(BitBoard * pawns, Square square, Direction dir) {
	move_pawn(pawns, square, dir, SINGLE_PAWN_MOVE);
}