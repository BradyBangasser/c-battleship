#ifndef OBS_BOARD_HPP
#define OBS_BOARD_HPP

#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "asset.hpp"
#include "player.hpp"

using namespace obs::assets;

namespace obs {

#define OBS_BOARD_SIZE_X 25
#define OBS_BOARD_SIZE_Y 25
#define OBS_BOARD_SIZE_Z 25

template <typename T, T X, T Y, T Z> class _board {
private:
  using _ctype = int;

public:
  using coordinate = std::tuple<T, T, T>;

  struct chash {
    size_t operator()(const coordinate &c) { return 0; }
  };

private:
  using _placed_asset = std::pair<coordinate, std::shared_ptr<asset>>;
  std::vector<_placed_asset> assets;

public:
  std::string to_string() {
    char render_matrix[(X + 1) * Y] = {0};
    std::memset(render_matrix, '*', (X + 1) * Y);

    for (size_t i = 1; i <= Y; i++) {
      render_matrix[i * Y] = '\n';
    }

    render_matrix[(X + 1) * Y - 1] = 0x0;

    for (const _placed_asset &pa : assets) {
      shape_view_t shape = pa.second->shape();

      for (size_t i = 0; i < shape.h * shape.w; i++) {
        render_matrix[(i / shape.w) + i % shape.w] = 'x';
      }
    }

    return std::string(render_matrix);
  }
};

using board = _board<int, OBS_BOARD_SIZE_X, OBS_BOARD_SIZE_Y, OBS_BOARD_SIZE_Z>;

} // namespace obs

#endif
