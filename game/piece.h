#ifndef O_PIECE_H
#define O_PIECE_H

#include <ostream>

namespace Oxygen {
enum class PieceType { King, Queen, Rook, Bishop, Knight, Pawn };

enum class Color { White, Black };

struct Piece final {
public:
  Piece() = delete;

  Piece(PieceType type, Color color);

  ~Piece() = default;

  bool operator==(const Piece &piece) const;

  PieceType type;
  Color color;
};

} // namespace Oxygen

std::ostream &operator<<(std::ostream &out, const Oxygen::Piece &piece);

#endif
