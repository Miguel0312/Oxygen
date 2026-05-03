#include "piece.h"

namespace Oxygen {
Piece::Piece(PieceType type, Color color) : type(type), color(color) {}

bool Piece::operator==(const Piece &piece) const {
  return type == piece.type && color == piece.color;
}
} // namespace Oxygen

std::ostream &operator<<(std::ostream &out, const Oxygen::Piece &piece) {
  char c = '?';
  switch (piece.type) {
  case Oxygen::PieceType::King:
    c = 'K';
    break;
  case Oxygen::PieceType::Queen:
    c = 'Q';
    break;
  case Oxygen::PieceType::Rook:
    c = 'R';
    break;
  case Oxygen::PieceType::Bishop:
    c = 'B';
    break;
  case Oxygen::PieceType::Knight:
    c = 'N';
    break;
  case Oxygen::PieceType::Pawn:
    c = 'P';
    break;
  }

  if (piece.color == Oxygen::Color::Black) {
    c = tolower(c);
  }

  out << c;

  return out;
}
