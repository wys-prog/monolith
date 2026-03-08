#pragma once

#include <string>
#include <stdexcept>

namespace monolith::core::error {
  template <typename T>
  class monolith_cxx_exception_repr : public std::exception {
  protected:
    std::string message;

  public:
    inline monolith_cxx_exception_repr(const std::string& file, const std::string& func, int ln, const T& ex) {
      message = "exception of type $" + std::string(typeid(T).name()) + " has been thrown"
                "\nat " + file + ":" + std::to_string(ln) + '@' + func +
                "\nwhat():\t" + std::string(ex.what()) +
                "\npromoted as " + std::string(typeid(this).name());
    }

    inline const char* what() const noexcept override {
      return message.c_str();
    };
  };
}

#define m_throw(X) throw monolith::core::error::monolith_cxx_exception_repr(__FILE__, __func__, __LINE__, X)
