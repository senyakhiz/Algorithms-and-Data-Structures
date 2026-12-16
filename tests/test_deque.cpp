// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include <string>
#include <stdexcept>
#include <utility>
#include <algorithm>

#include "../lib_deque/deque.h"

TEST(Deque, DefaultIsEmpty) {
    Deque<int> d(0);
    EXPECT_EQ(d.size(), 0u);
    EXPECT_TRUE(d.is_empty());
}

TEST(Deque, WithCapacityIsEmpty) {
    Deque<int> d(4);
    EXPECT_EQ(d.size(), 0u);
    EXPECT_TRUE(d.is_empty());
}

TEST(Deque, HoldsUpToNWithoutGrowth) {
    Deque<int> d(4);
    d.push_back(0);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    EXPECT_EQ(d.size(), 4u);
    for (size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(d[i], static_cast<int>(i));
    }
}

TEST(DequePush, PushBack) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    EXPECT_EQ(d.size(), 3u);
    EXPECT_EQ(d.front(), 1);
    EXPECT_EQ(d.back(), 3);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 2);
    EXPECT_EQ(d[2], 3);
}

TEST(DequePush, PushFront) {
    Deque<int> d(4);
    d.push_front(1);
    d.push_front(2);
    d.push_front(3);
    EXPECT_EQ(d.size(), 3u);
    EXPECT_EQ(d.front(), 3);
    EXPECT_EQ(d.back(), 1);
    EXPECT_EQ(d[0], 3);
    EXPECT_EQ(d[1], 2);
    EXPECT_EQ(d[2], 1);
}

TEST(DequePush, PushMixed) {
    Deque<int> d(4);
    d.push_back(2);
    d.push_front(1);
    d.push_back(3);
    d.push_front(0);
    EXPECT_EQ(d.size(), 4u);
    EXPECT_EQ(d[0], 0);
    EXPECT_EQ(d[1], 1);
    EXPECT_EQ(d[2], 2);
    EXPECT_EQ(d[3], 3);
}

TEST(DequePop, PopFront) {
    Deque<int> d(4);
    d.push_back(10);
    d.push_back(20);
    d.pop_front();
    EXPECT_EQ(d.size(), 1u);
    EXPECT_EQ(d.front(), 20);
    d.pop_front();
    EXPECT_TRUE(d.is_empty());
}

TEST(DequePop, PopBack) {
    Deque<int> d(4);
    d.push_back(10);
    d.push_back(20);
    d.pop_back();
    EXPECT_EQ(d.size(), 1u);
    EXPECT_EQ(d.back(), 10);
    d.pop_back();
    EXPECT_TRUE(d.is_empty());
}

TEST(DequePop, PopFrontEmptyThrows) {
    Deque<int> d(0);
    EXPECT_THROW(d.pop_front(), std::out_of_range);
}

TEST(DequePop, PopBackEmptyThrows) {
    Deque<int> d(0);
    EXPECT_THROW(d.pop_back(), std::out_of_range);
}

TEST(DequeWrap, GrowAfterPopFront) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.push_back(4);
    d.pop_front();
    d.pop_front();
    d.push_back(5);
    d.push_back(6);
    EXPECT_EQ(d.size(), 4u);
    EXPECT_EQ(d[0], 3);
    EXPECT_EQ(d[1], 4);
    EXPECT_EQ(d[2], 5);
    EXPECT_EQ(d[3], 6);
}

TEST(DequeWrap, AutoResizeWhenFull) {
    Deque<int> d(4);
    for (int i = 0; i < 4; ++i) d.push_back(i);
    d.push_back(4);
    EXPECT_EQ(d.size(), 5u);
    EXPECT_EQ(d.front(), 0);
    EXPECT_EQ(d.back(), 4);
}

TEST(DequeWrap, PushFrontWraps) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.push_back(4);
    d.pop_back();
    d.pop_back();
    d.push_front(0);
    d.push_front(-1);
    EXPECT_EQ(d.size(), 4u);
    EXPECT_EQ(d[0], -1);
    EXPECT_EQ(d[1], 0);
    EXPECT_EQ(d[2], 1);
    EXPECT_EQ(d[3], 2);
}

TEST(Deque, CopyCtor) {
    Deque<int> src(4);
    src.push_back(1);
    src.push_back(2);
    src.push_back(3);
    Deque<int> copy(src);
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_EQ(copy[0], 1);
    EXPECT_EQ(copy[1], 2);
    EXPECT_EQ(copy[2], 3);
    copy.push_back(4);
    EXPECT_EQ(src.size(), 3u);
    EXPECT_EQ(copy.size(), 4u);
}

TEST(Deque, CopyFromWrapped) {
    Deque<int> src(4);
    src.push_back(1);
    src.push_back(2);
    src.push_back(3);
    src.pop_front();
    src.push_back(4);
    Deque<int> copy(src);
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_EQ(copy[0], 2);
    EXPECT_EQ(copy[1], 3);
    EXPECT_EQ(copy[2], 4);
}

