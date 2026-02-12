#pragma once

#include <any>
#include <vector>
#include <utility>
#include <cstddef>
#include <type_traits>
#include <stdexcept>
#include <string>

namespace monolith::core::types {
  template <auto F>
  struct typed_function;

  template <typename R, typename... Args, R(*F)(Args...)>
  struct typed_function<F> {
    using return_type = R;

    static constexpr std::size_t arity = sizeof...(Args);
    static constexpr std::size_t argc  = arity;

    static R call(const std::vector<std::any>& argv) {
      if (argv.size() < argc)
        throw std::invalid_argument(
          "missing arguments: expected " +
          std::to_string(argc) + " got " +
          std::to_string(argv.size())
        );

      return call_impl(argv, std::index_sequence_for<Args...>{});
    }

  private:
    template <std::size_t... I>
    static R call_impl(const std::vector<std::any>& args,
                       std::index_sequence<I...>) {

      if constexpr (std::is_void_v<R>) {
        F(std::any_cast<std::remove_reference_t<Args>>(args[I])...);
      } else {
        return F(std::any_cast<std::remove_reference_t<Args>>(args[I])...);
      }
    }
  };

  template <typename C, typename R, typename... Args, R(C::*M)(Args...)>
  struct typed_function<M> {
    using class_type  = C;
    using return_type = R;

    static constexpr std::size_t arity = sizeof...(Args);
    static constexpr std::size_t argc  = arity + 1;

    static R call(const std::vector<std::any>& argv) {
      if (argv.size() < argc)
        throw std::invalid_argument(
          "missing arguments: expected " +
          std::to_string(argc) + " got " +
          std::to_string(argv.size())
        );

      return call_impl(argv, std::index_sequence_for<Args...>{});
    }

  private:
    template <std::size_t... I>
    static R call_impl(const std::vector<std::any>& args,
                       std::index_sequence<I...>) {

      C& self = std::any_cast<C&>(
        const_cast<std::any&>(args[0])
      );

      if constexpr (std::is_void_v<R>) {
        (self.*M)(
          std::any_cast<std::remove_reference_t<Args>>(args[I + 1])...
        );
      } else {
        return (self.*M)(
          std::any_cast<std::remove_reference_t<Args>>(args[I + 1])...
        );
      }
    }
  };

  template <typename C, typename R, typename... Args, R(C::*M)(Args...) const>
  struct typed_function<M> {
    using class_type  = C;
    using return_type = R;

    static constexpr std::size_t arity = sizeof...(Args);
    static constexpr std::size_t argc  = arity + 1;

    static R call(const std::vector<std::any>& argv) {
      if (argv.size() < argc)
        throw std::invalid_argument(
          "missing arguments: expected " +
          std::to_string(argc) + " got " +
          std::to_string(argv.size())
        );

      return call_impl(argv, std::index_sequence_for<Args...>{});
    }

  private:
    template <std::size_t... I>
    static R call_impl(const std::vector<std::any>& args,
                       std::index_sequence<I...>) {

      const C& self = std::any_cast<const C&>(
        const_cast<std::any&>(args[0])
      );

      if constexpr (std::is_void_v<R>) {
        (self.*M)(
          std::any_cast<std::remove_reference_t<Args>>(args[I + 1])...
        );
      } else {
        return (self.*M)(
          std::any_cast<std::remove_reference_t<Args>>(args[I + 1])...
        );
      }
    }
  };

  template <typename Wrapper>
  auto invoke_typed(const std::vector<std::any>& args) {
    if constexpr (std::is_void_v<typename Wrapper::return_type>) {
      Wrapper::call(args);
    } else {
      return Wrapper::call(args);
    }
  }

}
