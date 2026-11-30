// Copyright (c) Steinwurf ApS 2016.
// All Rights Reserved
//
// Distributed under the "BSD License". See the accompanying LICENSE.rst file.

#include <cstdint>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include <gtest/gtest.h>
#include <verify/print.hpp>
#include <verify/verify.hpp>

// A user function named verify must not clash with the verify namespace in
// verify's templates. Without two-phase name lookup, as in MSVC's default
// mode, an unqualified verify::print in a template is looked up where the
// template is instantiated and is ambiguous with this function.
namespace
{
enum class level : std::uint8_t
{
    low = 1,
    high = 2
};

auto verify(int value) -> bool
{
    return value > 0;
}

auto is_positive(int value) -> bool
{
    return verify(value);
}

template <class T>
auto to_string(const T& value) -> std::string
{
    std::ostringstream out;
    ::verify::print(out, value);
    return out.str();
}
}

TEST(test_name_clash, print_with_user_function_named_verify)
{
    EXPECT_TRUE(is_positive(1));

    EXPECT_EQ("2", to_string(level::high));
    EXPECT_EQ("3", to_string(std::optional<int>{3}));
    EXPECT_EQ("(1, 2)", to_string(std::make_pair(1, 2)));
    EXPECT_EQ("(1, 2, 3)", to_string(std::make_tuple(1, 2, 3)));
    EXPECT_EQ("[1, 2]", to_string(std::vector<int>{1, 2}));
    EXPECT_EQ("{1: 2}", to_string(std::map<int, int>{{1, 2}}));
}

TEST(test_name_clash, compare_with_user_function_named_verify)
{
    // A passing comparison still instantiates the failure path, which prints
    // the operands.
    VERIFY_EQ(level::high, level::high);
    VERIFY_EQ(std::optional<int>{3}, std::optional<int>{3});
}
