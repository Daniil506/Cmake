// Copyright 2026 Daniil506

#include <algorithm>
#include <gtest/gtest.h>
#include <stdexcept>

#include "lib_queue_on_list/queue_on_list.h"

TEST(ListQueueTest, EmptyQueue) {
    QueueOnList<int> queue;

    EXPECT_TRUE(queue.is_empty());
    EXPECT_EQ(queue.size(), 0u);
    EXPECT_THROW(queue.pop(), std::out_of_range);
    EXPECT_THROW(queue.front(), std::out_of_range);
    EXPECT_THROW(queue.back(), std::out_of_range);
}

TEST(ListQueueTest, PushAndAccess) {
    QueueOnList<int> queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);

    EXPECT_FALSE(queue.is_empty());
    EXPECT_EQ(queue.size(), 3u);
    EXPECT_EQ(queue.front(), 10);
    EXPECT_EQ(queue.back(), 30);
    queue.front() = 40;
    EXPECT_EQ(queue.front(), 40);
}

TEST(ListQueueTest, Fifo) {
    QueueOnList<int> queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);

    EXPECT_EQ(queue.pop(), 10);
    EXPECT_EQ(queue.pop(), 20);
    EXPECT_EQ(queue.pop(), 30);
    EXPECT_TRUE(queue.is_empty());
    EXPECT_EQ(queue.size(), 0u);
}

TEST(ListQueueTest, Copy) {
    QueueOnList<int> queue;
    queue.push(10);
    queue.push(20);

    QueueOnList<int> copy(queue);
    copy.front() = 50;
    EXPECT_EQ(queue.front(), 10);
    EXPECT_EQ(copy.front(), 50);
    EXPECT_EQ(copy.size(), queue.size());
    copy = queue;
    EXPECT_EQ(copy.front(), 10);
}

TEST(ListQueueTest, ClearAndReuse) {
    QueueOnList<int> queue;
    queue.push(10);
    queue.push(20);
    queue.clear();

    EXPECT_TRUE(queue.is_empty());
    queue.push(30);
    EXPECT_EQ(queue.front(), 30);
    EXPECT_EQ(queue.back(), 30);
    EXPECT_EQ(queue.pop(), 30);
    EXPECT_TRUE(queue.is_empty());
}
