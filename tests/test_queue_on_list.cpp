// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>

#include <algorithm>
#include <string>

#include "../lib_queue_on_list/queue_on_list.h"

TEST(QueueTest, EmptyOnConstruction) {
    Queue<int> q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0u);
}

TEST(QueueTest, PushPopFifo) {
    Queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);

    EXPECT_EQ(q.size(), 3u);
    EXPECT_EQ(q.front(), 1);
    EXPECT_EQ(q.back(), 3); 

    q.pop();
    EXPECT_EQ(q.front(), 2);
    EXPECT_EQ(q.size(), 2u);

    q.pop();
    EXPECT_EQ(q.front(), 3);
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, FrontAndBackOnSingleElement) {
    Queue<int> q;
    q.push(42);
    EXPECT_EQ(q.front(), 42);
    EXPECT_EQ(q.back(), 42);
}

TEST(QueueTest, PopOnEmpty) {
    Queue<int> q;
    q.pop();  
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, Clear) {
    Queue<int> q;
    q.push(1);
    q.push(2);
    q.clear();
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0u);
}

TEST(QueueTest, CopyIsIndependent) {
    Queue<int> q;
    q.push(1);
    q.push(2);

    Queue<int> copy(q);
    copy.push(99);

    EXPECT_EQ(q.size(), 2u);
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_EQ(copy.back(), 99);
}

TEST(QueueTest, WorksWithStrings) {
    Queue<std::string> q;
    q.push("first");
    q.push("second");
    EXPECT_EQ(q.front(), "first");
    EXPECT_EQ(q.back(), "second");
    q.pop();
    EXPECT_EQ(q.front(), "second");
}
