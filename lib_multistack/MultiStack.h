// Copyright 2026 Ksenia Kh

#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_

#include <cstddef>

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
    MultiStack(size_t count, size_t size);
    MultiStack(const MultiStack& other);
    ~MultiStack();

    void push(size_t number, const T& element);
    T pop(size_t number);
    T& top(size_t number);

    bool is_emphy() const noexcept;
    bool is_full() const noexcept;

    bool is_emphy(size_t) const noexcept;
    bool is_full(size_t) const noexcept;

    void repack(size_t number);
};

template <class T>
MultiStack<T>::MultiStack(size_t count, size_t size) {
    _count = count;
    if (_count == 0) {
        _count = 1;
    }
    _size = size;
    _val = 0;
    _data = new T[_size];
    _L = new size_t[_count];
    _R = new size_t[_count];
    _top = new size_t[_count];

    size_t base = _size / _count;
    size_t rem = _size % _count;
    size_t pos = 0;
    for (size_t i = 0; i < _count; ++i) {
        size_t cap = base;
        if (i < rem) {
            cap += 1;
        }
        _L[i] = pos;
        if (cap == 0) {
            _R[i] = pos - 1;
        }
        else {
            _R[i] = pos + cap - 1;
        }
        _top[i] = 0;
        pos += cap;
    }
}

template <class T>
MultiStack<T>::MultiStack(const MultiStack& other) {
    _count = other._count;
    _size = other._size;
    _val = other._val;
    _data = new T[_size];
    _L = new size_t[_count];
    _R = new size_t[_count];
    _top = new size_t[_count];
    for (size_t i = 0; i < _size; ++i) {
        _data[i] = other._data[i];
    }
    for (size_t i = 0; i < _count; ++i) {
        _L[i] = other._L[i];
        _R[i] = other._R[i];
        _top[i] = other._top[i];
    }
}

template <class T>
MultiStack<T>::~MultiStack() {
    delete[] _data;
    delete[] _L;
    delete[] _R;
    delete[] _top;
}

template <class T>
void MultiStack<T>::push(size_t number, const T& element) {
    if (number >= _count) {
        return;
    }
    if (_val >= _size) {
        return;
    }
    size_t cap = _R[number] - _L[number] + 1;
    if (_top[number] >= cap) {
        repack(number);
        cap = _R[number] - _L[number] + 1;
        if (_top[number] >= cap) {
            return;
        }
    }
    _data[_L[number] + _top[number]] = element;
    _top[number] += 1;
    _val += 1;
}

template <class T>
T MultiStack<T>::pop(size_t number) {
    if (number >= _count) {
        return T();
    }
    if (_top[number] == 0) {
        return T();
    }
    _top[number] -= 1;
    _val -= 1;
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
        return true;
    }
    size_t cap = _R[number] - _L[number] + 1;
    return _top[number] >= cap;
}

template <class T>
void MultiStack<T>::repack(size_t number) {
    if (_val >= _size) {
        return;
    }
    size_t spare = _size - _val;
    size_t total_weight = _val + _count;

    size_t* new_cap = new size_t[_count];
    size_t assigned = 0;
    for (size_t i = 0; i < _count; ++i) {
        size_t weight = _top[i] + 1;
        size_t extra = (spare * weight) / total_weight;
        new_cap[i] = _top[i] + extra;
        assigned += new_cap[i];
    }

    size_t rem = _size - assigned;
    for (size_t i = 0; i < _count && rem > 0; ++i) {
        new_cap[i] += 1;
        rem -= 1;
    }

    while (new_cap[number] <= _top[number]) {
        bool moved = false;
        for (size_t j = 0; j < _count; ++j) {
            if (j != number && new_cap[j] > _top[j]) {
                new_cap[j] -= 1;
                new_cap[number] += 1;
                moved = true;
                break;
            }
        }
        if (!moved) {
            break;
        }
    }

    T* new_data = new T[_size];
    size_t pos = 0;
    for (size_t i = 0; i < _count; ++i) {
        size_t old_left = _L[i];
        size_t cnt = _top[i];
        for (size_t j = 0; j < cnt; ++j) {
            new_data[pos + j] = _data[old_left + j];
        }
        _L[i] = pos;
        if (new_cap[i] == 0) {
            _R[i] = pos - 1;
        }
        else {
            _R[i] = pos + new_cap[i] - 1;
        }
        pos += new_cap[i];
    }
    delete[] _data;
    delete[] new_cap;
    _data = new_data;
}

#endif  // LIB_MULTISTACK_MULTISTACK_H_
