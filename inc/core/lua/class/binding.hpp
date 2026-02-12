#pragma once

#include <any>
#include <vector>
#include <string>
#include <utility>
#include <type_traits>
#include <inc/lua/lua.hpp>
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

  public:
    template <typename Wrapper>
    void bind_method(const std::string& name) {
      auto lambda = [](lua_State* L) -> int {
        int top = lua_gettop(L);
        std::vector<std::any> values(top);

        _bind_arguments(L, values);

        auto ret = types::invoke_typed<Wrapper>(values);
        using type = decltype(ret);

        if constexpr (is_bindable_v<type>) {
          return lua::return_value<type>::bind(L);
        } else {
          throw std::invalid_argument("cannot bind type " + std::string(typeid(type).name()));
        }
      };

      
    }
  };
}