// Copyright 2026 Daniil506

#include "lib_multi_stack/multi_stack.h"
#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

TEST(MultiStackConstructorTest, CreatesEmptyStacks) {
    MultiStack<int> stacks(3, 14);

    EXPECT_TRUE(stacks.is_empty());
    EXPECT_FALSE(stacks.is_full());
    EXPECT_TRUE(stacks.is_empty(0));
    EXPECT_TRUE(stacks.is_empty(1));
    EXPECT_TRUE(stacks.is_empty(2));
}

TEST(MultiStackPushPopTest, KeepsElementsInLifoOrder) {
    MultiStack<int> stacks(3, 14);

    stacks.push(0, 3);
    stacks.push(0, 7);
    stacks.push(0, 9);

    EXPECT_EQ(stacks.top(0), 9);
    EXPECT_EQ(stacks.pop(0), 9);
    EXPECT_EQ(stacks.pop(0), 7);
    EXPECT_EQ(stacks.pop(0), 3);
    EXPECT_TRUE(stacks.is_empty(0));
}

TEST(MultiStackPushPopTest, KeepsStacksIndependent) {
    MultiStack<int> stacks(3, 14);

    stacks.push(0, 10);
    stacks.push(1, 20);
    stacks.push(2, 30);

    EXPECT_EQ(stacks.pop(0), 10);
    EXPECT_EQ(stacks.pop(1), 20);
    EXPECT_EQ(stacks.pop(2), 30);
    EXPECT_TRUE(stacks.is_empty());
}

TEST(MultiStackRepackTest, MatchesTeacherExample) {
    MultiStack<int> stacks(3, 14);

    stacks.push(0, 3);
    stacks.push(0, 7);
    stacks.push(2, 4);
    stacks.push(2, 9);
    stacks.push(2, 8);
    stacks.push(2, 4);

    EXPECT_EQ(stacks.pop(0), 7);
    stacks.push(0, 4);
    stacks.push(2, 5);

    EXPECT_EQ(stacks.top(0), 4);
    EXPECT_EQ(stacks.top(2), 5);
    EXPECT_EQ(stacks.pop(2), 5);
    EXPECT_EQ(stacks.pop(2), 4);
    EXPECT_EQ(stacks.pop(2), 8);
    EXPECT_EQ(stacks.pop(2), 9);
    EXPECT_EQ(stacks.pop(2), 4);
    EXPECT_EQ(stacks.pop(0), 4);
    EXPECT_EQ(stacks.pop(0), 3);
}

TEST(MultiStackRepackTest, RepackCanHappenMoreThanOnce) {
    MultiStack<int> stacks(3, 12);

    stacks.push(0, 1);
    stacks.push(0, 2);
    stacks.push(0, 3);
    stacks.push(0, 4);
    stacks.push(0, 5);
    stacks.push(0, 6);
    stacks.push(0, 7);
    stacks.push(0, 8);
    stacks.push(0, 9);
    stacks.push(0, 10);
    stacks.push(0, 11);
    stacks.push(0, 12);

    EXPECT_TRUE(stacks.is_full());
    EXPECT_EQ(stacks.pop(0), 12);
    EXPECT_EQ(stacks.pop(0), 11);
    EXPECT_EQ(stacks.pop(0), 10);
}

TEST(MultiStackCapacityTest, ReportsStackAndSharedCapacity) {
    MultiStack<int> stacks(2, 4);

    EXPECT_FALSE(stacks.is_full(0));
    stacks.push(0, 1);
    stacks.push(0, 2);
    EXPECT_TRUE(stacks.is_full(0));
    EXPECT_FALSE(stacks.is_full());

    stacks.push(0, 3);
    stacks.push(0, 4);
    EXPECT_TRUE(stacks.is_full());
}

TEST(MultiStackValidationTest, RejectsZeroStackCount) {
    EXPECT_THROW(MultiStack<int>(0, 10), std::invalid_argument);
}

TEST(MultiStackValidationTest, RejectsInvalidStackIndex) {
    MultiStack<int> stacks(3, 14);

    EXPECT_THROW(stacks.push(3, 1), std::out_of_range);
    EXPECT_THROW(stacks.pop(3), std::out_of_range);
    EXPECT_THROW(stacks.top(3), std::out_of_range);
    EXPECT_THROW(stacks.is_empty(3), std::out_of_range);
    EXPECT_THROW(stacks.is_full(3), std::out_of_range);
}

TEST(MultiStackValidationTest, RejectsPopFromEmptyStack) {
    MultiStack<int> stacks(3, 14);

    EXPECT_THROW(stacks.pop(0), std::out_of_range);
    EXPECT_THROW(stacks.top(0), std::out_of_range);
}

TEST(MultiStackValidationTest, RejectsPushWhenSharedMemoryIsFull) {
    MultiStack<int> stacks(2, 3);

    stacks.push(0, 1);
    stacks.push(0, 2);
    stacks.push(1, 3);

    EXPECT_TRUE(stacks.is_full());
    EXPECT_THROW(stacks.push(0, 4), std::out_of_range);
}

TEST(MultiStackTemplateTest, WorksWithStringValues) {
    MultiStack<std::string> stacks(2, 6);

    stacks.push(0, "first");
    stacks.push(0, "second");
    stacks.push(0, "third");

    EXPECT_EQ(stacks.pop(0), "third");
    EXPECT_EQ(stacks.pop(0), "second");
    EXPECT_EQ(stacks.pop(0), "first");
}
