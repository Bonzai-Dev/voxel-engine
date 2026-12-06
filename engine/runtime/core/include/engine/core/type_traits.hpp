#pragma once
#include <type_traits>
#include <string_view>
#include "assert.hpp"
#include "platform.hpp"
#include "string_view.hpp"

// Mostly based of http://www.boost.org/libs/type_traits

namespace Engine::detail {
  template <class T>
  struct removeRValueRef {
    typedef T type;
  };

  template <class T>
  struct removeRValueRef<T&&> {
    typedef T type;
  };

  template <std::size_t... indexSequence>
  consteval auto substringToArray(std::string_view str, std::index_sequence<indexSequence...>) {
    return std::array{str[indexSequence]..., '\n'};
  }

  template <typename T>
  consteval auto normalizeTypeString() noexcept {
#if defined(ENGINE_COMPILER_CLANG)
    constexpr auto prefix = std::string_view{"[T = "};
    constexpr auto suffix = std::string_view{"]"};
    constexpr auto function = std::string_view{__PRETTY_FUNCTION__};
#elif defined(ENGINE_COMPILER_GCC)
    constexpr auto prefix = std::string_view{"with T = "};
    constexpr auto suffix = std::string_view{"]"};
    constexpr auto function = std::string_view{__PRETTY_FUNCTION__};
#elif defined(ENGINE_COMPILER_MSVC)
    constexpr auto prefix = std::string_view{"type_name_array<"};
    constexpr auto suffix = std::string_view{">(void)"};
    constexpr auto function = std::string_view{__FUNCSIG__};
#else
#error Unsupported compiler
#endif

    constexpr auto start = function.find(prefix) + prefix.size();
    constexpr auto end = function.rfind(suffix);

    ENGINE_STATIC_ASSERT(start < end, "Failed to extract type name from function signature");

    constexpr auto name = function.substr(start, (end - start));
    return substringToArray(name, std::make_index_sequence<name.size()>{});
  }

  template <typename T>
  struct typeNameHolder {
    static inline constexpr auto value = normalizeTypeString<T>();
  };
}

/* clang-format off */
namespace Engine {
  using std::bool_constant;
  using std::common_type_t;
  using std::conditional_t;
  using std::decay_t;
  using std::extent_v;
  using std::false_type;
  using std::integral_constant;
  using std::invoke_result_t;
  using std::is_aggregate_v;
  using std::is_arithmetic_v;
  using std::is_array_v;
  using std::is_base_of_v;
  using std::is_class_v;
  using std::is_const_v;
  using std::is_constructible_v;
  using std::is_convertible_v;
  using std::is_copy_assignable_v;
  using std::is_copy_constructible_v;
  using std::is_default_constructible_v;
  using std::is_empty_v;
  using std::is_enum_v;
  using std::is_final_v;
  using std::is_function_v;
  using std::is_integral_v;
  using std::is_invocable;
  using std::is_invocable_r;
  using std::is_invocable_r_v;
  using std::is_invocable_v;
  using std::is_lvalue_reference_v;
  using std::is_member_function_pointer_v;
  using std::is_member_object_pointer_v;
  using std::is_member_pointer_v;
  using std::is_move_assignable_v;
  using std::is_move_constructible_v;
  using std::is_nothrow_constructible_v;
  using std::is_nothrow_copy_constructible_v;
  using std::is_nothrow_default_constructible_v;
  using std::is_nothrow_destructible_v;
  using std::is_nothrow_invocable_v;
  using std::is_nothrow_move_constructible_v;
  using std::is_pointer_v;
  using std::is_reference_v;
  using std::is_same_v;
  using std::is_signed_v;
  using std::is_trivially_destructible_v;
  using std::is_void_v;
  using std::remove_const_t;
  using std::remove_cvref_t;
  using std::remove_pointer_t;
  using std::remove_reference_t;
  using std::true_type;
  using std::type_identity;
  using std::underlying_type_t;

  template <class T>
  struct removeCV { typedef T type; };

  template <class T>
  struct removeCV<T const> { typedef T type; };

  template <class T>
  struct removeCV<T volatile> { typedef T type; };

  template <class T>
  struct removeCV<T const volatile> { typedef T type; };

  template <class T>
  struct removeRef { typedef typename detail::removeRValueRef<T>::type type; };

  template <class T>
  struct removeRef<T&> { typedef T type; };

  template <typename T>
  ENGINE_FORCE_INLINE consteval StringView getTypeName() {
    using noReference = removeRef<T>::type;
    using noCV = removeCV<noReference>::type;

    constexpr auto &value = detail::typeNameHolder<noCV>::value;
    return StringView{value.data(), value.size()};
  }
}

/* clang-format on */
