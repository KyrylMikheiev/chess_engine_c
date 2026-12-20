#include "utils.h"
#include "pawn.h"

int main(void) {
	BitBoard players_pawns = 0;
	BitBoard engines_pawns = 0;

	set_pawns_rows(&engines_pawns, ENGINES_PAWNS_ROW);
	set_pawns_rows(&players_pawns, PLAYERS_PAWNS_ROW);

	single_pawn_move(&engines_pawns, COLS_AMOUNT * ENGINES_PAWNS_ROW + 1, ENGINES_PAWNS_DIR);
	double_pawn_move(&players_pawns, COLS_AMOUNT * PLAYERS_PAWNS_ROW + 2, PLAYERS_PAWNS_DIR);

	print_pieces(engines_pawns, PAWN);
	print_pieces_from_back(engines_pawns, PAWN);
	print_pieces(players_pawns, PAWN);
	print_pieces_from_back(players_pawns, PAWN);

	return 0;
}
