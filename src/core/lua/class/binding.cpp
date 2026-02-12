#pragma once

#include <any>
#include <vector>
#include <string>
#include <inc/lua/lua.hpp>
#include <inc/core/types/lithtypes.hpp>

namespace monolith::core::lua {
  void _bind_arguments(lua_State* L, std::vector<std::any>& values) {
    int top = lua_gettop(L);
    for (int i = 1; i <= top; ++i) {
      int type = lua_type(L, i);

      switch (type) {
        case LUA_TBOOLEAN: {
          values[i - 1] = (bool)lua_toboolean(L, i);;
          break;
        }

      case LUA_TNUMBER: {
        if (lua_isinteger(L, i)) {
          values[i - 1] = static_cast<types::linteger>(lua_tointeger(L, i));
        } else
          values[i - 1] = static_cast<types::lnumber>(lua_tonumber(L, i));
        break;
      }

      case LUA_TSTRING: {
        std::size_t size;
        values[i - 1] = std::string(lua_tolstring(L, i, &size), size);
        break;
      }

      case LUA_TUSERDATA: {
        values[i - 1] = lua_touserdata(L, i);;
        break;
      }

      case LUA_TNIL: {
        values[i - 1] = types::lnil{};
        break;
      }

      default: 
        throw std::invalid_argument("unkown argument type: " + std::string(lua_typename(L, i)));
      }
    }
  }
}