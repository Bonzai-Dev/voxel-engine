#pragma once
#include <engine/core/type_traits.hpp>

namespace Engine::ECS::detail {
  template <typename T>
  concept componentRequirement = std::is_trivially_copyable_v<T> && std::is_trivially_destructible_v<T>;
}

namespace Engine::ECS {
  struct Entity {
    uint64_t id;
  };

  class EntityManager {
    public:
      EntityManager();

      ~EntityManager();

      template <typename... T>
        requires(detail::componentRequirement<T> && ...)
      Entity create() {
        return Entity{};
      }

      template <typename... T>
        requires(detail::componentRequirement<T> && ...)
      Entity create(T... components) {
        Entity entity = create();
        return entity;
      }

      void destroy(const Entity &entity);

      template <typename T>
      const T& get() const {
        return {};
      }

      template <typename T>
      T& get() {
        return {};
      }

    private:
      // std::unordered_map<>
      size_t elementCount = 0;
  };
}
