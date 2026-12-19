#ifndef PAWN_H
#define PAWN_H

#include "utils.h"

#define PLAYERS_PAWNS_ROW 1
#define ENGINES_PAWNS_ROW 6

#define PLAYERS_PAWNS_DIR 1
#define ENGINES_PAWNS_DIR -1

#define SINGLE_PAWN_MOVE 1
#define DOUBLE_PAWN_MOVE 2

void set_pawns_rows(BitBoard * pawns, Row rank);
int allowed_pawn_direction(Direction dir);
int not_empty_square(BitBoard board, Square square);
int allowed_square_moves_for_pawn(uint8_t times);
void move_pawn(BitBoard * pawns, Square square, Direction dir, uint8_t times);
void double_pawn_move(BitBoard * pawns, Square square, Direction dir);
void single_pawn_move(BitBoard * pawns, Square square, Direction dir);

#endif