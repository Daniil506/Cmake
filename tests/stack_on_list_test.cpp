// Copyright 2026 Daniil506

#include <gtest/gtest.h>
#include <algorithm>
#include <stdexcept>

#include "lib_stack_on_list/stack_on_list.h"

TEST(ListStackTest, EmptyStack) {
    StackOnList<int> stack;

    EXPECT_TRUE(stack.is_empty());
    EXPECT_EQ(stack.size(), 0u);
    EXPECT_THROW(stack.pop(), std::out_of_range);
    EXPECT_THROW(stack.top(), std::out_of_range);
}

TEST(ListStackTest, PushAndTop) {
    StackOnList<int> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);

    EXPECT_FALSE(stack.is_empty());
    EXPECT_EQ(stack.size(), 3u);
    EXPECT_EQ(stack.top(), 30);
    stack.top() = 40;
    EXPECT_EQ(stack.top(), 40);
}

TEST(ListStackTest, Lifo) {
    StackOnList<int> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);

    EXPECT_EQ(stack.pop(), 30);
    EXPECT_EQ(stack.pop(), 20);
    EXPECT_EQ(stack.pop(), 10);
    EXPECT_TRUE(stack.is_empty());
    EXPECT_EQ(stack.size(), 0u);
}

TEST(ListStackTest, Copy) {
    StackOnList<int> stack;
    stack.push(10);
    stack.push(20);

    StackOnList<int> copy(stack);
    copy.top() = 50;
    EXPECT_EQ(stack.top(), 20);
    EXPECT_EQ(copy.top(), 50);
    EXPECT_EQ(copy.size(), stack.size());
    copy = stack;
    EXPECT_EQ(copy.top(), 20);
}

TEST(ListStackTest, ClearAndReuse) {
    StackOnList<int> stack;
    stack.push(10);
    stack.push(20);
    stack.clear();

    EXPECT_TRUE(stack.is_empty());
    stack.push(30);
    EXPECT_EQ(stack.pop(), 30);
    EXPECT_TRUE(stack.is_empty());
}
