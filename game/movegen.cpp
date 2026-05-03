#include "movegen.h"

#include <algorithm>
#include <iostream>

#include "game/piece.h"

namespace Oxygen {
std::vector<Move> generate_moves(Board &board) {
  std::vector<Move> moves;

  for (int rank = 0; rank < 8; rank++) {
    for (int file = 0; file < 8; file++) {
      const auto &piece_opt = board[rank][file];
      if (!piece_opt) {
        continue;
      }

      const Piece &piece = piece_opt.value();

      if (piece.color != board.get_turn()) {
        continue;
      }

      Square from(rank, file);

      std::vector<Move> new_moves;

      switch (piece.type) {
      case PieceType::King:
        new_moves = generate_king_moves(board, from);
        break;
      case PieceType::Queen:
        new_moves = generate_queen_moves(board, from);
        break;
      case PieceType::Rook:
        new_moves = generate_rook_moves(board, from);
        break;
      case PieceType::Bishop:
        new_moves = generate_bishop_moves(board, from);
        break;
      case PieceType::Knight:
        new_moves = generate_knight_moves(board, from);
        break;
      case PieceType::Pawn:
        new_moves = generate_pawn_moves(board, from);
        break;
      }

      moves.insert(moves.end(), new_moves.begin(), new_moves.end());
    }
  }

  Square king_position(-1, -1);
  for (int rank = 0; rank < 8; rank++) {
    for (int file = 0; file < 8; file++) {
      if (board[rank][file] && board[rank][file].value() ==
                                   Piece(PieceType::King, board.get_turn())) {
        king_position = Square(rank, file);
      }
    }
  }

  Color attacker =
      (board.get_turn() == Color::White ? Color::Black : Color::White);

  moves.erase(
      std::remove_if(moves.begin(), moves.end(),
                     [&](const Move &mv) {
                       UndoMove undo = board.make_move(mv);
                       bool ans = false;
                       if (board[mv.to].value().type != PieceType::King) {
                         ans = is_under_attack(board, king_position, attacker);
                       } else {
                         ans = is_under_attack(board, mv.to, attacker);
                       }

                       board.undo_move(undo);
                       return ans;
                     }),
      moves.end());

  return moves;
}

int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1};
int dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};
int dx_knight[8] = {2, 2, -2, -2, 1, 1, -1, -1};
int dy_knight[8] = {1, -1, 1, -1, 2, -2, 2, -2};

std::vector<Move> generate_king_moves(const Board &board, const Square &from) {
  std::vector<Move> moves;

  Color color = board.get_turn();

  for (int i = 0; i < 8; i++) {
    Square to(from.rank + dy[i], from.file + dx[i]);
    if (!to.is_valid() || (board[to] && board[to].value().color == color)) {
      continue;
    }

    moves.emplace_back(from, to);
  }

  return moves;
}

std::vector<Move> generate_queen_moves(const Board &board, const Square &from) {
  auto moves_rook = generate_rook_moves(board, from);
  auto moves_bishop = generate_bishop_moves(board, from);

  moves_rook.insert(moves_rook.end(), moves_bishop.begin(), moves_bishop.end());

  return moves_rook;
}

std::vector<Move> generate_rook_moves(const Board &board, const Square &from) {
  std::vector<Move> moves;

  Color color = board.get_turn();

  for (int i = 0; i < 4; i++) {
    Square to(from.rank + dy[i], from.file + dx[i]);
    while (to.is_valid() && !board[to]) {
      moves.emplace_back(from, to);
      to.rank += dy[i];
      to.file += dx[i];
    }

    if (to.is_valid() && board[to].value().color != color) {
      moves.emplace_back(from, to);
    }
  }

  return moves;
}

std::vector<Move> generate_bishop_moves(const Board &board,
                                        const Square &from) {
  std::vector<Move> moves;

  Color color = board.get_turn();

  for (int i = 4; i < 8; i++) {
    Square to(from.rank + dy[i], from.file + dx[i]);
    while (to.is_valid() && !board[to]) {
      moves.emplace_back(from, to);
      to.rank += dy[i];
      to.file += dx[i];
    }

    if (to.is_valid() && board[to].value().color != color) {
      moves.emplace_back(from, to);
    }
  }

  // std::cout << from << ' ' << moves.size() << std::endl;
  return moves;
}

std::vector<Move> generate_knight_moves(const Board &board,
                                        const Square &from) {
  std::vector<Move> moves;

  Color color = board.get_turn();

  for (int i = 0; i < 8; i++) {
    Square to(from.rank + dy_knight[i], from.file + dx_knight[i]);
    if (!to.is_valid() || (board[to] && board[to].value().color == color)) {
      continue;
    }

    moves.emplace_back(from, to);
  }

  return moves;
}

std::vector<Move> generate_pawn_moves(const Board &board, const Square &from) {
  std::vector<Move> moves;

  Color color = board[from].value().color;
  int dy = color == Color::White ? +1 : -1;
  int num = (from.rank - dy) % 7 == 0 ? 2 : 1;

  for (int i = 1; i <= num; i++) {
    Square to(from.rank + dy * i, from.file);
    if (board[to]) {
      break;
    }

    moves.emplace_back(from, to);
  }

  for (int dx = -1; dx <= 1; dx += 2) {
    Square to(from.rank + dy, from.file + dx);

    if (!to.is_valid() || ((!board[to] || board[to].value().color == color) &&
                           (to != board.get_en_passant_square()))) {
      continue;
    }

    moves.emplace_back(from, to);
  }

  return moves;
}

unsigned int perft(Board &board, int depth, bool verbose) {
  if (depth == 0) {
    return 1;
  }

  auto moves = generate_moves(board);

  if (depth == 1 && !verbose) {
    return moves.size();
  }

  unsigned int ans = 0;
  for (Move &mv : moves) {
    UndoMove undo = board.make_move(mv);

    unsigned int delta = perft(board, depth - 1);
    ans += delta;

    board.undo_move(undo);

    if (verbose) {
      std::cout << mv << ": " << delta << '\n';
    }
  }

  return ans;
}

bool is_under_attack(const Board &board, const Square &sq, Color attacker) {
  for (int i = 0; i < 8; i++) {
    Square origin(sq.rank + dy[i], sq.file + dx[i]);
    while (origin.is_valid() && !board[origin]) {
      origin.rank += dy[i];
      origin.file += dx[i];
    }

    if (!origin.is_valid() || board[origin].value().color != attacker) {
      continue;
    }

    bool attacking = false;
    switch (board[origin].value().type) {
    case PieceType::King:
      attacking =
          origin.rank - dy[i] == sq.rank && origin.file - dx[i] == sq.file;
      break;
    case PieceType::Queen:
      attacking = true;
      break;
    case PieceType::Rook:
      attacking = dx[i] == 0 || dy[i] == 0;
      break;
    case PieceType::Bishop:
      attacking = dx[i] != 0 && dy[i] != 0;
      break;
    case PieceType::Knight:
      attacking = false;
      break;
    case PieceType::Pawn:
      attacking =
          dx[i] != 0 && (dy[i] == (attacker == Color::White ? -1 : 1)) &&
          origin.rank - dy[i] == sq.rank && origin.file - dx[i] == sq.file;
      break;
    }

    if (attacking) {
      return true;
    }
  }

  for (int i = 0; i < 8; i++) {
    Square origin(sq.rank + dy_knight[i], sq.file + dx_knight[i]);

    if (origin.is_valid() && board[origin] &&
        board[origin].value() == Piece(PieceType::Knight, attacker)) {
      return true;
    }
  }

  return false;
}

} // namespace Oxygen
