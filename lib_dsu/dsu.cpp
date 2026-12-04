// Copyright 2026 Daniil506

#include "lib_dsu/dsu.h"

DSU::DSU(size_t size) {
    _size = size;
    _parent = new size_t[_size];
    _rank = new size_t[_size];

    for (size_t i = 0; i < _size; i++) {
        _parent[i] = i;
        _rank[i] = 0;
    }
}
DSU::DSU(const DSU& other) {
    _size = other._size;
    _parent = new size_t[_size];
    _rank = new size_t[_size];

    for (size_t i = 0; i < _size; i++) {
        _parent[i] = other._parent[i];
        _rank[i] = other._rank[i];
    }
}

DSU::~DSU() {
    delete[] _parent;
    delete[] _rank;
}

size_t DSU::find(size_t x) {
    if (_parent[x] != x) {
        _parent[x] = find(_parent[x]);
    }
    return _parent[x];
}








