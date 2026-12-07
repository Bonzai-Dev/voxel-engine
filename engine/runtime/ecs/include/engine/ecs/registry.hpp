#pragma once

#include <engine/stl/cstddef.hpp>
#include <engine/stl/cstdint.hpp>
#include <engine/stl/unordered_map.hpp>
#include <engine/stl/vector.hpp>
#include <engine/stl/utility.hpp>

namespace Engine::ECS {
  using entity_type = uint32_t;
  //
  // class Registry {
  //   public:
  //     using entity_type = ECS::entity_type;
  //     static constexpr entity_type null = 0;
  //
  //   private:
  //     struct storage_base {
  //       virtual ~storage_base() = default;
  //       virtual bool contains(entity_type entity) const = 0;
  //       virtual stl::size_t erase(entity_type entity) = 0;
  //       virtual void clear() = 0;
  //     };
  //
  //     template<typename Component>
  //     struct component_storage final : storage_base {
  //       stl::unordered_map<entity_type, Component> components;
  //
  //       bool contains(entity_type entity) const override {
  //         return components.contains(entity);
  //       }
  //
  //       stl::size_t erase(entity_type entity) override {
  //         return components.erase(entity);
  //       }
  //
  //       void clear() override {
  //         components.clear();
  //       }
  //     };
  //
  //     template<typename Component>
  //     static const void *component_type() {
  //       static const char type_token = 0;
  //       return &type_token;
  //     }
  //
  //     template<typename Component>
  //     component_storage<Component> *find_storage() {
  //       const auto it = storages_.find(component_type<Component>());
  //       return it == storages_.end()
  //         ? nullptr
  //         : static_cast<component_storage<Component> *>(it->second.get());
  //     }
  //
  //     template<typename Component>
  //     const component_storage<Component> *find_storage() const {
  //       const auto it = storages_.find(component_type<Component>());
  //       return it == storages_.end()
  //         ? nullptr
  //         : static_cast<const component_storage<Component> *>(it->second.get());
  //     }
  //
  //     template<typename Component>
  //     component_storage<Component> &assure_storage() {
  //       if (auto *storage = find_storage<Component>()) {
  //         return *storage;
  //       }
  //
  //       auto storage = stl::make_unique<component_storage<Component>>();
  //       auto *result = storage.get();
  //       storages_.emplace(component_type<Component>(), stl::move(storage));
  //       return *result;
  //     }
  //
  //   public:
  //     Registry() = default;
  //     Registry(const Registry &) = delete;
  //     Registry &operator=(const Registry &) = delete;
  //     Registry(Registry &&) = default;
  //     Registry &operator=(Registry &&) = default;
  //
  //     entity_type create() {
  //       if (next_entity_ == null) {
  //         throw std::overflow_error{"Registry entity identifier space exhausted"};
  //       }
  //
  //       const entity_type entity = next_entity_++;
  //       entities_.emplace(entity, true);
  //       return entity;
  //     }
  //
  //     bool valid(entity_type entity) const {
  //       return entity != null && entities_.contains(entity);
  //     }
  //
  //     bool destroy(entity_type entity) {
  //       if (!valid(entity)) {
  //         return false;
  //       }
  //
  //       for (auto &[type, storage]: storages_) {
  //         static_cast<void>(type);
  //         storage->erase(entity);
  //       }
  //
  //       entities_.erase(entity);
  //       return true;
  //     }
  //
  //     void clear() {
  //       for (auto &[type, storage]: storages_) {
  //         static_cast<void>(type);
  //         storage->clear();
  //       }
  //       entities_.clear();
  //     }
  //
  //     stl::size_t size() const noexcept {
  //       return entities_.size();
  //     }
  //
  //     template<typename Component, typename... Args>
  //     Component &emplace(entity_type entity, Args &&...args) {
  //       if (!valid(entity)) {
  //         throw std::out_of_range{"Cannot add a component to an invalid entity"};
  //       }
  //
  //       auto &components = assure_storage<Component>().components;
  //       const auto [it, inserted] = components.try_emplace(entity, std::forward<Args>(args)...);
  //       if (!inserted) {
  //         throw std::logic_error{"Entity already has this component"};
  //       }
  //       return it->second;
  //     }
  //
  //     template<typename Component, typename... Args>
  //     Component &get_or_emplace(entity_type entity, Args &&...args) {
  //       if (!valid(entity)) {
  //         throw std::out_of_range{"Cannot add a component to an invalid entity"};
  //       }
  //
  //       auto &components = assure_storage<Component>().components;
  //       return components.try_emplace(entity, std::forward<Args>(args)...).first->second;
  //     }
  //
  //     template<typename Component, typename... Args>
  //     Component &emplace_or_replace(entity_type entity, Args &&...args) {
  //       if (has<Component>(entity)) {
  //         auto &component = get<Component>(entity);
  //         component = Component(std::forward<Args>(args)...);
  //         return component;
  //       }
  //       return emplace<Component>(entity, std::forward<Args>(args)...);
  //     }
  //
  //     template<typename Component>
  //     Component &get(entity_type entity) {
  //       if (!valid(entity)) {
  //         throw std::out_of_range{"Cannot get a component from an invalid entity"};
  //       }
  //
  //       auto *storage = find_storage<Component>();
  //       if (storage == nullptr) {
  //         throw std::out_of_range{"Entity does not have this component"};
  //       }
  //       return storage->components.at(entity);
  //     }
  //
  //     template<typename Component>
  //     const Component &get(entity_type entity) const {
  //       if (!valid(entity)) {
  //         throw std::out_of_range{"Cannot get a component from an invalid entity"};
  //       }
  //
  //       const auto *storage = find_storage<Component>();
  //       if (storage == nullptr) {
  //         throw std::out_of_range{"Entity does not have this component"};
  //       }
  //       return storage->components.at(entity);
  //     }
  //
  //     template<typename Component>
  //     Component *try_get(entity_type entity) {
  //       if (!valid(entity)) {
  //         return nullptr;
  //       }
  //
  //       auto *storage = find_storage<Component>();
  //       if (storage == nullptr) {
  //         return nullptr;
  //       }
  //       const auto it = storage->components.find(entity);
  //       return it == storage->components.end() ? nullptr : &it->second;
  //     }
  //
  //     template<typename Component>
  //     const Component *try_get(entity_type entity) const {
  //       if (!valid(entity)) {
  //         return nullptr;
  //       }
  //
  //       const auto *storage = find_storage<Component>();
  //       if (storage == nullptr) {
  //         return nullptr;
  //       }
  //       const auto it = storage->components.find(entity);
  //       return it == storage->components.end() ? nullptr : &it->second;
  //     }
  //
  //     template<typename Component>
  //     bool has(entity_type entity) const {
  //       if (!valid(entity)) {
  //         return false;
  //       }
  //
  //       const auto *storage = find_storage<Component>();
  //       return storage != nullptr && storage->contains(entity);
  //     }
  //
  //     template<typename... Components>
  //     bool all_of(entity_type entity) const {
  //       static_assert(sizeof...(Components) > 0, "all_of requires at least one component type");
  //       return valid(entity) && (has<Components>(entity) && ...);
  //     }
  //
  //     template<typename... Components>
  //     bool any_of(entity_type entity) const {
  //       static_assert(sizeof...(Components) > 0, "any_of requires at least one component type");
  //       return valid(entity) && (has<Components>(entity) || ...);
  //     }
  //
  //     template<typename Component>
  //     stl::size_t remove(entity_type entity) {
  //       if (!valid(entity)) {
  //         return 0;
  //       }
  //
  //       auto *storage = find_storage<Component>();
  //       return storage == nullptr ? 0 : storage->erase(entity);
  //     }
  //
  //     template<typename... Components>
  //     class basic_view {
  //       static_assert(sizeof...(Components) > 0, "A view requires at least one component type");
  //
  //       friend class Registry;
  //
  //       explicit basic_view(Registry &registry)
  //         : registry_{&registry} {
  //         for (const auto &[entity, exists]: registry.entities_) {
  //           static_cast<void>(exists);
  //           if (registry_->template all_of<Components...>(entity)) {
  //             entities_.push_back(entity);
  //           }
  //         }
  //       }
  //
  //       public:
  //         using const_iterator = typename stl::vector<entity_type>::const_iterator;
  //
  //         const_iterator begin() const noexcept {
  //           return entities_.begin();
  //         }
  //
  //         const_iterator end() const noexcept {
  //           return entities_.end();
  //         }
  //
  //         stl::size_t size() const noexcept {
  //           return entities_.size();
  //         }
  //
  //         bool empty() const noexcept {
  //           return entities_.empty();
  //         }
  //
  //         template<typename Component>
  //         decltype(auto) get(entity_type entity) const {
  //           static_assert((std::is_same_v<Component, Components> || ...),
  //             "Requested component is not part of this view");
  //           return registry_->template get<Component>(entity);
  //         }
  //
  //         template<typename Func>
  //         void each(Func &&func) const {
  //           auto &&callable = func;
  //           for (const entity_type entity: entities_) {
  //             callable(entity, registry_->template get<Components>(entity)...);
  //           }
  //         }
  //
  //       private:
  //         Registry *registry_;
  //         stl::vector<entity_type> entities_;
  //     };
  //
  //     template<typename... Components>
  //     basic_view<Components...> view() {
  //       return basic_view<Components...>{*this};
  //     }
  //
  //   private:
  //     entity_type next_entity_ = 1;
  //     stl::unordered_map<entity_type, bool> entities_;
  //     stl::unordered_map<const void *, stl::unique_ptr<storage_base>> storages_;
  // };
  //
  // using registry = Registry;
}
