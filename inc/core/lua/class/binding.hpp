#pragma once

#include <string>
#include <inc/lua/lua.hpp>
#include <inc/core/types/templates/typeless_function.hpp>

namespace monolith::core::lua {
  struct Binding {};

  template <typename T>
  class ClassBinding : public Binding {
  public:
    struct CBinding {
      T *pointer;
    };

    template <typename Wrapper>
    void bind_method(const std::string &name, std::size_t argc) {
      auto lambda = [](lua_State*) -> int {
        
      };
    }
  };
}