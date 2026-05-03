#ifndef O_BOARD_H
#define O_BOARD_H

#include <optional>
#include <ostream>
#include <string>

#include "game/move.h"
#include "piece.h"

namespace Oxygen {
class Board;
}

std::ostream &operator<<(std::ostream &out, const Oxygen::Board &board);

namespace Oxygen {
class Board final {
public:
  Board();

  Board(const std::string &fen);

  ~Board() = default;

  std::optional<Piece> *operator[](unsigned int index) {
    return m_board[index];
  }

  const std::optional<Piece> &operator[](const Square &sq) const {
    return m_board[sq.rank][sq.file];
  }

  std::optional<Piece> &operator[](const Square &sq) {
    return m_board[sq.rank][sq.file];
  }

  const std::optional<Piece> *operator[](unsigned int index) const {
    return m_board[index];
  }

  Color get_turn() const { return m_turn; }

  std::optional<Square> get_en_passant_square() const { return m_en_passant; }

  UndoMove make_move(const Move &move);

  void undo_move(const UndoMove &undo);

private:
  std::optional<Piece> m_board[8][8];
  Color m_turn;
  std::optional<Square> m_en_passant;

  friend std::ostream & ::operator<<(std::ostream &out, const Board &board);
};
}; // namespace Oxygen

#endif
