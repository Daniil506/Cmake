// Copyright 2026 Daniil506

#ifndef LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "lib_list/list.h"

template <typename T>
class QueueOnList {
    List<T> _list;

 public:
    inline std::size_t size() const noexcept;
    inline bool is_empty() const noexcept;
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;
    void push(const T& elem);
    T pop();
    void clear() noexcept;
};

template <typename T>
void QueueOnList<T>::push(const T& elem) {
    _list.push_back(elem);
}

template <typename T>
T QueueOnList<T>::pop() {
    if (is_empty()) {
        throw std::out_of_range("QueueOnList is empty");
    }

    return _list.pop_front();
}

template <typename T>
inline bool QueueOnList<T>::is_empty() const noexcept {
    return _list.is_empty();
}

template <typename T>
inline std::size_t QueueOnList<T>::size() const noexcept {
    return _list.size();
}

template <typename T>
T& QueueOnList<T>::front() {
    if (is_empty()) {
        throw std::out_of_range("QueueOnList is empty");
    }

    return _list.front();
}

template <typename T>
const T& QueueOnList<T>::front() const {
    if (is_empty()) {
        throw std::out_of_range("QueueOnList is empty");
    }

    return _list.front();
}

template <typename T>
T& QueueOnList<T>::back() {
    if (is_empty()) {
        throw std::out_of_range("QueueOnList is empty");
    }

    return _list.back();
}

template <typename T>
const T& QueueOnList<T>::back() const {
    if (is_empty()) {
        throw std::out_of_range("QueueOnList is empty");
    }

    return _list.back();
}

template <typename T>
void QueueOnList<T>::clear() noexcept {
    _list.clear();
}

#endif  // LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
