// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include "../lib_disjoint_set_union/DSU.h"

TEST(DSU, DefaultConstructorCreatesEmpty) {
    DSU dsu;
    EXPECT_EQ(dsu.get_size(), 0u);
}

TEST(DSU, ConstructorWithSize) {
    DSU dsu(10);
    EXPECT_EQ(dsu.get_size(), 10u);
}

TEST(DSU, ConstructorWithSizeOne) {
    DSU dsu(1);
    EXPECT_EQ(dsu.get_size(), 1u);
    EXPECT_EQ(dsu.find(0), 0u);
}

TEST(DSU, FindReturnsSelfForSingleton) {
    DSU dsu(5);
    for (size_t i = 0; i < 5; ++i) {
        EXPECT_EQ(dsu.find(i), i);
    }
}

TEST(DSU, FindIsIdempotent) {
    DSU dsu(5);
    EXPECT_EQ(dsu.find(2), 2u);
    EXPECT_EQ(dsu.find(2), 2u);
    EXPECT_EQ(dsu.find(2), dsu.find(2));
}

TEST(DSU, FindOnConstReferenceIsIdempotent) {
    DSU dsu(5);
    dsu.unification(0, 1);
    const DSU& cdsu = dsu;
    EXPECT_EQ(cdsu.find(0), cdsu.find(1));
    EXPECT_EQ(cdsu.find(0), cdsu.find(0));
}

TEST(DSU, UnificationMakesSameRoot) {
    DSU dsu(5);
    dsu.unification(0, 1);
    EXPECT_EQ(dsu.find(0), dsu.find(1));
}

TEST(DSU, UnificationIsSymmetric) {
    DSU dsu(4);
    dsu.unification(2, 3);
    EXPECT_EQ(dsu.find(3), dsu.find(2));
}

TEST(DSU, UnificationTransitive) {
    DSU dsu(5);
    dsu.unification(0, 1);
    dsu.unification(1, 2);
    dsu.unification(3, 4);

    EXPECT_EQ(dsu.find(0), dsu.find(2));
    EXPECT_EQ(dsu.find(3), dsu.find(4));
    EXPECT_NE(dsu.find(0), dsu.find(3));
}

TEST(DSU, UnificationSameElementDoesNothing) {
    DSU dsu(3);
    size_t root_before = dsu.find(1);
    dsu.unification(1, 1);
    EXPECT_EQ(dsu.find(1), root_before);
}

TEST(DSU, UnificationSameSetIsIdempotent) {
    DSU dsu(3);
    dsu.unification(0, 1);
    size_t root_before = dsu.find(0);
    dsu.unification(0, 1);
    dsu.unification(1, 0);
    EXPECT_EQ(dsu.find(0), root_before);
    EXPECT_EQ(dsu.find(1), root_before);
}

TEST(DSU, UnificationAcrossComponents) {
    DSU dsu(6);
    dsu.unification(0, 1);
    dsu.unification(1, 2);
    dsu.unification(3, 4);
    dsu.unification(4, 5);

    EXPECT_NE(dsu.find(0), dsu.find(3));

    dsu.unification(2, 3);

    EXPECT_EQ(dsu.find(0), dsu.find(5));
    EXPECT_EQ(dsu.find(1), dsu.find(4));
    EXPECT_EQ(dsu.find(2), dsu.find(3));
}

TEST(DSU, AllElementsInOneSet) {
    DSU dsu(100);
    for (size_t i = 1; i < 100; ++i) {
        dsu.unification(0, i);
    }
    size_t root = dsu.find(0);
    for (size_t i = 0; i < 100; ++i) {
        EXPECT_EQ(dsu.find(i), root);
    }
}

TEST(DSU, DisjointSetsRemainDisjoint) {
    DSU dsu(6);
    dsu.unification(0, 1);
    dsu.unification(1, 2);
    dsu.unification(3, 4);

    EXPECT_NE(dsu.find(0), dsu.find(3));
    EXPECT_NE(dsu.find(0), dsu.find(5));
    EXPECT_NE(dsu.find(3), dsu.find(5));
}

TEST(DSU, PathCompressionCoversWholeChain) {
    DSU dsu(5);
    dsu.unification(0, 1);
    dsu.unification(1, 2);
    dsu.unification(2, 3);
    dsu.unification(3, 4);

    size_t root = dsu.find(4);
    EXPECT_EQ(dsu.find(3), root);
    EXPECT_EQ(dsu.find(2), root);
    EXPECT_EQ(dsu.find(1), root);
    EXPECT_EQ(dsu.find(0), root);
}

TEST(DSU, FindAfterManyUnionsIsCorrect) {
    DSU dsu(50);
    for (size_t i = 1; i < 50; ++i) {
        dsu.unification(i - 1, i);
    }
    size_t root = dsu.find(0);
    for (size_t i = 0; i < 50; ++i) {
        EXPECT_EQ(dsu.find(i), root);
    }
}