TEST(Deque, CopyAssignment) {
    Deque<int> a(4);
    a.push_back(1);
    a.push_back(2);
    Deque<int> b(2);
    b.push_back(9);
    b = a;
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b[0], 1);
    EXPECT_EQ(b[1], 2);
}

TEST(Deque, SelfAssignment) {
    Deque<int> a(4);
    a.push_back(1);
    a.push_back(2);
    a = a;
    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(a[0], 1);
    EXPECT_EQ(a[1], 2);
}

TEST(Deque, MoveCtor) {
    Deque<int> src(4);
    src.push_back(1);
    src.push_back(2);
    Deque<int> dst(std::move(src));
    EXPECT_EQ(dst.size(), 2u);
    EXPECT_EQ(dst[0], 1);
    EXPECT_EQ(dst[1], 2);
    EXPECT_EQ(src.size(), 0u);
}

TEST(Deque, MovedFromIsUsable) {
    Deque<int> src(4);
    src.push_back(1);
    Deque<int> dst(std::move(src));
    src.push_back(99);
    EXPECT_EQ(src.size(), 1u);
    EXPECT_EQ(src[0], 99);
}

TEST(Deque, MoveAssignment) {
    Deque<int> a(4);
    a.push_back(1);
    a.push_back(2);
    Deque<int> b(2);
    b = std::move(a);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b[0], 1);
    EXPECT_EQ(a.size(), 0u);
}

TEST(DequeInsert, Middle) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(3);
    d.insert(2, 1);
    EXPECT_EQ(d.size(), 3u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 2);
    EXPECT_EQ(d[2], 3);
}

TEST(DequeInsert, Front) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.insert(0, 0);
    EXPECT_EQ(d.size(), 3u);
    EXPECT_EQ(d[0], 0);
    EXPECT_EQ(d[1], 1);
    EXPECT_EQ(d[2], 2);
}

TEST(DequeInsert, Back) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.insert(3, 2);
    EXPECT_EQ(d.size(), 3u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 2);
    EXPECT_EQ(d[2], 3);
}

TEST(DequeInsert, IntoFullTriggersResize) {
    Deque<int> d(2);
    d.push_back(1);
    d.push_back(2);
    d.insert(3, 1);
    EXPECT_EQ(d.size(), 3u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 3);
    EXPECT_EQ(d[2], 2);
}

TEST(DequeInsert, OutOfRangeThrows) {
    Deque<int> d(4);
    d.push_back(1);
    EXPECT_THROW(d.insert(7, 5), std::out_of_range);
}

TEST(DequeErase, Middle) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.erase(1);
    EXPECT_EQ(d.size(), 2u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 3);
}

TEST(DequeErase, Front) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.erase(0);
    EXPECT_EQ(d.size(), 2u);
    EXPECT_EQ(d.front(), 2);
    EXPECT_EQ(d.back(), 3);
}

TEST(DequeErase, Back) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.erase(2);
    EXPECT_EQ(d.size(), 2u);
    EXPECT_EQ(d.front(), 1);
    EXPECT_EQ(d.back(), 2);
}

TEST(DequeErase, OutOfRangeThrows) {
    Deque<int> d(4);
    d.push_back(1);
    EXPECT_THROW(d.erase(5), std::out_of_range);
}

TEST(DequeClear, ClearsAndReusable) {
    Deque<int> d(4);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.clear();
    EXPECT_EQ(d.size(), 0u);
    EXPECT_TRUE(d.is_empty());
    d.push_back(7);
    EXPECT_EQ(d.size(), 1u);
    EXPECT_EQ(d[0], 7);
}

TEST(DequeSwap, SwapsContents) {
    Deque<int> a(2);
    Deque<int> b(2);
    a.push_back(1);
    a.push_back(2);
    b.push_back(9);
    a.swap(b);
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a[0], 9);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b[0], 1);
    EXPECT_EQ(b[1], 2);
}

TEST(DequeShrink, KeepsContents) {
    Deque<int> d(16);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.shrink_to_fit();
    EXPECT_EQ(d.size(), 3u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 2);
    EXPECT_EQ(d[2], 3);
}

TEST(DequeShrink, PushAfterShrink) {
    Deque<int> d(16);
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.shrink_to_fit();
    d.push_back(4);
    EXPECT_EQ(d.size(), 4u);
    EXPECT_EQ(d[3], 4);
}

TEST(DequeShrink, EmptyDeque) {
    Deque<int> d(10);
    d.shrink_to_fit();
    EXPECT_TRUE(d.is_empty());
    d.push_back(5);
    EXPECT_EQ(d.size(), 1u);
    EXPECT_EQ(d[0], 5);
}
