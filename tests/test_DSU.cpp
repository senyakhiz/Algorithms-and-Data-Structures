// Copyright 2026 Ksenia Kh

#include <gtest/gtest.h>
#include "../lib_disjoint_set_union/DSU.h"

TEST(DSUTest, constructor_create) {
    DSU dsu0(8);
    for (size_t i = 0; i < dsu0.get_size(); i++) {

    }

    EXPECT_EQ(8, dsu0.get_size());
}
