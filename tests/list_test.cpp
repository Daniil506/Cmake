// Copyright 2026 Daniil506

#include <algorithm>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

#include "lib_list/list.h"

TEST(ListTest, EmptyList) {
    List<int> list;

    EXPECT_TRUE(list.is_empty());
    EXPECT_EQ(list.size(), 0u);
    EXPECT_TRUE(list.begin() == list.end());
    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.back(), std::out_of_range);
    EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(ListTest, PushAndPop) {
    List<int> list;
    list.push_back(20);
    list.push_front(10);
    list.push_back(30);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 30);
    EXPECT_EQ(list.pop_front(), 10);
    EXPECT_EQ(list.pop_front(), 20);
    EXPECT_EQ(list.pop_front(), 30);
    EXPECT_TRUE(list.is_empty());
    list.push_back(40);
    EXPECT_EQ(list.front(), 40);
    list.clear();
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(ListTest, IteratorDereferenceAndAssignment) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it = list.begin();
    EXPECT_EQ(*it, 10);
    *it = 100;
    EXPECT_EQ(list.front(), 100);

    auto other = list.end();
    other = it;
    EXPECT_TRUE(other == it);
    EXPECT_FALSE(other != it);
    EXPECT_TRUE(it != list.end());
}

TEST(ListTest, IteratorIncrement) {
    List<int> list;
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

TEST(ListTest, IteratorAddition) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    auto it = list.begin();
    EXPECT_EQ(*(it + 2), 30);
    EXPECT_EQ(*it, 10);
    it += 2;
    EXPECT_EQ(*it, 30);
    EXPECT_TRUE(it == list.begin() + 2);
    EXPECT_TRUE(it + 1 == list.end());
    EXPECT_THROW(it + 2, std::out_of_range);
}

TEST(ListTest, Copy) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    List<int> copy(list);
    copy.front() = 50;
    EXPECT_EQ(list.front(), 10);
    copy = list;
    EXPECT_EQ(copy.front(), 10);
    EXPECT_EQ(copy.size(), 2u);
    EXPECT_EQ(copy.back(), 20);
    copy = copy;
    EXPECT_EQ(copy.size(), 2u);
}

TEST(ListTest, StringElements) {
    List<std::string> list;
    list.push_back("hello");
    EXPECT_EQ(list.pop_front(), "hello");
}
