#pragma once

#include <type_traits>
#include <utility>
#include <cstddef>

namespace monolith::core::types {


  template <auto F>
  struct typeless_function;

  template <typename R, typename... Args, R(*F)(Args...)>
  struct typeless_function<F> {
    using return_type = R;

    static constexpr std::size_t arity = sizeof...(Args);
    static constexpr std::size_t total_args = arity;

    static R call(void** args) {
      return call_impl(args, std::index_sequence_for<Args...>{});
    }

  private:
    template <std::size_t... I>
    static R call_impl(void** args, std::index_sequence<I...>) {
      if constexpr (std::is_void_v<R>) {
        F((*static_cast<std::remove_reference_t<Args>*>(args[I]))...);
      } else {
        return F((*static_cast<std::remove_reference_t<Args>*>(args[I]))...);
      }
    }
  };

  template <auto M>
  struct typeless_function;

  template <typename C, typename R, typename... Args, R(C::*M)(Args...)>
  struct typeless_function<M> {
    using class_type  = C;
    using return_type = R;

    static constexpr std::size_t arity = sizeof...(Args);
    static constexpr std::size_t total_args = arity + 1; // + this

    static R call(void** args) {
      return call_impl(args, std::index_sequence_for<Args...>{});
    }

  private:
    template <std::size_t... I>
    static R call_impl(void** args, std::index_sequence<I...>) {
      C* self = static_cast<C*>(args[0]);

      if constexpr (std::is_void_v<R>) {
        (self->*M)(
          (*static_cast<std::remove_reference_t<Args>*>(args[I + 1]))...
        );
      } else {
        return (self->*M)(
          (*static_cast<std::remove_reference_t<Args>*>(args[I + 1]))...
        );
      }
    }
  };

  template <typename C, typename R, typename... Args, R(C::*M)(Args...) const>
  struct typeless_function<M> {
    using class_type  = C;
    using return_type = R;

    static constexpr std::size_t arity = sizeof...(Args);
    static constexpr std::size_t total_args = arity + 1; // + this

    static R call(void** args) {
      const C* self = static_cast<const C*>(args[0]);
      return call_impl(self, args, std::index_sequence_for<Args...>{});
    }

  private:
    template <std::size_t... I>
    static R call_impl(const C* self, void** args, std::index_sequence<I...>) {
      if constexpr (std::is_void_v<R>) {
        (self->*M)(
          (*static_cast<std::remove_reference_t<Args>*>(args[I + 1]))...
        );
      } else {
        return (self->*M)(
          (*static_cast<std::remove_reference_t<Args>*>(args[I + 1]))...
        );
      }
    }
  };

  template <typename Wrapper>
  auto invoke_typeless(void** args) {
    if constexpr (std::is_void_v<typename Wrapper::return_type>) {
      Wrapper::call(args);
    } else {
      return Wrapper::call(args);
    }
  }
}
