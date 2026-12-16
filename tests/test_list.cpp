// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include <utility>
#include <algorithm>
#include <string>
#include "../lib_list/list.h"

TEST(ListTest, EmptyOnConstruction) {
    List<int> lst;
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0u);
}

TEST(ListTest, PushBack) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    EXPECT_FALSE(lst.empty());
    EXPECT_EQ(lst.size(), 3u);
    EXPECT_EQ(lst.front(), 1);
    EXPECT_EQ(lst.back(), 3);
}

TEST(ListTest, PushFront) {
    List<int> lst;
    lst.push_front(3);
    lst.push_front(2);
    lst.push_front(1);
    EXPECT_EQ(lst.size(), 3u);
    EXPECT_EQ(lst.front(), 1);
    EXPECT_EQ(lst.back(), 3);
}

TEST(ListTest, PushFrontIntoEmpty) {
    List<int> lst;
    lst.push_front(42);
    EXPECT_EQ(lst.size(), 1u);
    EXPECT_EQ(lst.front(), 42);
    EXPECT_EQ(lst.back(), 42);
}

TEST(ListTest, PopBack) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    lst.pop_back();
    EXPECT_EQ(lst.size(), 2u);
    EXPECT_EQ(lst.back(), 2);
    lst.pop_back();
    lst.pop_back();
    EXPECT_TRUE(lst.empty());
}

TEST(ListTest, PopFront) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    lst.pop_front();
    EXPECT_EQ(lst.size(), 2u);
    EXPECT_EQ(lst.front(), 2);
    lst.pop_front();
    lst.pop_front();
    EXPECT_TRUE(lst.empty());
}

TEST(ListTest, PopOnEmpty) {
    List<int> lst;
    lst.pop_back();
    lst.pop_front();
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0u);
}

TEST(ListTest, Clear) {
    List<int> lst;
    for (int i = 0; i < 10; ++i) {
        lst.push_back(i);
    }
    lst.clear();
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0u);
}

TEST(ListTest, CopyConstructor) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    List<int> copy(lst);
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_EQ(copy.front(), 1);
    EXPECT_EQ(copy.back(), 3);
}

TEST(ListTest, CopyAssignment) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    List<int> other;
    other.push_back(100);
    other = lst;
    EXPECT_EQ(other.size(), 2u);
    EXPECT_EQ(other.front(), 1);
    EXPECT_EQ(other.back(), 2);
}

TEST(ListTest, SelfAssignment) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst = lst;
    EXPECT_EQ(lst.size(), 2u);
    EXPECT_EQ(lst.front(), 1);
    EXPECT_EQ(lst.back(), 2);
}

TEST(ListTest, MoveConstructor) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    List<int> moved(std::move(lst));
    EXPECT_EQ(moved.size(), 2u);
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0u);
}

TEST(ListTest, MoveAssignment) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    List<int> other;
    other.push_back(100);
    other = std::move(lst);
    EXPECT_EQ(other.size(), 2u);
    EXPECT_EQ(other.front(), 1);
    EXPECT_TRUE(lst.empty());
}

//TEST(ListTest, Iterator) {
//    List<int> lst;
//    lst.push_back(1);
//    lst.push_back(2);
//    lst.push_back(3);
//    int sum = 0;
//    for (int v : lst) {
//        sum += v;
//    }
//    EXPECT_EQ(sum, 6);
//}
//
//TEST(ListTest, IteratorEmpty) {
//    List<int> lst;
//    EXPECT_EQ(lst.begin(), lst.end());
//    size_t count = 0;
//    for (auto it = lst.begin(); it != lst.end(); ++it) {
//        ++count;
//    }
//    EXPECT_EQ(count, 0u);
//}

TEST(ListTest, WorksWithStrings) {
    List<std::string> lst;
    lst.push_back("hello");
    lst.push_back("world");
    EXPECT_EQ(lst.front(), "hello");
    EXPECT_EQ(lst.back(), "world");
    lst.push_front("start");
    EXPECT_EQ(lst.front(), "start");
    EXPECT_EQ(lst.size(), 3u);
}
