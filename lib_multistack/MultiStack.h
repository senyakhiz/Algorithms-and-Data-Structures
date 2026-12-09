// Copyright 2026 Ksenia Kh

#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_

#include <iostream>

template <class T>
class MultiStack {
    size_t _count;
    size_t _size;
    size_t _val;
    T* _data;
    size_t* _L;
    size_t* _R;
    size_t* _top;

 public:
    MultiStack(size_t size, size_t count);
    MultiStack(const MultiStack& other);
    ~MultiStack();

    void push(size_t number, const T& element);
    T pop(size_t number);
    T& top(size_t number);

    bool is_emphy() const noexcept;
    bool is_full() const noexcept;

    bool is_emphy(size_t) const noexcept;
    bool is_full(size_t) const noexcept;

    void reset(size_t size) noexcept;
};

template <class T>
MultiStack<T>::MultiStack(size_t size, size_t count) {
    _count = count;
    _val = 0;
    if (_count == 0) {
        _count = 1;
    }
    size_t seg = size / _count;
    if (seg == 0) {
        seg = 1;
    }
    _size = seg * _count;
    _data = new T[_size];
    _top = new size_t[_count];
    _L = new size_t[_count];
    _R = new size_t[_count];
    for (size_t i = 0; i < _count; ++i) {
        _L[i] = i * seg;
        _R[i] = (i + 1) * seg - 1;
        _top[i] = 0;
    }
}

template <class T>
MultiStack<T>::MultiStack(const MultiStack& other) {
    _count = other._count;
    _size = other._size;
    _val = other._val;
    _data = new T[_size];
    _top = new size_t[_count];
    _L = new size_t[_count];
    _R = new size_t[_count];
    for (size_t i = 0; i < _size; ++i) {
        _data[i] = other._data[i];
    }
    for (size_t i = 0; i < _count; ++i) {
        _top[i] = other._top[i];
        _L[i] = other._L[i];
        _R[i] = other._R[i];
    }
}

template <class T>
MultiStack<T>::~MultiStack() {
    delete[] _data;
    delete[] _top;
    delete[] _L;
    delete[] _R;
}

template <class T>
void MultiStack<T>::push(size_t number, const T& element) {
    if (number >= _count) {
        return;
    }
    if (_val >= _size) {
        return;
    }
    size_t seg = _R[number] - _L[number] + 1;
    if (_top[number] >= seg) {
        return;
    }
    _data[_L[number] + _top[number]] = element;
    _top[number]++;
    _val++;
}

template <class T>
T MultiStack<T>::pop(size_t number) {
    if (number >= _count) {
        return T();
    }
    if (_top[number] == 0) {
        return T();
    }
    _top[number]--;
    _val--;
    return _data[_L[number] + _top[number]];
}

template <class T>
T& MultiStack<T>::top(size_t number) {
    return _data[_L[number] + _top[number] - 1];
}

template <class T>
bool MultiStack<T>::is_emphy() const noexcept {
    return _val == 0;
}

template <class T>
bool MultiStack<T>::is_full() const noexcept {
    return _val >= _size;
}

template <class T>
bool MultiStack<T>::is_emphy(size_t number) const noexcept {
    if (number >= _count) {
        return true;
    }
    return _top[number] == 0;
}

template <class T>
bool MultiStack<T>::is_full(size_t number) const noexcept {
    if (number >= _count) {
        return false;
    }
    size_t seg = _R[number] - _L[number] + 1;
    return _top[number] >= seg;
}

template <class T>
void MultiStack<T>::reset(size_t size) noexcept {
    size_t seg = size / _count;
    if (seg == 0) {
        seg = 1;
    }
    size_t new_size = seg * _count;
    T* new_data = nullptr;
    try {
        new_data = new T[new_size];
    } catch (...) {
        return;
    }
    delete[] _data;
    _data = new_data;
    _size = new_size;
    for (size_t i = 0; i < _count; ++i) {
        _L[i] = i * seg;
        _R[i] = (i + 1) * seg - 1;
        _top[i] = 0;
    }
    _val = 0;
}

#endif  // LIB_MULTISTACK_MULTISTACK_H_
