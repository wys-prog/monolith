#include <inc/config.h>

#include <SDL3/SDL.h>
#include <inc/lua/lua.hpp>
#include <inc/io/console.hpp>
#include <inc/core/singleton.hpp>
#include <inc/core/types/window.hpp>
#include <inc/core/types/templates/typeless_function.hpp>

namespace monolith::main {
  bool init_lua() {
    auto L = core::Singleton::set_singleton<lua_State*>(luaL_newstate());

    if (!L) {
      io::error("cannot init Lua !");
      return false;
    }

    luaL_openlibs(L);
    return true;
  }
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

  struct Evil {
    int add(int a, int b) {
      return a + b;
    }
  };

  Evil e;
  int a = 3, b = 4;

  void* args[] = {
    &e,
    &a,
    &b
  };

  int result = monolith::core::types::typeless_function<&Evil::add>::call(args);
  std::cout << result << std::endl;

  SDL_Quit();
  return EXIT_SUCCESS;
}
