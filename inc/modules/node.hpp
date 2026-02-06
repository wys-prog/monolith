/** MONOLITH — Provided by モノエ / WYS. */

#pragma once

#include <SDL3/SDL.h>
#include "inc/types/common.hpp"

namespace monolith::modules {
  /**
   * @brief
   */
  class Node {
  public:
    virtual void input(SDL_Event&);
    virtual void process(delta_point);
  };
}
