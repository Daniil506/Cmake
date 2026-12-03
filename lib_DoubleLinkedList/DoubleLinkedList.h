// Copyright 2026 Daniil506

#ifndef LIB_DOUBLELINKEDLIST_DOUBLELINKEDLIST_H_
#define LIB_DOUBLELINKEDLIST_DOUBLELINKEDLIST_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
class DLinkedList {
    struct Node {
        T data;
        Node* next;
        Node* prev;

        explicit Node(const T& elem)
            : data(elem), next(nullptr), prev(nullptr) {}
    };

    Node* _head;
    Node* _tail;
    std::size_t _count;

 public:
    class Iterator {
        Node* _current;
        const DLinkedList* _list;

     public:
        explicit Iterator(Node* node = nullptr,
                          const DLinkedList* list = nullptr);
        Iterator(const Iterator& other) = default;
        Iterator& operator=(const Iterator& other);
        T& operator*() const;
        bool operator==(const Iterator& other) const noexcept;
        bool operator!=(const Iterator& other) const noexcept;
        Iterator& operator++();
        Iterator operator++(int);
        Iterator operator+(std::size_t n) const;
        Iterator& operator+=(std::size_t n);
        Iterator& operator--();
        Iterator operator--(int);
        Iterator operator-(std::size_t n) const;
        Iterator& operator-=(std::size_t n);
    };

    DLinkedList();
    DLinkedList(const DLinkedList& other);
    DLinkedList& operator=(const DLinkedList& other);
    ~DLinkedList();

    inline std::size_t size() const noexcept;
    inline bool is_empty() const noexcept;
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;
    void push_front(const T& elem);
    void push_back(const T& elem);
    T pop_front();
    T pop_back();
    void clear() noexcept;
    Iterator begin() noexcept;
    Iterator end() noexcept;
};

template <typename T>
DLinkedList<T>::Iterator::Iterator(Node* node, const DLinkedList* list)
    : _current(node), _list(list) {}

template <typename T>
typename DLinkedList<T>::Iterator& DLinkedList<T>::Iterator::operator=(
    const Iterator& other) {
    _current = other._current;
    _list = other._list;
    return *this;
}

template <typename T>
T& DLinkedList<T>::Iterator::operator*() const {
    if (_current == nullptr) {
        throw std::out_of_range("Iterator is out of range");
    }

    return _current->data;
}

template <typename T>
bool DLinkedList<T>::Iterator::operator==(
    const Iterator& other) const noexcept {
    return _current == other._current && _list == other._list;
}

template <typename T>
bool DLinkedList<T>::Iterator::operator!=(
    const Iterator& other) const noexcept {
    return !(*this == other);
}

template <typename T>
typename DLinkedList<T>::Iterator& DLinkedList<T>::Iterator::operator++() {
    if (_current == nullptr) {
        throw std::out_of_range("Iterator is out of range");
    }

    _current = _current->next;
    return *this;
}

template <typename T>
typename DLinkedList<T>::Iterator DLinkedList<T>::Iterator::operator++(int) {
    Iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
typename DLinkedList<T>::Iterator DLinkedList<T>::Iterator::operator+(
    std::size_t n) const {
    Iterator temp(*this);
    temp += n;
    return temp;
}

template <typename T>
typename DLinkedList<T>::Iterator& DLinkedList<T>::Iterator::operator+=(
    std::size_t n) {
    for (std::size_t i = 0; i < n; i++) {
        ++(*this);
    }

    return *this;
}

template <typename T>
typename DLinkedList<T>::Iterator& DLinkedList<T>::Iterator::operator--() {
    if (_list == nullptr || _current == _list->_head) {
        throw std::out_of_range("Iterator is out of range");
    }

    if (_current == nullptr) {
        _current = _list->_tail;
    } else {
        _current = _current->prev;
    }

    return *this;
}

template <typename T>
typename DLinkedList<T>::Iterator DLinkedList<T>::Iterator::operator--(int) {
    Iterator temp(*this);
    --(*this);
    return temp;
}

template <typename T>
typename DLinkedList<T>::Iterator DLinkedList<T>::Iterator::operator-(
    std::size_t n) const {
    Iterator temp(*this);
    temp -= n;
    return temp;
}

template <typename T>
typename DLinkedList<T>::Iterator& DLinkedList<T>::Iterator::operator-=(
    std::size_t n) {
    for (std::size_t i = 0; i < n; i++) {
        --(*this);
    }

    return *this;
}

template <typename T>
DLinkedList<T>::DLinkedList() : _head(nullptr), _tail(nullptr), _count(0) {}

template <typename T>
DLinkedList<T>::DLinkedList(const DLinkedList& other) : DLinkedList() {
    const Node* node = other._head;
    while (node != nullptr) {
        push_back(node->data);
        node = node->next;
    }
}

template <typename T>
DLinkedList<T>& DLinkedList<T>::operator=(const DLinkedList& other) {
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
DLinkedList<T>::~DLinkedList() {
    clear();
}

template <typename T>
inline std::size_t DLinkedList<T>::size() const noexcept {
    return _count;
}

template <typename T>
inline bool DLinkedList<T>::is_empty() const noexcept {
    return _count == 0;
}

template <typename T>
T& DLinkedList<T>::front() {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    return _head->data;
}

template <typename T>
const T& DLinkedList<T>::front() const {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    return _head->data;
}

template <typename T>
T& DLinkedList<T>::back() {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    return _tail->data;
}

template <typename T>
const T& DLinkedList<T>::back() const {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    return _tail->data;
}

template <typename T>
void DLinkedList<T>::push_front(const T& elem) {
    Node* node = new Node(elem);
    node->next = _head;

    if (_head != nullptr) {
        _head->prev = node;
    } else {
        _tail = node;
    }

    _head = node;

    ++_count;
}

template <typename T>
void DLinkedList<T>::push_back(const T& elem) {
    Node* node = new Node(elem);
    node->prev = _tail;

    if (_tail == nullptr) {
        _head = node;
    } else {
        _tail->next = node;
    }

    _tail = node;
    ++_count;
}

template <typename T>
T DLinkedList<T>::pop_front() {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    Node* node = _head;
    T popped = node->data;
    _head = node->next;

    if (_head == nullptr) {
        _tail = nullptr;
    } else {
        _head->prev = nullptr;
    }

    delete node;
    --_count;
    return popped;
}

template <typename T>
T DLinkedList<T>::pop_back() {
    if (is_empty()) {
        throw std::out_of_range("List is empty");
    }

    Node* node = _tail;
    T popped = node->data;
    _tail = node->prev;

    if (_tail == nullptr) {
        _head = nullptr;
    } else {
        _tail->next = nullptr;
    }

    delete node;
    --_count;
    return popped;
}

template <typename T>
void DLinkedList<T>::clear() noexcept {
    while (_head != nullptr) {
        Node* node = _head;
        _head = node->next;
        delete node;
    }

    _tail = nullptr;
    _count = 0;
}

template <typename T>
typename DLinkedList<T>::Iterator DLinkedList<T>::begin() noexcept {
    return Iterator(_head, this);
}

template <typename T>
typename DLinkedList<T>::Iterator DLinkedList<T>::end() noexcept {
    return Iterator(nullptr, this);
}

#endif  // LIB_DOUBLELINKEDLIST_DOUBLELINKEDLIST_H_
