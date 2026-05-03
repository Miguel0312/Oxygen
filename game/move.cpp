#include "move.h"
#include <cassert>

namespace Oxygen {
Square::Square(const int rank, const int file) : rank(rank), file(file) {}

bool Square::operator==(const Square &sq) const {
  return sq.rank == rank && sq.file == file;
}

bool Square::operator!=(const Square &sq) const { return !((*this) == sq); }

bool Square::is_valid() const {
  return rank >= 0 && rank < 8 && file >= 0 && file < 8;
}

Move::Move(const Square &from, const Square &to) : from(from), to(to) {}

UndoMove::UndoMove(const Square &from, const Square &to) : from(from), to(to) {}
} // namespace Oxygen

std::ostream &operator<<(std::ostream &out, const Oxygen::Square &sq) {
  assert(sq.is_valid() && "Square must be valid in order to be printed");

  out << static_cast<char>('a' + sq.file) << (sq.rank + 1);

  return out;
}

std::ostream &operator<<(std::ostream &out, const Oxygen::Move &mv) {
  out << mv.from << mv.to;
  return out;
}
