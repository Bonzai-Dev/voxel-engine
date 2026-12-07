#include <fstream>
#include <engine/stl/vector.hpp>
#include <engine/core/logging.hpp>
#include <engine/core/assert.hpp>
#include <engine/core/filesystem.hpp>
#include <engine/core/unix/unix_filesystem.hpp>
#include <engine/stl/cstdint.hpp>

namespace Engine::Core::FileSystem {
  stl::vector<stl::byte> readBytes(const Path& filepath) {
    stl::vector<stl::byte> buffer;

    std::ifstream stream(filepath, std::ios::binary | std::ios::ate);

    ENGINE_ASSERT(stream, "Failed to open {}", std::filesystem::absolute(filepath).c_str());

    auto end = stream.tellg();
    stream.seekg(0, std::ios::beg);
    auto size = end - stream.tellg();

    buffer.resize(static_cast<uint32_t>(size));
    stream.read(reinterpret_cast<char*>(buffer.data()), static_cast<std::streamsize>(buffer.size()));
    stream.close();

    return buffer;
  }
}

namespace Engine::Core {
}
