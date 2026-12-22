#include <stdio.h>

#include "board.hpp"

int main() {
  obs::board b;
  std::string board = b.to_string();

  printf("%s\n", board.c_str());
  return 0;
}
