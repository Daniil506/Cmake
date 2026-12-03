#include <cstddef>

class DSU {
    size_t* _parent;
    size_t _size;
    size_t* _rank;
    
    public:
    DSU(size_t size);
    DSU(const DSU& other);
    ~DSU();
    
    size_t find(size_t x);
    void unite(size_t x, size_t y);
};
