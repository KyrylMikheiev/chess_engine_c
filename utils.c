#include <stdio.h>
#include <assert.h>

#include "utils.h"

Square allowed_square(Square square) {
	return square < SQUARES_AMOUNT;
}

BitBoard bit_mask_from(Square square) {
	assert(allowed_square(square));
	return ((BitBoard)1) << square;
}

void print_pieces(BitBoard bits, Piece piece) {
	for (Square s = SQUARES_AMOUNT; s > 0; s--) {
		BitBoard check = bit_mask_from(s - 1);
		if ((bits & check) == check) {
			fprintf(stdout, "%c ", piece);
		} else {
			fprintf(stdout, "- ");
		}
		if ((s - 1) % 8 == 0) {
			fprintf(stdout, "\n");
		}
	}
	fprintf(stdout, "\n");
}

void print_pieces_from_back(BitBoard bits, Piece piece) {
	for (Square s = 0; s < SQUARES_AMOUNT; s++) {
		if ((bits & 1) == 1) {
			fprintf(stdout, "%c ", piece);
		} else {
			fprintf(stdout, "- ");
		}
		bits >>= 1;
		if ((s + 1) % 8 == 0) {
			fprintf(stdout, "\n");
		}
	}
	fprintf(stdout, "\n");
}

Row allowed_row(Row row) {
	return row < ROWS_AMOUNT;
}

Column allowed_column(Column column) {
	return column < COLS_AMOUNT;
}

void set_square(BitBoard * board, Square square) {
	assert(allowed_square(square));
	*board |= bit_mask_from(square);
}

void remove_square(BitBoard * board, Square square) {
	assert(allowed_square(square));
	*board &= ~bit_mask_from(square);
}

int not_empty_square(BitBoard board, Square square) {
	BitBoard mask = bit_mask_from(square);
	return (board & mask) == mask;
}