// Copyright 2026 Ksenia Kh

#ifndef LIB_DISJOINT_SET_UNION_DSU_H_
#define LIB_DISJOINT_SET_UNION_DSU_H_

#include <stdexcept>

class DSU {
    size_t* _parent;
    size_t _size;
    size_t* _rank;
 
 public:
     explicit DSU(size_t size = 0);
     ~DSU();
     void unification(size_t element1, size_t element2);
     size_t find(size_t element) const;

     size_t get_size() const noexcept;

};

DSU::DSU(size_t size) {
    _size = size;
    _parent = new size_t[size];
    _rank = new size_t[size];
    for (size_t i = 0; i < size; i++) {
        _parent[i] = i;
        _rank[i] = 0;
    }
}

DSU::~DSU() {
    delete[] _parent;
    delete[] _rank;
}

size_t DSU::find(size_t element) const {
    if (element >= _size) {
        throw std::out_of_range("element out of range");
    }
    if (_parent[element] == element) {
        return element;
    }

    size_t root = find(_parent[element]);
    _parent[element] = root;
    return root;
}

void DSU::unification(size_t element1, size_t element2) {
    size_t root1 = find(element1);
    size_t root2 = find(element2);

    if (root1 == root2) {
        return;
    }

    if (_rank[root1] < _rank[root2]) {
        size_t tmp = root1;
        root1 = root2;
        root2 = tmp;
    }

    _parent[root2] = root1;

    if (_rank[root1] == _rank[root2]) {
        ++_rank[root1];
    }
}

size_t DSU::get_size() const noexcept {
    return _size;
}

#endif // LIB_DISJOINT_SET_UNION_DSU_H_
