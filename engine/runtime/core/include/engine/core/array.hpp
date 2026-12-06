#pragma once

#include <array>
#include "cstddef.hpp"

namespace Engine {
  template<typename T, size_t count>
  using Array = std::array<T, count>;

  using std::get;
}