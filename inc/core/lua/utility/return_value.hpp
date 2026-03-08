#pragma once

#include <type_traits>
#include <string>
#include <cstdint>
#include <inc/lua/lua.hpp>

namespace monolith::core::lua {
  template <typename T, typename = void>
  struct lua_binder {
    static constexpr bool is_bindable = false;
  };

  template <typename T>
  struct lua_binder<
      T,
      std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<T, bool>
      >
  > {
    static constexpr bool is_bindable = true;

    static int bind(lua_State* L, T value) {
      lua_pushinteger(L, static_cast<lua_Integer>(value));
      return 1;
    }
  };

  template <>
  struct lua_binder<bool> {
    static constexpr bool is_bindable = true;

    static int bind(lua_State* L, bool value) {
      lua_pushboolean(L, value);
      return 1;
    }
  };

  template <typename T>
  struct lua_binder<
      T,
      std::enable_if_t<std::is_floating_point_v<T>>
  > {
    static constexpr bool is_bindable = true;

    static int bind(lua_State* L, T value) {
      lua_pushnumber(L, static_cast<lua_Number>(value));
      return 1;
    }
  };

  template <>
  struct lua_binder<const char*> {
    static constexpr bool is_bindable = true;

    static int bind(lua_State* L, const char* value) {
      lua_pushstring(L, value);
      return 1;
    }
  };

  template <>
  struct lua_binder<std::string> {
    static constexpr bool is_bindable = true;

    static int bind(lua_State* L, const std::string& value) {
      lua_pushlstring(L, value.data(), value.size());
      return 1;
    }
  };

  template <typename T>
  struct is_bindable : std::bool_constant<lua_binder<T>::is_bindable> {};

  template <typename T>
  inline constexpr bool is_bindable_v = is_bindable<T>::value;

  template <typename T>
  struct return_value {
    static_assert(is_bindable_v<T>,
                  "Type is not bindable to Lua");

    T value;

    static int bind(lua_State* L) {
      return lua_binder<T>::bind(L, value);
    }
  };

  /**
   * @todo /!\ Note for the future me (I hope you'll see this...)
   * 
   * As for return_value<T>, you may implement a version for arrays with something like std::is_array_v
   * or I don't know what.
   */
}