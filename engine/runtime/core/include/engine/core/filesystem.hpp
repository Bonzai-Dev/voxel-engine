#pragma once
#include <filesystem>
#include <../../../../stl/include/engine/stl/cstdint.hpp>
#include <../../../../stl/include/engine/stl/vector.hpp>
#include "../../../../stl/include/engine/stl/cstddef.hpp"

namespace Engine::stl {
  namespace filesystem = std::filesystem;
}

namespace Engine::Core::FileSystem {
  typedef stl::filesystem::path Path;

  bool createDirectory(const Path &path);

  bool exists(const Path &path);

  bool move(const Path &oldPath, const Path &newPath);
  bool copy(const Path &oldPath, const Path &newPath);

  bool remove(const Path &path);
  bool rename(const Path &oldPath, const Path &newPath);

  stl::vector<stl::byte> readBytes(const Path& filepath);
}
