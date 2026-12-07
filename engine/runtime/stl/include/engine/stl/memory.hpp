#pragma once
#include <memory>
#include "atomic.hpp"
#include "cstddef.hpp"

namespace Engine::stl {
  // Base class for all reference-counted objects
  // The user is expected to manage the lifetime themselves by overriding addRef and release methods
  // Example usage:
  // class Texture: public enable_intrusive_sharing { ... }
  class enable_intrusive_sharing {
    public:
      virtual ~enable_intrusive_sharing() = default;

      virtual unsigned long addRef() const {
        return ++referenceCount;
      }

      virtual unsigned long release() const {
        unsigned long result = --referenceCount;
        if (result == 0) {
          delete this;
        }
        return result;
      }

      unsigned long getRefCount() const {
        return referenceCount.load();
      }

    protected:
      mutable atomic<unsigned long> referenceCount = 1;
  };

  // Class that contains the pointer
  template <typename T>
  class intrusive_shared_ptr {
    public:
      // template<bool b, typename U = void>
      // struct EnableIf {
      // };

      // template<typename U>
      // struct EnableIf<true, U> {
      //   typedef U type;
      // };

    protected:
      typedef T InterfaceType;

      InterfaceType *instance;
      template <class U>
      friend class intrusive_shared_ptr;

      void internalAddRef() const noexcept {
        if (instance != nullptr) {
          instance->addRef();
        }
      }

      unsigned long internalRelease() noexcept {
        unsigned long ref = 0;
        T *temp = instance;

        if (temp != nullptr) {
          instance = nullptr;
          ref = temp->release();
        }

        return ref;
      }

    public:
      intrusive_shared_ptr() noexcept: instance(nullptr) {
      }

      intrusive_shared_ptr(stl::nullptr_t) noexcept: instance(nullptr) {
      }

      template <class U>
      intrusive_shared_ptr(U *other) noexcept: instance(other) {
        internalAddRef();
      }

      intrusive_shared_ptr(const intrusive_shared_ptr &other) noexcept: instance(other.instance) {
        internalAddRef();
      }

      // copy ctor that allows to instantiate class when U* is convertible to T*
      template <class U>
      intrusive_shared_ptr(const intrusive_shared_ptr<U> &other, std::enable_if_t<std::is_convertible_v<U*, T*>, void*> * = nullptr)
        noexcept: instance(
        other.instance) {
        internalAddRef();
      }

      intrusive_shared_ptr(intrusive_shared_ptr &&other) noexcept: instance(nullptr) {
        if (this != reinterpret_cast<intrusive_shared_ptr*>(&reinterpret_cast<unsigned char&>(other))) {
          swap(other);
        }
      }

      // Move ctor that allows instantiation of a class when U* is convertible to T*
      template <class U>
      intrusive_shared_ptr(intrusive_shared_ptr<U> &&other, std::enable_if_t<std::is_convertible_v<U*, T*>, void*> * = nullptr)
        noexcept: instance(
        other.instance) {
        other.instance = nullptr;
      }

      ~intrusive_shared_ptr() noexcept {
        internalRelease();
      }

      intrusive_shared_ptr &operator=(stl::nullptr_t) noexcept {
        internalRelease();
        return *this;
      }

      intrusive_shared_ptr &operator=(T *other) noexcept {
        if (instance != other) {
          intrusive_shared_ptr(other).swap(*this);
        }
        return *this;
      }

      template <typename U>
      intrusive_shared_ptr &operator=(U *other) noexcept {
        intrusive_shared_ptr(other).swap(*this);
        return *this;
      }

      intrusive_shared_ptr &operator=(const intrusive_shared_ptr &other) noexcept // NOLINT(bugprone-unhandled-self-assignment)
      {
        if (instance != other.instance) {
          intrusive_shared_ptr(other).swap(*this);
        }
        return *this;
      }

      template <class U>
      intrusive_shared_ptr &operator=(const intrusive_shared_ptr<U> &other) noexcept {
        intrusive_shared_ptr(other).swap(*this);
        return *this;
      }

      intrusive_shared_ptr &operator=(intrusive_shared_ptr &&other) noexcept {
        intrusive_shared_ptr(static_cast<intrusive_shared_ptr&&>(other)).swap(*this);
        return *this;
      }

      template <class U>
      intrusive_shared_ptr &operator=(intrusive_shared_ptr<U> &&other) noexcept {
        intrusive_shared_ptr(static_cast<intrusive_shared_ptr<U>&&>(other)).swap(*this);
        return *this;
      }

      void swap(intrusive_shared_ptr &&r) noexcept {
        T *tmp = instance;
        instance = r.instance;
        r.instance = tmp;
      }

      void swap(intrusive_shared_ptr &r) noexcept {
        T *tmp = instance;
        instance = r.instance;
        r.instance = tmp;
      }

      [[nodiscard]] T *get() const noexcept {
        return instance;
      }

      operator T*() const {
        return instance;
      }

      InterfaceType *operator->() const noexcept {
        return instance;
      }

      T **operator&() // NOLINT(google-runtime-operator)
      {
        return releaseAndGetAddressOf();
      }

      [[nodiscard]] T *const*getAddressOf() const noexcept {
        return &instance;
      }

      [[nodiscard]] T **getAddressOf() noexcept {
        return &instance;
      }

      [[nodiscard]] T **releaseAndGetAddressOf() noexcept {
        internalRelease();
        return &instance;
      }

      T *detach() noexcept {
        T *ptr = instance;
        instance = nullptr;
        return ptr;
      }

      // Set the pointer while keeping the object's reference count unchanged
      void attach(InterfaceType *other);

      // Create a wrapper around a raw object while keeping the object's reference count unchanged
      template <typename... Args>
      static intrusive_shared_ptr<T> create(Args &&... args) {
        intrusive_shared_ptr<T> instance;
        instance.attach(new T(std::forward<Args>(args)...));
        return instance;
      }

      unsigned long reset() {
        return internalRelease();
      }
  };

  using std::addressof;
  using std::allocate_shared;
  using std::allocator;
  using std::allocator_arg;
  using std::allocator_arg_t;
  using std::allocator_traits;
  using std::default_delete;
  using std::destroy;
  using std::enable_shared_from_this;
  using std::make_shared;
  using std::make_unique;
  using std::pointer_traits;
  using std::shared_ptr;
  using std::static_pointer_cast;
  using std::uninitialized_fill;
  using std::unique_ptr;
  using std::uses_allocator_v;
  using std::to_address;
}
