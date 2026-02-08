#pragma once

#include <string>
#include <inc/lua/lua.hpp>
#include <inc/io/console.hpp>
#include <inc/core/internals/lua_internals.hpp>

namespace monolith::core::internals {
  lua_stack_guard::lua_stack_guard(lua_State *LUA_FUCKING_INSTANCE) {
    this->L = LUA_FUCKING_INSTANCE;
    this->top = lua_gettop(L);
  }

  lua_stack_guard::~lua_stack_guard() {
    #if MONOLITH_SHOULD_WARN_ON_TOP
    if (lua_gettop(L) != this->top) {
      io::warn('[', typeid(this).name(), "] stack may leaked ! (top before: ", 
        lua_gettop(L), ", top now: ", this->top, ")"
      );
    }
    #endif // MONOLITH_SHOULD_WARN_ON_TOP
    lua_settop(this->L, this->top);
  }

  void monolith_backend_push_lua_function(
    lua_State* L, 
    const std::string& namesp, 
    const std::string& name, 
    lua_CFunction func) {
    lua_stack_guard(L) {0};

    lua_getglobal(L, namesp.c_str());

    if (lua_isnil(L, -1)) {
      lua_pop(L, 1);
      lua_newtable(L);
      lua_setglobal(L, namesp.c_str());
      lua_getglobal(L, namesp.c_str());
    }

    lua_pushcfunction(L, func);
    lua_setfield(L, -2, name.substr(2).c_str());
    lua_pop(L, 1);
  }
}
