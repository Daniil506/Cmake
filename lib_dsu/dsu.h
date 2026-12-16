// Copyright 2026 Daniil506

#ifndef LIB_DSU_DSU_H_
#define LIB_DSU_DSU_H_

#include <cstddef>

class DSU {
    std::size_t* _parent;
    std::size_t _size;
    std::size_t* _rank;

    std::size_t find_index(std::size_t index);

 public:
    explicit DSU(std::size_t size);

    DSU(const DSU& other);

    DSU& operator=(const DSU& other);

    ~DSU();

    std::size_t find(std::size_t x);

    void unite(std::size_t x, std::size_t y);
};

#endif  // LIB_DSU_DSU_H_
