// Copyright 2026 Daniil506

#ifndef LIB_STACK_ON_LIST_STACK_ON_LIST_H_
#define LIB_STACK_ON_LIST_STACK_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "lib_list/list.h"

template <typename T>
class StackOnList {
    List<T> _list;

 public:
    inline std::size_t size() const noexcept;
    inline bool is_empty() const noexcept;
    T& top();
    const T& top() const;
    void push(const T& elem);
    T pop();
    void clear() noexcept;
};

template <typename T>
void StackOnList<T>::push(const T& elem) {
    _list.push_front(elem);
}

template <typename T>
T StackOnList<T>::pop() {
    if (is_empty()) {
        throw std::out_of_range("StackOnList is empty");
    }

    return _list.pop_front();
}

template <typename T>
inline bool StackOnList<T>::is_empty() const noexcept {
    return _list.is_empty();
}

template <typename T>
inline std::size_t StackOnList<T>::size() const noexcept {
    return _list.size();
}

template <typename T>
T& StackOnList<T>::top() {
    if (is_empty()) {
        throw std::out_of_range("StackOnList is empty");
    }

    return _list.front();
}

template <typename T>
const T& StackOnList<T>::top() const {
    if (is_empty()) {
        throw std::out_of_range("StackOnList is empty");
    }

    return _list.front();
}

template <typename T>
void StackOnList<T>::clear() noexcept {
    _list.clear();
}

#endif  // LIB_STACK_ON_LIST_STACK_ON_LIST_H_
