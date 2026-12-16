// Copyright 2026 Daniil506

#include "lib_dsu/dsu.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>

TEST(DSUConstructorTest, EveryElementStartsInItsOwnSet) {
    DSU dsu(9);

    for (std::size_t element = 1; element <= 9; ++element) {
        EXPECT_EQ(dsu.find(element), element);
    }
}

TEST(DSUUnionTest, JoinsTwoDifferentSets) {
    DSU dsu(5);

    dsu.unite(1, 4);

    EXPECT_EQ(dsu.find(1), dsu.find(4));
}

TEST(DSUUnionTest, DoesNotJoinUnrelatedElements) {
    DSU dsu(5);

    dsu.unite(1, 4);

    EXPECT_NE(dsu.find(1), dsu.find(2));
    EXPECT_NE(dsu.find(1), dsu.find(3));
    EXPECT_NE(dsu.find(1), dsu.find(5));
    EXPECT_NE(dsu.find(2), dsu.find(3));
}

TEST(DSUUnionTest, RepeatedUnionDoesNotChangeSet) {
    DSU dsu(4);

    dsu.unite(1, 2);
    dsu.unite(1, 2);
    dsu.unite(2, 1);

    EXPECT_EQ(dsu.find(1), dsu.find(2));
    EXPECT_NE(dsu.find(1), dsu.find(3));
}

TEST(DSUUnionTest, KeepsRootOfTreeWithHigherRank) {
    DSU dsu(5);

    dsu.unite(1, 2);
    dsu.unite(3, 4);
    dsu.unite(1, 3);
    dsu.unite(5, 1);

    EXPECT_EQ(dsu.find(1), 1);
    EXPECT_EQ(dsu.find(2), 1);
    EXPECT_EQ(dsu.find(3), 1);
    EXPECT_EQ(dsu.find(4), 1);
    EXPECT_EQ(dsu.find(5), 1);
}

TEST(DSUFindTest, FindsRootInMultiLevelTree) {
    DSU dsu(4);

    dsu.unite(1, 2);
    dsu.unite(3, 4);
    dsu.unite(1, 3);

    EXPECT_EQ(dsu.find(4), dsu.find(1));
    EXPECT_EQ(dsu.find(3), dsu.find(1));
    EXPECT_EQ(dsu.find(2), dsu.find(1));
}

TEST(DSUExampleTest, MatchesTeacherExample) {
    DSU dsu(9);

    dsu.unite(1, 5);
    dsu.unite(3, 6);
    dsu.unite(2, 6);
    dsu.unite(5, 2);

    EXPECT_EQ(dsu.find(1), 3);
    EXPECT_EQ(dsu.find(2), 3);
    EXPECT_EQ(dsu.find(3), 3);
    EXPECT_EQ(dsu.find(5), 3);
    EXPECT_EQ(dsu.find(6), 3);

    EXPECT_EQ(dsu.find(4), 4);
    EXPECT_EQ(dsu.find(7), 7);
    EXPECT_EQ(dsu.find(8), 8);
    EXPECT_EQ(dsu.find(9), 9);
}

TEST(DSUValidationTest, FindRejectsZero) {
    DSU dsu(5);

    EXPECT_THROW(dsu.find(0), std::out_of_range);
}

TEST(DSUValidationTest, FindRejectsElementGreaterThanSize) {
    DSU dsu(5);

    EXPECT_THROW(dsu.find(6), std::out_of_range);
}

TEST(DSUValidationTest, UnionRejectsInvalidElements) {
    DSU dsu(5);

    EXPECT_THROW(dsu.unite(0, 1), std::out_of_range);
    EXPECT_THROW(dsu.unite(1, 6), std::out_of_range);
}

TEST(DSUValidationTest, EmptyDsuRejectsFind) {
    DSU dsu(0);

    EXPECT_THROW(dsu.find(1), std::out_of_range);
}

TEST(DSUCopyTest, CopyConstructorCreatesIndependentCopy) {
    DSU original(4);
    original.unite(1, 2);

    DSU copy(original);
    original.unite(2, 3);

    EXPECT_EQ(copy.find(1), copy.find(2));
    EXPECT_NE(copy.find(1), copy.find(3));
    EXPECT_EQ(original.find(1), original.find(3));
}

TEST(DSUCopyTest, CopyAssignmentCopiesDifferentSize) {
    DSU original(5);
    original.unite(1, 5);

    DSU assigned(2);
    assigned = original;

    EXPECT_EQ(assigned.find(1), assigned.find(5));
    EXPECT_EQ(assigned.find(2), 2);
    EXPECT_EQ(assigned.find(3), 3);
    EXPECT_EQ(assigned.find(4), 4);
}

TEST(DSUCopyTest, CopyAssignmentCreatesIndependentCopy) {
    DSU original(4);
    original.unite(1, 2);

    DSU assigned(2);
    assigned = original;
    original.unite(2, 3);

    EXPECT_NE(assigned.find(1), assigned.find(3));
    EXPECT_EQ(original.find(1), original.find(3));
}

TEST(DSUCopyTest, SelfAssignmentKeepsSetsUnchanged) {
    DSU dsu(3);
    dsu.unite(1, 2);

    dsu = dsu;

    EXPECT_EQ(dsu.find(1), dsu.find(2));
    EXPECT_NE(dsu.find(1), dsu.find(3));
}
