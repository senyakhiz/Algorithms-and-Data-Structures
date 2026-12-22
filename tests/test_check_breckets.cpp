// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include <string>

#include "../lib_stack_on_mass/check_breckets.h"

TEST(check_brackets, brackets_are_correct) {
    EXPECT_TRUE(check_brackets("()"));
    EXPECT_TRUE(check_brackets("[]"));
    EXPECT_TRUE(check_brackets("{}"));
    EXPECT_TRUE(check_brackets("({[]})"));
}

TEST(check_brackets, brackets_are_correct_with_text) {
    EXPECT_TRUE(check_brackets("a + (b * c)"));
    EXPECT_TRUE(check_brackets("function(a, [b, c])"));
}

TEST(check_brackets, brackets_are_incorrect) {
    EXPECT_FALSE(check_brackets("("));
    EXPECT_FALSE(check_brackets(")"));
    EXPECT_FALSE(check_brackets("([)]"));
    EXPECT_FALSE(check_brackets("{]"));
    EXPECT_FALSE(check_brackets("((())"));
}

TEST(check_brackets, empty_expression_has_correct_brackets) {
    EXPECT_TRUE(check_brackets(""));
}

TEST(check_brackets, expression_without_brackets_is_correct) {
    EXPECT_TRUE(check_brackets("hello world"));
}
