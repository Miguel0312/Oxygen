#include <iostream>

#include "game/board.h"
#include "game/movegen.h"

using namespace Oxygen;

int main(int argc, char **argv) {
  int depth = 4;

  if (argc == 2) {
    depth = atoi(argv[1]);
  }

  std::cout << "Running PERFT with depth " << depth << '\n';

  Board board("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

  std::cout << board << '\n';

  unsigned int result = perft(board, depth, true);

  std::cout << "Perft result: " << result << '\n';

  std::cout << board << std::endl;

  return 0;
}
