// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <algorithm>

#include "../lib_stack_on_mass/stack_on_mass.h"

TEST(check_brackets, brackets_are_correct) {
    TStackOnMass<int> stack(10);

    EXPECT_TRUE(stack.check_breckets("()"));
    EXPECT_TRUE(stack.check_breckets("[]"));
    EXPECT_TRUE(stack.check_breckets("{}"));
    EXPECT_TRUE(stack.check_breckets("({[]})"));
}

TEST(check_brackets, brackets_are_correct_with_text) {
    TStackOnMass<int> stack(10);

    EXPECT_TRUE(stack.check_breckets("a + (b * c)"));
    EXPECT_TRUE(stack.check_breckets("function(a, [b, c])"));
}

TEST(check_brackets, brackets_are_incorrect) {
    TStackOnMass<int> stack(10);

    EXPECT_FALSE(stack.check_breckets("("));
    EXPECT_FALSE(stack.check_breckets(")"));
    EXPECT_FALSE(stack.check_breckets("([)]"));
    EXPECT_FALSE(stack.check_breckets("{]"));
    EXPECT_FALSE(stack.check_breckets("((())"));
}

TEST(check_brackets, empty_expression_has_correct_brackets) {
    TStackOnMass<int> stack(10);

    EXPECT_TRUE(stack.check_breckets(""));
}

TEST(check_brackets, expression_without_brackets_is_correct) {
    TStackOnMass<int> stack(10);

    EXPECT_TRUE(stack.check_breckets("hello world"));
}
