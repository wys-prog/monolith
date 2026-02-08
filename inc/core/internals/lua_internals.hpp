#pragma once

#include <string>
#include <inc/lua/lua.hpp>
#include <inc/core/singleton.hpp>

#define MONOLITH_PUSH_LUA_FUNC()

namespace monolith::core::internals {
  struct lua_stack_guard {
    lua_State *L;
    int top;
    lua_stack_guard(lua_State *);
    ~lua_stack_guard();
  };

  void monolith_backend_push_lua_function(lua_State*, const std::string&, const std::string&, lua_CFunction);
}
