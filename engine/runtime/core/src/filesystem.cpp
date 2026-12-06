#include <filesystem>
#include <engine/core/filesystem.hpp>

namespace Engine::Core::FileSystem {
  bool createDirectory(const Path &path) {
    return std::filesystem::create_directory(path);
  }

  bool exists(const Path &path) {
    return std::filesystem::exists(path);
  }

  bool remove(const Path &path) {
    return std::filesystem::remove(path);
  }

  bool rename(const Path &oldPath, const Path &newPath) {
    return move(oldPath, newPath);
  }

  bool move(const Path &oldPath, const Path &newPath) {
    if (FileSystem::exists(newPath))
      return false;

    std::filesystem::rename(oldPath, newPath);
    return true;
  }

  bool copy(const Path &oldPath, const Path &newPath) {
    if (FileSystem::exists(newPath))
      return false;

    std::filesystem::copy(oldPath, newPath);
    return true;
  }
}
