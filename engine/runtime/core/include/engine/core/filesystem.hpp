#pragma once
#include <filesystem>
#include <vector>

namespace Engine::Core::FileSystem {
  typedef std::filesystem::path Path;

  bool createDirectory(const Path &path);

  bool exists(const Path &path);

  bool move(const Path &oldPath, const Path &newPath);
  bool copy(const Path &oldPath, const Path &newPath);

  bool remove(const Path &path);
  bool rename(const Path &oldPath, const Path &newPath);

  std::vector<uint8_t> readBytes(const Path& filepath);
}
