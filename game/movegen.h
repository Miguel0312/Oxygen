#ifndef O_MOVEGEN_H
#define O_MOVEGEN_H

#include <vector>

#include "game/board.h"
#include "game/move.h"

namespace Oxygen {
std::vector<Move> generate_moves(Board &board);

std::vector<Move> generate_king_moves(const Board &board, const Square &from);

std::vector<Move> generate_queen_moves(const Board &board, const Square &from);

std::vector<Move> generate_rook_moves(const Board &board, const Square &from);

std::vector<Move> generate_bishop_moves(const Board &board, const Square &from);

std::vector<Move> generate_knight_moves(const Board &board, const Square &from);

std::vector<Move> generate_pawn_moves(const Board &board, const Square &from);

bool is_under_attack(const Board &board, const Square &sq, Color attacker);

unsigned int perft(Board &board, int depth, bool verbose = false);
} // namespace Oxygen

#endif
