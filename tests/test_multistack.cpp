// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include <string>

#include "../lib_multistack/MultiStack.h"

TEST(MultiStackInitial, CountAndSize) {
    MultiStack<int> ms(3, 14);
    EXPECT_TRUE(ms.is_emphy());
    EXPECT_FALSE(ms.is_full());
}

TEST(MultiStackInitial, AllStacksEmpty) {
    MultiStack<int> ms(3, 14);
    EXPECT_TRUE(ms.is_emphy(0));
    EXPECT_TRUE(ms.is_emphy(1));
    EXPECT_TRUE(ms.is_emphy(2));
}

TEST(MultiStackInitial, AllStacksNotFull) {
    MultiStack<int> ms(3, 14);
    EXPECT_FALSE(ms.is_full(0));
    EXPECT_FALSE(ms.is_full(1));
    EXPECT_FALSE(ms.is_full(2));
}

TEST(MultiStackInitial, ZeroCountBecomesOne) {
    MultiStack<int> ms(0, 5);
    EXPECT_TRUE(ms.is_emphy());
    ms.push(0, 42);
    EXPECT_EQ(ms.top(0), 42);
}

TEST(MultiStackPushPop, LifoOrder) {
    MultiStack<int> ms(2, 6);
    ms.push(0, 10);
    ms.push(0, 20);
    ms.push(1, 30);

    EXPECT_EQ(ms.top(0), 20);
    EXPECT_EQ(ms.top(1), 30);

    EXPECT_EQ(ms.pop(0), 20);
    EXPECT_EQ(ms.top(0), 10);
    EXPECT_EQ(ms.pop(0), 10);
    EXPECT_TRUE(ms.is_emphy(0));
}

TEST(MultiStackPushPop, PopEmptyReturnsDefault) {
    MultiStack<int> ms(2, 4);
    EXPECT_EQ(ms.pop(0), 0);
}

TEST(MultiStackPushPop, PopInvalidIndexReturnsDefault) {
    MultiStack<int> ms(2, 4);
    EXPECT_EQ(ms.pop(5), 0);
}

TEST(MultiStackPushPop, PushInvalidIndexIgnored) {
    MultiStack<int> ms(2, 4);
    ms.push(5, 99);           
    EXPECT_TRUE(ms.is_emphy());
    EXPECT_EQ(ms.pop(5), 0);
}

TEST(MultiStackPushPop, PushBeyondCapacityIgnored) {
    MultiStack<int> ms(1, 3);
    ms.push(0, 1);
    ms.push(0, 2);
    ms.push(0, 3);
    EXPECT_TRUE(ms.is_full());
    EXPECT_TRUE(ms.is_full(0));

    ms.push(0, 4);            
    EXPECT_EQ(ms.top(0), 3);
    EXPECT_EQ(ms.pop(0), 3);
}

TEST(MultiStackRepack, Pdf) {
    MultiStack<int> ms(3, 14);
    ms.push(0, 3);
    ms.push(0, 7);
    ms.push(2, 4);
    ms.push(2, 9);
    ms.push(2, 8);
    ms.push(2, 4);           
    ms.pop(0);                
    ms.push(0, 4);            
    ms.push(2, 5);            

    size_t s0 = 0;
    size_t s2 = 0;
    while (!ms.is_emphy(0)) {
        ms.pop(0);
        ++s0;
    }
    while (!ms.is_emphy(2)) {
        ms.pop(2);
        ++s2;
    }
    EXPECT_EQ(s0, 2u);
    EXPECT_EQ(s2, 5u);
    EXPECT_TRUE(ms.is_emphy(1));
}

TEST(MultiStackRepack, PdfScenarioFifoValues) {
    MultiStack<int> ms(3, 14);
    ms.push(2, 4);
    ms.push(2, 9);
    ms.push(2, 8);
    ms.push(2, 4);
    ms.push(2, 5);            

    EXPECT_EQ(ms.top(2), 5);
    EXPECT_EQ(ms.pop(2), 5);
    EXPECT_EQ(ms.pop(2), 4);
    EXPECT_EQ(ms.pop(2), 8);
    EXPECT_EQ(ms.pop(2), 9);
    EXPECT_EQ(ms.pop(2), 4);
    EXPECT_TRUE(ms.is_emphy(2));
}

TEST(MultiStackRepack, EmptyStackGetsCapacity) {
    MultiStack<int> ms(3, 6);
    ms.push(0, 1);
    ms.push(0, 2);
    ms.push(2, 3);            
    EXPECT_NO_THROW(ms.push(1, 42));
    EXPECT_EQ(ms.top(1), 42);
}

TEST(MultiStackRepack, RepackKeepsOtherStacksIntact) {
    MultiStack<int> ms(2, 10);          
    for (int i = 0; i < 5; ++i) {
        ms.push(0, 100 + i);            
    }
    ms.push(1, 999);                    
    ms.push(0, 200);                    

    EXPECT_EQ(ms.pop(0), 200);
    EXPECT_EQ(ms.pop(0), 104);
    EXPECT_EQ(ms.pop(0), 103);
    EXPECT_EQ(ms.pop(0), 102);
    EXPECT_EQ(ms.pop(0), 101);
    EXPECT_EQ(ms.pop(0), 100);
    EXPECT_TRUE(ms.is_emphy(0));

    EXPECT_EQ(ms.pop(1), 999);          
    EXPECT_TRUE(ms.is_emphy(1));
    EXPECT_TRUE(ms.is_emphy());
}

TEST(MultiStackState, GlobalFullWhenAllMemoryUsed) {
    MultiStack<int> ms(2, 4);
    ms.push(0, 1);
    ms.push(0, 2);
    ms.push(1, 3);
    ms.push(1, 4);
    EXPECT_TRUE(ms.is_full());
    EXPECT_FALSE(ms.is_emphy());
}

TEST(MultiStackState, PerStackFullIndependent) {
    MultiStack<int> ms(2, 6);
    for (int i = 0; i < 3; ++i) {
        ms.push(0, i);
    }
    EXPECT_TRUE(ms.is_full(0));
    EXPECT_FALSE(ms.is_full(1));
    EXPECT_FALSE(ms.is_full());
}

TEST(MultiStackState, InvalidIndexIsEmphyAndFull) {
    MultiStack<int> ms(2, 4);
    EXPECT_TRUE(ms.is_emphy(99));
    EXPECT_TRUE(ms.is_full(99));
}

TEST(MultiStackCopy, CopyConstructorIsDeep) {
    MultiStack<int> a(2, 8);
    a.push(0, 1);
    a.push(0, 2);
    a.push(1, 3);

    MultiStack<int> b(a);
    b.push(0, 99);

    EXPECT_EQ(a.top(0), 2);
    EXPECT_EQ(b.top(0), 99);
    EXPECT_EQ(a.pop(1), 3);
    EXPECT_EQ(b.pop(1), 3);
}

TEST(MultiStackCopy, CopyPreservesRepackedState) {
    MultiStack<int> a(2, 8);
    for (int i = 0; i < 5; ++i) {
        a.push(0, i);
    }
    MultiStack<int> b(a);
    for (int i = 4; i >= 0; --i) {
        EXPECT_EQ(b.pop(0), i);
    }
    EXPECT_TRUE(b.is_emphy());
    EXPECT_FALSE(a.is_emphy());
}
