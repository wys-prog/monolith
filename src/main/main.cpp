#include <inc/config.h>

#include <any>
#include <SDL3/SDL.h>
#include <unordered_map>
#include <inc/lua/lua.hpp>
#include <inc/io/console.hpp>
#include <inc/core/singleton.hpp>
#include <inc/core/error/error.hpp>
#include <inc/core/types/window.hpp>
#include <inc/core/types/templates/typed_function.hpp>
#include <inc/core/types/templates/typeless_function.hpp>

namespace monolith::main {
  bool init_lua() {
    auto L = core::Singleton::set_singleton<lua_State*>(luaL_newstate());

    if (!L) {
      io::error("cannot init Lua !");
      return false;
    } else {
      [](int) -> void {
        m_throw(std::runtime_error("Hello, nega"));
      }(90);
    }

    luaL_openlibs(L);
    return true;
  }
}

class MyObject {
public:
  int value;

  MyObject(int v) : value(v) {}

  void add(int x) {
    value += x;
  }

  int get() const {
    return value;
  }
};

MyObject* checkMyObject(lua_State* L) {
  return *(MyObject**)luaL_checkudata(L, 1, "MyObjectMeta");
}

int lua_MyObject_add(lua_State* L) {
  MyObject* obj = checkMyObject(L);
  int x = luaL_checkinteger(L, 2);

  obj->add(x);
  return 0;
}

int lua_MyObject_get(lua_State* L) {
  MyObject* obj = checkMyObject(L);
  lua_pushinteger(L, obj->get());
  return 1;
}

int lua_MyObject_gc(lua_State* L) {
  MyObject* obj = checkMyObject(L);
  delete obj;
  return 0;
}


int lua_MyObject_new(lua_State* L) {
  int value = luaL_checkinteger(L, 1);

  MyObject** udata = (MyObject**)lua_newuserdata(L, sizeof(MyObject*));

  *udata = new MyObject(value);

  luaL_getmetatable(L, "MyObjectMeta");
  lua_setmetatable(L, -2);

  return 1;
}

void registerMyObject(lua_State* L) {

    // Create metatable
    luaL_newmetatable(L, "MyObjectMeta");

    // Add __gc metamethod
    lua_pushcfunction(L, lua_MyObject_gc);
    lua_setfield(L, -2, "__gc");

    // Create method table
    lua_newtable(L);

    lua_pushcfunction(L, lua_MyObject_add);
    lua_setfield(L, -2, "add");

    lua_pushcfunction(L, lua_MyObject_get);
    lua_setfield(L, -2, "get");

    // Set __index = methods table
    lua_setfield(L, -2, "__index");

    lua_pop(L, 1); // pop metatable

    // Register constructor globally
    lua_register(L, "MyObject", lua_MyObject_new);
}

void test() {
lua_State* L = luaL_newstate();
    luaL_openlibs(L);

    registerMyObject(L);

    luaL_dostring(L,
        "obj = MyObject(10)\n"
        "obj:add(5)\n"
        "print(obj:get())\n"
    );

    lua_close(L);
}

int main(int argc, char *const argv[]) {
  monolith::io::println("monolith!");
  
  if (!monolith::main::init_lua()) {
    return EXIT_FAILURE;
  }
  
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    monolith::io::error("can't init SDL! what():\t", SDL_GetError());
    return EXIT_FAILURE;
  }

  SDL_Quit();
  return EXIT_SUCCESS;
}
