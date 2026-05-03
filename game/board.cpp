#include "board.h"
#include "game/move.h"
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
    PieceType type = PieceType::Pawn;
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

  assert(rank == 0 && file == 8 && "Wrong number of pieces/squares in FEN");

  char turn;
  ss >> turn;

  std::string castle;
  ss >> castle;

  std::string en_passant;
  ss >> en_passant;

  if (en_passant != "-") {
    m_en_passant = Square(en_passant[1] - '1', en_passant[0] - 'a');
    std::cout << m_en_passant.value() << std::endl;
  }

  m_turn = turn == 'w' ? Color::White : Color::Black;
}

UndoMove Board::make_move(const Move &move) {
  UndoMove undo(move.from, move.to);
  undo.captured_piece = (*this)[move.to];
  undo.en_passant = m_en_passant;

  (*this)[move.to].swap((*this)[move.from]);
  (*this)[move.from].reset();

  if (move.to == m_en_passant &&
      (*this)[move.to].value().type == PieceType::Pawn) {
    undo.captured_piece = m_board[move.from.rank][move.to.file];
    m_board[move.from.rank][move.to.file].reset();
  }

  m_turn = m_turn == Color::White ? Color::Black : Color::White;

  if ((*this)[move.to].value().type == PieceType::Pawn &&
      std::abs(move.to.rank - move.from.rank) == 2) {
    m_en_passant = Square((move.to.rank + move.from.rank) / 2, move.to.file);
  } else {
    m_en_passant.reset();
  }

  return undo;
}

void Board::undo_move(const UndoMove &undo) {
  (*this)[undo.from].swap((*this)[undo.to]);

  m_turn = m_turn == Color::White ? Color::Black : Color::White;
  m_en_passant = undo.en_passant;

  if (undo.to == undo.en_passant && undo.captured_piece) {
    (*this)[Square(undo.from.rank, undo.to.file)] = undo.captured_piece;
  } else {
    (*this)[undo.to] = undo.captured_piece;
  }
}
} // namespace Oxygen

std::ostream &operator<<(std::ostream &out, const Oxygen::Board &board) {
  for (int rank = 7; rank >= 0; rank--) {
    for (int file = 0; file < 8; file++) {
      if (board.m_board[rank][file]) {
        out << board.m_board[rank][file].value();
      } else {
        out << '.';
      }
    }
    out << '\n';
  }

  return out;
}
