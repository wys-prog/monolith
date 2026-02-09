#pragma once

#include <string>
#include <SDL3/SDL.h>

namespace monolith::core::types {
  class Window {
  private:
    SDL_Window *handle;

  public:
    Window();
    Window(const std::string &name, int width, int height);
    ~Window();
  };
}
