#include <engine/core/assert.hpp>
#include <engine/stl/memory.hpp>

namespace Engine::stl {
  template <typename T>
  void intrusive_shared_ptr<T>::attach(InterfaceType *other) {
    if (instance != nullptr) {
      auto ref = instance->release();
      (void)ref;

      // attaching to the same object only works if duplicate references are being coalesced. Otherwise
      // re-attaching will cause the pointer to be released and may cause a crash on a subsequent dereference.
      ENGINE_ASSERT(ref != 0 || instance != other, "Attaching to the same object is only allowed if duplicate references are being coalesced");
    }

    instance = other;
  }
}
