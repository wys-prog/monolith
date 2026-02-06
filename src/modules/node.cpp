#include <iostream>

#include "inc/modules/node.hpp"
#include "inc/types/common.hpp"
#include "inc/application.hpp"

namespace monolith::modules {
  void Node::process(delta_point) {}

  void Node::input(SDL_Event &e) {
    if (e.type == SDL_EVENT_QUIT) {
      application::request_exit();
    } 
  }
}