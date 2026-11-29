// Copyright (c) Steinwurf ApS 2016.
// All Rights Reserved
//
// Distributed under the "BSD License". See the accompanying LICENSE.rst file.

#pragma once

#include "../detail/compare.hpp"
#include "../detail/fail.hpp"
#include "../verify_variadic_overload_macro.hpp"

// The passing path is a single test of the condition. Everything else, the
// location, the stringified expression and the extra arguments, is only
// evaluated inside the branch that calls the cold failure function.
//
// VERIFY is an expression (like assert), so it can be used in constexpr
// functions and comma expressions.

#define VERIFY_NATIVE_1(condition)                                       \
    (VERIFY_LIKELY(condition)                                            \
         ? static_cast<void>(0)                                          \
         : ::verify::detail::verify_failed(__FILE__, __LINE__, __func__, \
                                           #condition, nullptr))

#define VERIFY_NATIVE_N(condition, ...)                                       \
    (VERIFY_LIKELY(condition) ? static_cast<void>(0)                          \
                              : ::verify::detail::verify_failed(              \
                                    __FILE__, __LINE__, __func__, #condition, \
                                    #__VA_ARGS__, __VA_ARGS__))

#define VERIFY_NATIVE_2(condition, ...) VERIFY_NATIVE_N(condition, __VA_ARGS__)

#define VERIFY_IMPL(...) \
    __VERIFY_GLUE(__VERIFY_SELECT(VERIFY_NATIVE_, __VA_ARGS__), (__VA_ARGS__))

// The comparison macros evaluate each operand exactly once, as an argument to
// detail::compare, so a temporary in an operand outlives the comparison and
// the failure report. The failure lambda is only called when the comparison
// fails, so the extra arguments are only evaluated then. __func__ is taken
// outside the lambda, where it names the calling function.

#define VERIFY_CMP_OP_VERIFY_EQ ::verify::detail::op_eq
#define VERIFY_CMP_OP_VERIFY_NE ::verify::detail::op_ne
#define VERIFY_CMP_OP_VERIFY_LT ::verify::detail::op_lt
#define VERIFY_CMP_OP_VERIFY_LE ::verify::detail::op_le
#define VERIFY_CMP_OP_VERIFY_GT ::verify::detail::op_gt
#define VERIFY_CMP_OP_VERIFY_GE ::verify::detail::op_ge

#define VERIFY_CMP_IMPL(macro, op, lhs, rhs)                                   \
    ::verify::detail::compare<VERIFY_CMP_OP_##macro>(                          \
        (lhs), (rhs), __func__,                                                \
        [&](const auto& verify_lhs_, const auto& verify_rhs_,                  \
            const char* verify_function_) VERIFY_LAMBDA_ALWAYS_INLINE          \
        {                                                                      \
            ::verify::detail::compare_failed(                                  \
                #macro, __FILE__, __LINE__, verify_function_, #lhs, #op, #rhs, \
                verify_lhs_, verify_rhs_, nullptr);                            \
        })

#define VERIFY_CMP_IMPL_ARGS(macro, op, lhs, rhs, ...)                         \
    ::verify::detail::compare<VERIFY_CMP_OP_##macro>(                          \
        (lhs), (rhs), __func__,                                                \
        [&](const auto& verify_lhs_, const auto& verify_rhs_,                  \
            const char* verify_function_) VERIFY_LAMBDA_ALWAYS_INLINE          \
        {                                                                      \
            ::verify::detail::compare_failed(                                  \
                #macro, __FILE__, __LINE__, verify_function_, #lhs, #op, #rhs, \
                verify_lhs_, verify_rhs_, #__VA_ARGS__, __VA_ARGS__);          \
        })
