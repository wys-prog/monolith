#pragma once

#include <any>
#include <vector>
#include <string>
#include <utility>
#include <type_traits>
#include <unordered_map>
#include <inc/lua/lua.hpp>
#include <inc/core/error/error.hpp>
#include <inc/core/lua/utility/return_value.hpp>
#include <inc/core/types/templates/typed_function.hpp>

namespace monolith::core::lua {
  void _bind_arguments(lua_State*, std::vector<std::any>&);

  struct Binding {};

  template <typename T>
  class ClassBinding : public Binding {
  private:
    lua_State* state;
    std::string classname;
    std::unordered_map<std::string, lua_CFunction> functions;

    template <typename Wrapper, bool is_method>
    void _bind_function(const std::string& name) {
      auto lambda = [](lua_State* L) -> int {
        int top = lua_gettop(L);
        std::vector<std::any> values(top);

        _bind_arguments(L, values);

        if constexpr (is_method) {
          if (!lua_isuserdata(L, 1)) {
            return luaL_error(L, "expected userdata as self");
          }

          void* ud = luaL_checkudata(L, 1, classname.c_str());
          if (!ud) {
            return luaL_error(L, "invalid self type, expected %s", classname.c_str());
          }

          values[0] = *static_cast<T**>(ud);
        }

        auto ret = types::invoke_typed<Wrapper>(values);
        using type = decltype(ret);

        if constexpr (is_bindable_v<type>) {
          return lua::return_value<type>::bind(L);
        } else {
          m_throw(std::invalid_argument("cannot bind type " + std::string(typeid(type).name())));
        }
      };
    }

  public:
    template <typename Wrapper>
    void bind_method(const std::string& name) {
      

      this->functions[name] = lambda;
    }
  };
}