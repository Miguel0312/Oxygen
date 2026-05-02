#ifndef O_BOARD_H
#define O_BOARD_H

#include <optional>
#include <ostream>
#include <string>

#include "piece.h"

namespace Oxygen {
class Board;
}

std::ostream &operator<<(std::ostream &out, const Oxygen::Board &board);

namespace Oxygen {
class Board {
public:
  Board();

  Board(const std::string &fen);

  ~Board() = default;

private:
  std::optional<Piece> m_board[8][8];

  friend std::ostream & ::operator<<(std::ostream &out, const Board &board);
};
}; // namespace Oxygen

#endif
