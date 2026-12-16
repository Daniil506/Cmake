// Copyright 2026 Daniil506

#include "lib_dsu/dsu.h"

#include <stdexcept>

DSU::DSU(std::size_t size)
    : _parent(new std::size_t[size]), _size(size), _rank(new std::size_t[size]) {
    for (std::size_t i = 0; i < _size; i++) {
        _parent[i] = i;
        _rank[i] = 0;
    }
}

DSU::DSU(const DSU& other)
    : _parent(new std::size_t[other._size]),
      _size(other._size),
      _rank(new std::size_t[other._size]) {
    for (std::size_t i = 0; i < _size; i++) {
        _parent[i] = other._parent[i];
        _rank[i] = other._rank[i];
    }
}

DSU& DSU::operator=(const DSU& other) {
    if (this == &other) {
        return *this;
    }

    std::size_t* new_parent = new std::size_t[other._size];
    std::size_t* new_rank = nullptr;

    try {
        new_rank = new std::size_t[other._size];
    }
    catch (...) {
        delete[] new_parent;
        throw;
    }

    for (std::size_t i = 0; i < other._size; i++) {
        new_parent[i] = other._parent[i];
        new_rank[i] = other._rank[i];
    }

    delete[] _parent;
    delete[] _rank;

    _parent = new_parent;
    _rank = new_rank;
    _size = other._size;

    return *this;
}

DSU::~DSU() {
    delete[] _parent;
    delete[] _rank;
}

std::size_t DSU::find_index(std::size_t index) {
    if (_parent[index] != index) {
        _parent[index] = find_index(_parent[index]);
    }

    return _parent[index];
}

std::size_t DSU::find(std::size_t x) {
    if (x == 0 || x > _size) {
        throw std::out_of_range("DSU element is out of range");
    }

    return find_index(x - 1) + 1;
}

void DSU::unite(std::size_t x, std::size_t y) {
    std::size_t root_x = find(x) - 1;
    std::size_t root_y = find(y) - 1;

    if (root_x == root_y) {
        return;
    }

    if (_rank[root_x] < _rank[root_y]) {
        _parent[root_x] = root_y;
    }
    else if (_rank[root_x] > _rank[root_y]) {
        _parent[root_y] = root_x;
    }
    else {
        if (x < y) {
            _parent[root_y] = root_x;
            _rank[root_x]++;
        }
        else {
            _parent[root_x] = root_y;
            _rank[root_y]++;
        }
    }
}
