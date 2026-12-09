// Copyright 2026 Ksenia Kh

#ifndef LIB_DISJOINT_SET_UNION_DSU_H_
#define LIB_DISJOINT_SET_UNION_DSU_H_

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
        _parent[i] = i + 1;
        _rank[i] = 0;
    }
}

DSU::~DSU() {
    delete[] _parent;
    delete[] _rank;
}

size_t DSU::find(size_t element) const {
    if (_parent[element] == element + 1) {
        return element;
    }
    _parent[element] = find(_parent[element]);
    return _parent[element];
}

void DSU::unification(size_t element1, size_t element2) {
    
}

size_t DSU::get_size() const noexcept {
    return _size;
}

#endif
