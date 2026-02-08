#pragma once

#include <string>
#include <iostream>
#include <chrono>
#include <iomanip>

namespace monolith::io {

  extern std::ostream& monolith_stderr;
  extern std::ostream& monolith_stdout;

  inline constexpr const char* RED    = "\033[31m";
  inline constexpr const char* YELLOW = "\033[33m";
  inline constexpr const char* BLUE   = "\033[34m";
  inline constexpr const char* RESET  = "\033[0m";

  inline std::string timestamp() {
    using clock = std::chrono::system_clock;
    auto now = clock::now();
    auto time = clock::to_time_t(now);

    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
  }

  template <typename... Args>
  void print(Args&&... args) {
    (monolith_stdout << ... << std::forward<Args>(args));
  }

  template <typename... Args>
  void println(Args&&... args) {
    (monolith_stdout << ... << std::forward<Args>(args)) << '\n';
  }

  template <typename... Args>
  void log(Args&&... args) {
    monolith_stdout
      << BLUE
      << "[" << timestamp() << "] [>] "
      << RESET;
    (monolith_stdout << ... << std::forward<Args>(args));
    monolith_stdout << '\n';
  }

  template <typename... Args>
  void warn(Args&&... args) {
    monolith_stderr
      << YELLOW
      << "[" << timestamp() << "] [w] "
      << RESET;
    (monolith_stderr << ... << std::forward<Args>(args));
    monolith_stderr << '\n';
  }

  template <typename... Args>
  void error(Args&&... args) {
    monolith_stderr
      << RED
      << "[" << timestamp() << "] [!] "
      << RESET;
    (monolith_stderr << ... << std::forward<Args>(args));
    monolith_stderr << '\n';
  }
}
