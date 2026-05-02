#include "board.h"
#include "game/piece.h"

#include <cassert>
#include <iostream>
#include <sstream>

namespace Oxygen {
Board::Board()
    : Board("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1") {}

Board::Board(const std::string &fen) {
  std::stringstream ss(fen);

  std::string pieces;
  ss >> pieces;

  int rank = 7, file = 0;
  for (char c : pieces) {
    if (c == '/') {
      rank--;
      file = 0;
      continue;
    }

    if (isdigit(c)) {
      file += (c - '0');
      continue;
    }

    Color color = isupper(c) ? Color::White : Color::Black;
    PieceType type;
    switch (toupper(c)) {
    case 'K':
      type = PieceType::King;
      break;
    case 'Q':
      type = PieceType::Queen;
      break;
    case 'R':
      type = PieceType::Rook;
      break;
    case 'B':
      type = PieceType::Bishop;
      break;
    case 'N':
      type = PieceType::Knight;
      break;
    case 'P':
      type = PieceType::Pawn;
      break;
    default:
      assert(false && "Given character does not correspond to any piece");
    }

    m_board[rank][file] = Piece(type, color);
    file++;
  }
}
} // namespace Oxygen

std::ostream &operator<<(std::ostream &out, const Oxygen::Board &board) {
  for (int rank = 7; rank >= 0; rank--) {
    for (int file = 0; file < 8; file++) {
      if (board.m_board[rank][file].has_value()) {
        out << board.m_board[rank][file].value();
      } else {
        out << '.';
      }
    }
    out << '\n';
  }

  return out;
}
