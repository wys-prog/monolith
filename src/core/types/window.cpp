#pragma once

#include <string>
#include <SDL3/SDL.h>
#include <inc/core/types/window.hpp>

namespace monolith::core::types {
  Window::Window() {
    this->handle = SDL_CreateWindow("monolith", 1200, 720, 0);
  }
  Window::Window(const std::string &name, int width, int height) {
    this->handle = SDL_CreateWindow(name.c_str(), width, height, 0);
  }

  Window::~Window() {
    SDL_DestroyWindow(this->handle);
  }
}
