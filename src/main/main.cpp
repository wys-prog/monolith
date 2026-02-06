/** MONOLITH — Provided by モノエ / WYS. */

#include <chrono>
#include <iostream>
#include <SDL3/SDL.h>

#include "inc/application.hpp"
#include "inc/modules/node.hpp"

namespace monolith {
  int monolith_main(int, char *const[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
      std::cerr << "[!] can't init SDL: " << SDL_GetError() << std::endl;
      return 1;
    }
    
    SDL_Event event;
    modules::Node node;
    
    auto start = std::chrono::system_clock::now();
    while (!application::exit_requested()) {
      while (SDL_PollEvent(&event)) {
        node.input(event);
      }
      
      auto end = std::chrono::system_clock::now();
      std::chrono::duration<double> elapsed_seconds = end-start;
      node.process(elapsed_seconds.count());
      start = end;
    }
    
    return 0;
  }
}

int main(int argc, char *const argv[]) {
  return monolith::monolith_main(argc, argv);
}