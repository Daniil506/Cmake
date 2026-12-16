// Copyright 2026 Daniil506

#ifndef LIB_MULTI_STACK_MULTI_STACK_H_
#define LIB_MULTI_STACK_MULTI_STACK_H_

#include <cstddef>
#include <memory>
#include <stdexcept>

template <typename T>
class MultiStack {
 private:
    T* _data;
    std::size_t* _L;
    std::size_t* _R;
    std::size_t* _tops;
    std::size_t _N;
    std::size_t _total_size;
    std::size_t _count;

    void check_stack_index(std::size_t n) const;
    void repack(std::size_t requested_stack);

 public:
    MultiStack(std::size_t n, std::size_t size);
    ~MultiStack();

    MultiStack(const MultiStack&) = delete;
    MultiStack& operator=(const MultiStack&) = delete;

    void push(std::size_t n, const T& val);
    T pop(std::size_t n);
    T& top(std::size_t n);
    const T& top(std::size_t n) const;

    bool is_empty() const;
    bool is_full() const;
    bool is_empty(std::size_t n) const;
    bool is_full(std::size_t n) const;
};

template <typename T>
MultiStack<T>::MultiStack(std::size_t n, std::size_t size)
    : _data(nullptr),
      _L(nullptr),
      _R(nullptr),
      _tops(nullptr),
      _N(n),
      _total_size(size),
      _count(0) {
    if (_N == 0) {
        throw std::invalid_argument("MultiStack: number of stacks is zero");
    }

    std::unique_ptr<T[]> data(new T[_total_size]);
    std::unique_ptr<std::size_t[]> left(new std::size_t[_N]);
    std::unique_ptr<std::size_t[]> right(new std::size_t[_N]);
    std::unique_ptr<std::size_t[]> tops(new std::size_t[_N]);

    const std::size_t base_size = _total_size / _N;
    const std::size_t remainder = _total_size % _N;
    std::size_t position = 0;

    for (std::size_t i = 0; i < _N; ++i) {
        const std::size_t capacity = base_size + (i < remainder ? 1 : 0);
        left[i] = position;
        right[i] = position + capacity;
        tops[i] = position;
        position += capacity;
    }

    _data = data.release();
    _L = left.release();
    _R = right.release();
    _tops = tops.release();
}

template <typename T>
MultiStack<T>::~MultiStack() {
    delete[] _data;
    delete[] _L;
    delete[] _R;
    delete[] _tops;
}

template <typename T>
void MultiStack<T>::check_stack_index(std::size_t n) const {
    if (n >= _N) {
        throw std::out_of_range("MultiStack: stack index is out of range");
    }
}

template <typename T>
void MultiStack<T>::repack(std::size_t requested_stack) {
    const std::size_t free_cells = _total_size - _count;
    const std::size_t common_extra = free_cells / _N;
    const std::size_t extra_remainder = free_cells % _N;

    std::unique_ptr<T[]> new_data(new T[_total_size]);
    std::unique_ptr<std::size_t[]> new_left(new std::size_t[_N]);
    std::unique_ptr<std::size_t[]> new_right(new std::size_t[_N]);
    std::unique_ptr<std::size_t[]> new_tops(new std::size_t[_N]);

    std::size_t position = 0;

    for (std::size_t i = 0; i < _N; ++i) {
        const std::size_t stack_size = _tops[i] - _L[i];
        std::size_t capacity = stack_size + common_extra;

        if (i == requested_stack) {
            capacity += extra_remainder;
        }

        new_left[i] = position;
        new_tops[i] = position + stack_size;
        new_right[i] = position + capacity;

        for (std::size_t j = 0; j < stack_size; ++j) {
            new_data[position + j] = _data[_L[i] + j];
        }

        position += capacity;
    }

    delete[] _data;
    delete[] _L;
    delete[] _R;
    delete[] _tops;

    _data = new_data.release();
    _L = new_left.release();
    _R = new_right.release();
    _tops = new_tops.release();
}

template <typename T>
void MultiStack<T>::push(std::size_t n, const T& val) {
    check_stack_index(n);

    if (is_full()) {
        throw std::out_of_range("MultiStack::push(): shared memory is full");
    }

    if (is_full(n)) {
        repack(n);
    }

    _data[_tops[n]] = val;
    ++_tops[n];
    ++_count;
}

template <typename T>
T MultiStack<T>::pop(std::size_t n) {
    check_stack_index(n);

    if (is_empty(n)) {
        throw std::out_of_range("MultiStack::pop(): stack is empty");
    }

    T value = _data[_tops[n] - 1];
    --_tops[n];
    --_count;
    return value;
}

template <typename T>
T& MultiStack<T>::top(std::size_t n) {
    check_stack_index(n);

    if (is_empty(n)) {
        throw std::out_of_range("MultiStack::top(): stack is empty");
    }

    return _data[_tops[n] - 1];
}

template <typename T>
const T& MultiStack<T>::top(std::size_t n) const {
    check_stack_index(n);

    if (is_empty(n)) {
        throw std::out_of_range("MultiStack::top(): stack is empty");
    }

    return _data[_tops[n] - 1];
}

template <typename T>
bool MultiStack<T>::is_empty() const {
    return _count == 0;
}

template <typename T>
bool MultiStack<T>::is_full() const {
    return _count == _total_size;
}

template <typename T>
bool MultiStack<T>::is_empty(std::size_t n) const {
    check_stack_index(n);
    return _tops[n] == _L[n];
}

template <typename T>
bool MultiStack<T>::is_full(std::size_t n) const {
    check_stack_index(n);
    return _tops[n] == _R[n];
}

#endif  // LIB_MULTI_STACK_MULTI_STACK_H_
