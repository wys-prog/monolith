#include <iostream>

namespace monolith::io {
  std::ostream& monolith_stderr = std::cout;
  std::ostream& monolith_stdout = std::cerr;
}