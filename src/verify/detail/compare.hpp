// Copyright (c) Steinwurf ApS 2016.
// All Rights Reserved
//
// Distributed under the "BSD License". See the accompanying LICENSE.rst file.

#pragma once

#include "fail.hpp"

namespace verify
{
namespace detail
{
// The comparison operators of VERIFY_EQ and friends. They use the operands'
// own operators, with the usual C++ conversions.

struct op_eq
{
    template <class A, class B>
    VERIFY_ALWAYS_INLINE constexpr bool operator()(const A& lhs,
                                                   const B& rhs) const
    {
        return lhs == rhs;
    }
};

struct op_ne
{
    template <class A, class B>
    VERIFY_ALWAYS_INLINE constexpr bool operator()(const A& lhs,
                                                   const B& rhs) const
    {
        return lhs != rhs;
    }
};

struct op_lt
{
    template <class A, class B>
    VERIFY_ALWAYS_INLINE constexpr bool operator()(const A& lhs,
                                                   const B& rhs) const
    {
        return lhs < rhs;
    }
};

struct op_le
{
    template <class A, class B>
    VERIFY_ALWAYS_INLINE constexpr bool operator()(const A& lhs,
                                                   const B& rhs) const
    {
        return lhs <= rhs;
    }
};

struct op_gt
{
    template <class A, class B>
    VERIFY_ALWAYS_INLINE constexpr bool operator()(const A& lhs,
                                                   const B& rhs) const
    {
        return lhs > rhs;
    }
};

struct op_ge
{
    template <class A, class B>
    VERIFY_ALWAYS_INLINE constexpr bool operator()(const A& lhs,
                                                   const B& rhs) const
    {
        return lhs >= rhs;
    }
};

/// Compare lhs and rhs with Op, and call on_fail(lhs, rhs, function) if the
/// comparison fails.
///
/// The operands are function arguments, so a temporary in either of them
/// lives until the end of the full expression: a reference into one, as in
/// VERIFY_EQ(make().name(), "x"), stays valid while it is compared and
/// printed. on_fail is a lambda that evaluates the extra arguments, so they
/// are only evaluated on failure.
template <class Op, class A, class B, class OnFail>
VERIFY_ALWAYS_INLINE constexpr void
compare(const A& lhs, const B& rhs, const char* function, OnFail&& on_fail)
{
    if (!VERIFY_LIKELY(Op{}(lhs, rhs)))
        on_fail(lhs, rhs, function);
}
}
}
