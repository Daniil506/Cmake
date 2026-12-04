// Copyright 2026 Daniil506

#include <gtest/gtest.h>
#include <algorithm>
#include <stdexcept>

#include "DoubleLinkedList.h"

TEST(DLinkedListTest, EmptyList) {
    DLinkedList<int> list;

    EXPECT_TRUE(list.is_empty());
    EXPECT_EQ(list.size(), 0u);
    EXPECT_TRUE(list.begin() == list.end());
    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.back(), std::out_of_range);
    EXPECT_THROW(list.pop_front(), std::out_of_range);
    EXPECT_THROW(list.pop_back(), std::out_of_range);
    EXPECT_THROW(--list.end(), std::out_of_range);
}

TEST(DLinkedListTest, PushAndPop) {
    DLinkedList<int> list;
    list.push_back(20);
    list.push_front(10);
    list.push_back(30);
    list.push_back(40);

    EXPECT_EQ(list.size(), 4u);
    EXPECT_EQ(list.pop_front(), 10);
    EXPECT_EQ(list.pop_back(), 40);
    EXPECT_EQ(list.front(), 20);
    EXPECT_EQ(list.back(), 30);
    EXPECT_EQ(*(--list.end()), 30);
    EXPECT_EQ(list.pop_back(), 30);
    EXPECT_EQ(list.pop_back(), 20);
    EXPECT_TRUE(list.is_empty());
    list.push_front(99);
    EXPECT_EQ(list.back(), 99);
    list.clear();
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(DLinkedListTest, IteratorDereferenceAndAssignment) {
    DLinkedList<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it = list.begin();
    *it = 100;
    EXPECT_EQ(list.front(), 100);
    auto other = list.end();
    other = it;
    EXPECT_TRUE(other == it);
    EXPECT_FALSE(other != it);
    EXPECT_TRUE(it != list.end());
}

TEST(DLinkedListTest, IteratorIncrement) {
    DLinkedList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    auto it = list.begin();
    ++it;
    EXPECT_EQ(*it, 20);
    auto old = it++;
    EXPECT_EQ(*old, 20);
    EXPECT_EQ(*it, 30);
    ++it;
    EXPECT_TRUE(it == list.end());
    EXPECT_THROW(++it, std::out_of_range);
    EXPECT_THROW(*it, std::out_of_range);
}

TEST(DLinkedListTest, IteratorDecrement) {
    DLinkedList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    auto it = list.end();
    --it;
    EXPECT_EQ(*it, 30);
    auto old = it--;
    EXPECT_EQ(*old, 30);
    EXPECT_EQ(*it, 20);
    --it;
    EXPECT_EQ(*it, 10);
    EXPECT_THROW(--it, std::out_of_range);
}

TEST(DLinkedListTest, IteratorArithmetic) {
    DLinkedList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(40);

    auto it = list.begin();
    EXPECT_EQ(*(it + 3), 40);
    EXPECT_EQ(*it, 10);
    it += 3;
    EXPECT_EQ(*it, 40);
    EXPECT_EQ(*(it - 2), 20);
    EXPECT_EQ(*it, 40);
    it -= 3;
    EXPECT_TRUE(it == list.begin());
    EXPECT_TRUE(list.end() - 4 == list.begin());
    EXPECT_THROW(it - 1, std::out_of_range);
    EXPECT_THROW(it + 5, std::out_of_range);
}

TEST(DLinkedListTest, Copy) {
    DLinkedList<int> list;
    list.push_back(10);
    list.push_back(20);

    DLinkedList<int> copy(list);
    copy.front() = 50;
    EXPECT_EQ(list.front(), 10);
    copy = list;
    EXPECT_EQ(copy.front(), 10);
    EXPECT_EQ(copy.size(), 2u);
    EXPECT_EQ(copy.back(), 20);
    copy = copy;
    EXPECT_EQ(copy.size(), 2u);
}
