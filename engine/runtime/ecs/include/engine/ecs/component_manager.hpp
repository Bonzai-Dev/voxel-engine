#pragma once
#include <unordered_map>
#include <engine/core/string_view.hpp>
#include <engine/core/assert.hpp>
#include <engine/core/type_traits.hpp>

namespace Engine::ECS {
  class ComponentManager {
    public:
      static constexpr size_t maxComponentTypes = 256;

      ComponentManager();

      ~ComponentManager();

      template <typename T>
      uint32_t registerType() const {
        ENGINE_ASSERT(count < maxComponentTypes, "Too many components registered");

        const StringView typeName = getTypeName<T>();

        if (componentTypes.contains(typeName.data())) {
          return componentTypes[typeName];
        }

        uint32_t index = static_cast<uint32_t>(count);

        ++count;

        return index;
      }

    private:
      mutable std::unordered_map<StringView, uint32_t> componentTypes;
      mutable size_t count = 0;
  };
}
