// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>

#include <algorithm>
#include <string>

#include "../lib_stack_on_list/stack_on_list.h"

TEST(StackTest, EmptyOnConstruction) {
    Stack<int> s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(StackTest, PushPopLifo) {
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(s.size(), 3u);
    EXPECT_EQ(s.top(), 3);

    s.pop();
    EXPECT_EQ(s.top(), 2);
    EXPECT_EQ(s.size(), 2u);

    s.pop();
    s.pop();
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, TopIsMutable) {
    Stack<int> s;
    s.push(10);
    s.top() = 42;      
    EXPECT_EQ(s.top(), 42);
}

TEST(StackTest, PopOnEmpty) {
    Stack<int> s;
    s.pop();   
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, Clear) {
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    s.clear();
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(StackTest, CopyIsIndependent) {
    Stack<int> s;
    s.push(1);
    s.push(2);

    Stack<int> copy(s);
    copy.push(99);

    EXPECT_EQ(s.size(), 2u);
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_EQ(copy.top(), 99);
}

TEST(StackTest, WorksWithStrings) {
    Stack<std::string> s;
    s.push("a");
    s.push("b");
    EXPECT_EQ(s.top(), "b");
    s.pop();
    EXPECT_EQ(s.top(), "a");
}
