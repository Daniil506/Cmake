// Copyright 2026 Daniil506

#ifndef LIB_LIST_LIST_H_
#define LIB_LIST_LIST_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
class List {
    struct Node {
        T data;
        Node* next;

        explicit Node(const T& elem)
            : data(elem), next(nullptr) {}
    };

    Node* _head;
    Node* _tail;
    std::size_t _count;

 public:
    class Iterator {
        Node* _current;

     public:
        explicit Iterator(Node* node = nullptr);
        Iterator(const Iterator& other) = default;
        Iterator& operator=(const Iterator& other);
        T& operator*() const;
        bool operator==(const Iterator& other) const noexcept;
        bool operator!=(const Iterator& other) const noexcept;
        Iterator& operator++();
        Iterator operator++(int);
        Iterator operator+(std::size_t n) const;
        Iterator& operator+=(std::size_t n);
    };

    List();
    List(const List& other);
    List& operator=(const List& other);
    ~List();

    inline std::size_t size() const noexcept;
    inline bool is_empty() const noexcept;
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;
    void push_front(const T& elem);
    void push_back(const T& elem);
    T pop_front();
    void clear() noexcept;
    Iterator begin() noexcept;
    Iterator end() noexcept;
};

template <typename T>
List<T>::Iterator::Iterator(Node* node) : _current(node) {}

template <typename T>
typename List<T>::Iterator& List<T>::Iterator::operator=(
    const Iterator& other) {
    _current = other._current;
    return *this;
}

template <typename T>
T& List<T>::Iterator::operator*() const {
    if (_current == nullptr) {
        throw std::out_of_range("Iterator is out of range");
    }

    return _current->data;
}

template <typename T>
bool List<T>::Iterator::operator==(const Iterator& other) const noexcept {
    return _current == other._current;
}

template <typename T>
bool List<T>::Iterator::operator!=(const Iterator& other) const noexcept {
    return !(*this == other);
}

template <typename T>
typename List<T>::Iterator& List<T>::Iterator::operator++() {
    if (_current == nullptr) {
        throw std::out_of_range("Iterator is out of range");
    }

    _current = _current->next;
    return *this;
}

template <typename T>
typename List<T>::Iterator List<T>::Iterator::operator++(int) {
    Iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
typename List<T>::Iterator List<T>::Iterator::operator+(
    std::size_t n) const {
    Iterator temp(*this);
    temp += n;
    return temp;
}

template <typename T>
typename List<T>::Iterator& List<T>::Iterator::operator+=(
    std::size_t n) {
    for (std::size_t i = 0; i < n; i++) {
        ++(*this);
    }

    return *this;
}

template <typename T>
List<T>::List() : _head(nullptr), _tail(nullptr), _count(0) {}

template <typename T>
List<T>::List(const List& other) : List() {
    const Node* node = other._head;
    while (node != nullptr) {
        push_back(node->data);
        node = node->next;
    }
}

template <typename T>
List<T>& List<T>::operator=(const List& other) {
    if (this == &other) {
        return *this;
    }

    clear();
    const Node* node = other._head;
    while (node != nullptr) {
        push_back(node->data);
        node = node->next;
    }
    return *this;
}

template <typename T>
List<T>::~List() {
    clear();
}

template <typename T>
inline std::size_t List<T>::size() const noexcept {
    return _count;
}

template <typename T>
inline bool List<T>::is_empty() const noexcept {
    return _count == 0;
}

template <typename T>
T& List<T>::front() {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    return _head->data;
}

template <typename T>
const T& List<T>::front() const {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    return _head->data;
}

template <typename T>
T& List<T>::back() {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    return _tail->data;
}

template <typename T>
const T& List<T>::back() const {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    return _tail->data;
}

template <typename T>
void List<T>::push_front(const T& elem) {
    Node* node = new Node(elem);
    node->next = _head;
    _head = node;

    if (_tail == nullptr) {
        _tail = node;
    }

    ++_count;
}

template <typename T>
void List<T>::push_back(const T& elem) {
    Node* node = new Node(elem);

    if (_tail == nullptr) {
        _head = node;
    } else {
        _tail->next = node;
    }

    _tail = node;
    ++_count;
}

template <typename T>
T List<T>::pop_front() {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    Node* node = _head;
    T popped = node->data;
    _head = node->next;

    if (_head == nullptr) {
        _tail = nullptr;
    }

    delete node;
    --_count;
    return popped;
}

template <typename T>
void List<T>::clear() noexcept {
    while (_head != nullptr) {
        Node* node = _head;
        _head = node->next;
        delete node;
    }

    _tail = nullptr;
    _count = 0;
}

template <typename T>
typename List<T>::Iterator List<T>::begin() noexcept {
    return Iterator(_head);
}

template <typename T>
typename List<T>::Iterator List<T>::end() noexcept {
    return Iterator(nullptr);
}

#endif  // LIB_LIST_LIST_H_
