// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include <string>
#include <utility>
#include <algorithm>

#include "../lib_double_linked_list/double_linked_list.h"

TEST(DListTest, EmptyOnConstruction) {
    List<int> lst;
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0u);
}

TEST(DListTest, PushBack) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    EXPECT_EQ(lst.size(), 3u);
    EXPECT_EQ(lst.front(), 1);
    EXPECT_EQ(lst.back(), 3);
}

TEST(DListTest, PushFront) {
    List<int> lst;
    lst.push_front(3);
    lst.push_front(2);
    lst.push_front(1);
    EXPECT_EQ(lst.size(), 3u);
    EXPECT_EQ(lst.front(), 1);
    EXPECT_EQ(lst.back(), 3);
}

TEST(DListTest, PopBack) {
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

TEST(DListTest, PopFront) {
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

TEST(DListTest, PopOnEmpty) {
    List<int> lst;
    lst.pop_back();
    lst.pop_front();
    EXPECT_TRUE(lst.empty());
}

TEST(DListTest, PopSingleElement) {
    List<int> lst;
    lst.push_back(7);
    lst.pop_back();
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0u);

    lst.push_back(8);
    lst.pop_front();
    EXPECT_TRUE(lst.empty());
}

TEST(DListTest, CopyConstructorDeep) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    List<int> copy(lst);
    copy.push_back(99);
    EXPECT_EQ(lst.size(), 3u);
    EXPECT_EQ(copy.size(), 4u);
    EXPECT_EQ(copy.back(), 99);
}

TEST(DListTest, SelfAssignment) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst = lst;
    EXPECT_EQ(lst.size(), 2u);
    EXPECT_EQ(lst.front(), 1);
    EXPECT_EQ(lst.back(), 2);
}

TEST(DListTest, MoveConstructor) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    List<int> moved(std::move(lst));
    EXPECT_EQ(moved.size(), 2u);
    EXPECT_TRUE(lst.empty());
}

TEST(DListTest, MoveAssignment) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    List<int> other;
    other = std::move(lst);
    EXPECT_EQ(other.size(), 2u);
    EXPECT_TRUE(lst.empty());
}

TEST(DListTest, Reverse) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    lst.reverse();
    EXPECT_EQ(lst.front(), 3);
    EXPECT_EQ(lst.back(), 1);
    lst.pop_front();
    EXPECT_EQ(lst.front(), 2);
    lst.pop_back();
    EXPECT_EQ(lst.front(), 2);
    EXPECT_EQ(lst.back(), 2);
    EXPECT_EQ(lst.size(), 1u);
}

TEST(DListTest, Remove) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(1);
    lst.push_back(3);
    lst.push_back(1);
    lst.remove(1);
    EXPECT_EQ(lst.size(), 2u);
    EXPECT_EQ(lst.front(), 2);
    EXPECT_EQ(lst.back(), 3);
}

TEST(DListTest, RemoveHeadAndTail) {
    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    lst.remove(1);
    EXPECT_EQ(lst.front(), 2);
    EXPECT_EQ(lst.size(), 2u);
    lst.remove(3);
    EXPECT_EQ(lst.back(), 2);
    EXPECT_EQ(lst.size(), 1u);
}

TEST(DListTest, WorksWithStrings) {
    List<std::string> lst;
    lst.push_back("a");
    lst.push_back("b");
    lst.push_front("z");
    EXPECT_EQ(lst.front(), "z");
    EXPECT_EQ(lst.back(), "b");
    EXPECT_EQ(lst.size(), 3u);
}
