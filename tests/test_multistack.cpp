// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include <string>

#include "../lib_multistack/MultiStack.h"

TEST(MultiStackTest, ConstructorInitialState) {
    MultiStack<int> s(10, 3);  // seg = 10 / 3 = 3, _size = 9
    EXPECT_TRUE(s.is_emphy());
    EXPECT_FALSE(s.is_full());
    for (size_t i = 0; i < 3; ++i) {
        EXPECT_TRUE(s.is_emphy(i));
        EXPECT_FALSE(s.is_full(i));
    }
}

TEST(MultiStackTest, PushTopPopSingleStack) {
    MultiStack<int> s(10, 2);
    s.push(0, 42);
    EXPECT_EQ(s.top(0), 42);
    EXPECT_FALSE(s.is_emphy(0));

    s.push(0, 43);
    EXPECT_EQ(s.top(0), 43);

    EXPECT_EQ(s.pop(0), 43);
    EXPECT_EQ(s.top(0), 42);
    EXPECT_EQ(s.pop(0), 42);
    EXPECT_TRUE(s.is_emphy(0));
}

TEST(MultiStackTest, IndependentStacks) {
    MultiStack<int> s(6, 3); 
    s.push(0, 1);
    s.push(1, 2);
    s.push(2, 3);

    EXPECT_EQ(s.top(0), 1);
    EXPECT_EQ(s.top(1), 2);
    EXPECT_EQ(s.top(2), 3);

    EXPECT_EQ(s.pop(1), 2);
    EXPECT_TRUE(s.is_emphy(1));
    EXPECT_EQ(s.top(0), 1);
    EXPECT_EQ(s.top(2), 3);
}

TEST(MultiStackTest, GlobalEmptyAndFull) {
    MultiStack<int> s(4, 2); 
    EXPECT_TRUE(s.is_emphy());
    EXPECT_FALSE(s.is_full());

    s.push(0, 1);
    s.push(0, 2);
    s.push(1, 3);
    EXPECT_FALSE(s.is_emphy());
    EXPECT_FALSE(s.is_full());

    s.push(1, 4);
    EXPECT_TRUE(s.is_full());
}

TEST(MultiStackTest, FullSingleStackIgnoredPush) {
    MultiStack<int> s(4, 2);
    s.push(0, 1);
    s.push(0, 2);
    EXPECT_TRUE(s.is_full(0));
    EXPECT_FALSE(s.is_full(1));

    s.push(0, 99); 
    EXPECT_EQ(s.top(0), 2);
    EXPECT_TRUE(s.is_full(0));
}

TEST(MultiStackTest, PopEmptyReturnsDefault) {
    MultiStack<int> s(4, 2);
    EXPECT_EQ(s.pop(0), 0);
    EXPECT_TRUE(s.is_emphy(0));
    EXPECT_TRUE(s.is_emphy());

    s.push(0, 5);
    EXPECT_EQ(s.pop(0), 5);
    EXPECT_EQ(s.pop(0), 0); 
    EXPECT_TRUE(s.is_emphy());
}

TEST(MultiStackTest, InvalidStackNumber) {
    MultiStack<int> s(6, 2);

    s.push(5, 100); 
    EXPECT_TRUE(s.is_emphy(5));
    EXPECT_FALSE(s.is_full(5));
    EXPECT_EQ(s.pop(5), 0);

    EXPECT_TRUE(s.is_emphy());  
}

TEST(MultiStackTest, ResetReallocatesAndClears) {
    MultiStack<int> s(4, 2);
    s.push(0, 1);
    s.push(1, 2);
    EXPECT_FALSE(s.is_emphy());

    s.reset(10); 
    EXPECT_TRUE(s.is_emphy());
    EXPECT_FALSE(s.is_full());

    for (size_t i = 0; i < 5; ++i) {
        s.push(0, static_cast<int>(i));
    }
    EXPECT_TRUE(s.is_full(0));
    EXPECT_FALSE(s.is_full(1));
    EXPECT_EQ(s.top(0), 4);
}

TEST(MultiStackTest, CopyConstructor) {
    MultiStack<int> a(6, 2);
    a.push(0, 1);
    a.push(0, 2);
    a.push(1, 3);

    MultiStack<int> b(a);
    EXPECT_EQ(b.top(0), 2);
    EXPECT_EQ(b.top(1), 3);
    EXPECT_FALSE(b.is_emphy(0));

    EXPECT_EQ(b.pop(0), 2);
    EXPECT_EQ(a.top(0), 2);  
    EXPECT_EQ(a.pop(0), 2);
    EXPECT_EQ(a.pop(0), 1);
}

TEST(MultiStackTest, StringType) {
    MultiStack<std::string> s(4, 2);
    s.push(0, "hello");
    EXPECT_EQ(s.top(0), "hello");
    s.push(0, "world");
    EXPECT_EQ(s.pop(0), "world");
    EXPECT_EQ(s.pop(0), "hello");
    EXPECT_TRUE(s.is_emphy(0));
}

TEST(MultiStackTest, ZeroSizeConstructor) {
    MultiStack<int> s(0, 2); 
    s.push(0, 7);
    EXPECT_EQ(s.top(0), 7);
    EXPECT_TRUE(s.is_full(0));
}

TEST(MultiStackTest, ZeroCountConstructor) {
    MultiStack<int> s(5, 0);  
    s.push(0, 7);
    EXPECT_EQ(s.top(0), 7);
    EXPECT_EQ(s.pop(0), 7);
}

TEST(MultiStackTest, ResetZeroSize) {
    MultiStack<int> s(4, 2);
    s.push(0, 1);
    s.reset(0);  
    EXPECT_TRUE(s.is_emphy());
    s.push(0, 5);
    EXPECT_EQ(s.top(0), 5);
    EXPECT_TRUE(s.is_full(0));
}