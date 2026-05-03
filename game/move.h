#ifndef O_MOVE_H
#define O_MOVE_H

#include "game/piece.h"
#include <optional>
#include <ostream>

namespace Oxygen {
struct Square final {
  Square() = delete;

  Square(const int rank, const int file);

  ~Square() = default;

  bool operator==(const Square &sq) const;

  bool operator!=(const Square &sq) const;

  bool is_valid() const;

  int rank, file;
};

struct Move final {
  Move() = delete;

  Move(const Square &from, const Square &to);

  ~Move() = default;

  Square from, to;
};

struct UndoMove final {
  UndoMove() = delete;

  UndoMove(const Square &from, const Square &to);

  ~UndoMove() = default;

  Square from, to;
  std::optional<Piece> captured_piece;
  std::optional<Square> en_passant;
};

} // namespace Oxygen

std::ostream &operator<<(std::ostream &out, const Oxygen::Square &sq);

std::ostream &operator<<(std::ostream &out, const Oxygen::Move &mv);

#endif
