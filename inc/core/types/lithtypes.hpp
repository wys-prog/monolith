#pragma once

#include <cstdint>
#include <inc/lua/lua.hpp> // Lua types will be used in order to provide an ABI safety.

namespace monolith::core::types {
  typedef int64_t   linteger;
  typedef double    lnumber;
  typedef bool      lboolean;
  typedef char      lchar;
  typedef struct{}  lnil;
}