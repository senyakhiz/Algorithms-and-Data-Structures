// Copyright 2026 Ksenia Kh

#ifndef LIB_DEQUE_DEQUE_H_
#define LIB_DEQUE_DEQUE_H_

#include <cstddef>
#include <stdexcept>
#include <utility>

template <class T>
class Deque {
    size_t _size;
    T* _data;
    size_t _front;
    size_t _back;
 
 public:
    explicit Deque(size_t size);
    Deque(const Deque& other);
    Deque(Deque&& other) noexcept;
    ~Deque();

    Deque& operator=(const Deque& other);
    Deque& operator=(Deque&& other) noexcept;

    T& operator[](size_t i);
    const T& operator[](size_t i) const;

    size_t size() const;
    const T& front() const;
    const T& back() const;

    T& front();
    T& back();

    bool is_full() const;
    bool is_empty() const;

    void shrink_to_fit() noexcept;

    void clear();
    void insert(const T&, size_t);
    void erase(size_t);
    void push_front(const T&);
    void push_back(const T&);
    void pop_front();
    void pop_back();
    void resize();

    void swap(Deque& other) noexcept;
};

template <class T>
Deque<T>::Deque(size_t size) {
    size_t buf = size + 1;
    if (buf < 2) {
        buf = 2;
    }
    _size = buf;
    _data = new T[_size]();
    _front = 0;
    _back = 0;
}

template <class T>
Deque<T>::Deque(const Deque& other) {
    size_t n;
    if (other._size == 0) {
        n = 0;
    } else {
        n = (other._back + other._size - other._front) % other._size;
    }
    size_t buf = n + 1;
    if (buf < 2) {
        buf = 2;
    }
    _size = buf;
    _data = new T[_size]();
    _front = 0;
    _back = 0;
    try {
        for (size_t i = 0; i < n; ++i) {
            _data[i] = other._data[(other._front + i) % other._size];
        }
        _back = n;
    } catch (...) {
        delete[] _data;
        throw;
    }
}

template <class T>
Deque<T>::Deque(Deque&& other) noexcept {
    _size = other._size;
    _data = other._data;
    _front = other._front;
    _back = other._back;

    other._size = 0;
    other._data = nullptr;
    other._front = 0;
    other._back = 0;
}

template <class T>
Deque<T>::~Deque() {
    delete[] _data;
}

template <class T>
Deque<T>& Deque<T>::operator=(const Deque& other) {
    if (this != &other) {
        Deque tmp(other);
        swap(tmp);
    }
    return *this;
}

template <class T>
Deque<T>& Deque<T>::operator=(Deque&& other) noexcept {
    if (this != &other) {
        delete[] _data;
        _size = other._size;
        _data = other._data;
        _front = other._front;
        _back = other._back;

        other._size = 0;
        other._data = nullptr;
        other._front = 0;
        other._back = 0;
    }
    return *this;
}

template <class T>
T& Deque<T>::operator[](size_t index) {
    return _data[(_front + index) % _size];
}

template <class T>
const T& Deque<T>::operator[](size_t index) const {
    return _data[(_front + index) % _size];
}

template <class T>
size_t Deque<T>::size() const {
    if (_size == 0) {
        return 0;
    }
    return (_back + _size - _front) % _size;
}

template <class T>
bool Deque<T>::is_full() const {
    if (_size == 0) {
        return true;
    }
    return (_back + 1) % _size == _front;
}

template <class T>
bool Deque<T>::is_empty() const {
    return _front == _back;
}

template <class T>
T& Deque<T>::front() {
    return _data[_front];
}

template <class T>
const T& Deque<T>::front() const {
    return _data[_front];
}

template <class T>
T& Deque<T>::back() {
    return _data[(_back + _size - 1) % _size];
}

template <class T>
const T& Deque<T>::back() const {
    return _data[(_back + _size - 1) % _size];
}

template <class T>
void Deque<T>::shrink_to_fit() noexcept {
    try {
        size_t n;
        if (_size == 0) {
            n = 0;
        } else {
            n = (_back + _size - _front) % _size;
        }
        size_t new_size = n + 1;
        if (new_size < 2) {
            new_size = 2;
        }
        if (new_size == _size) {
            return;
        }
        T* new_data = new T[new_size]();
        try {
            for (size_t i = 0; i < n; ++i) {
                new_data[i] = _data[(_front + i) % _size];
            }
        } catch (...) {
            delete[] new_data;
            throw;
        }
        delete[] _data;
        _data = new_data;
        _size = new_size;
        _front = 0;
        _back = n;
    } catch (...) {
    }
}

template <class T>
void Deque<T>::clear() {
    _front = 0;
    _back = 0;
}

template <class T>
void Deque<T>::insert(const T& value, size_t pos) {
    size_t n;
    if (_size == 0) {
        n = 0;
    } else {
        n = (_back + _size - _front) % _size;
    }
    if (pos > n) {
        throw std::out_of_range("Deque::insert");
    }
    if (is_full()) {
        resize();
    }
    for (size_t i = n; i > pos; --i) {
        _data[(_front + i) % _size] = _data[(_front + i - 1) % _size];
    }
    _data[(_front + pos) % _size] = value;
    _back = (_back + 1) % _size;
}

template <class T>
void Deque<T>::erase(size_t pos) {
    size_t n;
    if (_size == 0) {
        n = 0;
    } else {
        n = (_back + _size - _front) % _size;
    }
    if (pos >= n) {
        throw std::out_of_range("Deque::erase");
    }
    for (size_t i = pos; i + 1 < n; ++i) {
        _data[(_front + i) % _size] = _data[(_front + i + 1) % _size];
    }
    _back = (_back + _size - 1) % _size;
}

template <class T>
void Deque<T>::push_front(const T& value) {
    if (is_full()) {
        resize();
    }
    _front = (_front + _size - 1) % _size;
    _data[_front] = value;
}

template <class T>
void Deque<T>::push_back(const T& value) {
    if (is_full()) {
        resize();
    }
    _data[_back] = value;
    _back = (_back + 1) % _size;
}

template <class T>
void Deque<T>::pop_front() {
    if (is_empty()) {
        throw std::out_of_range("Deque::pop_front");
    }
    _front = (_front + 1) % _size;
}

template <class T>
void Deque<T>::pop_back() {
    if (is_empty()) {
        throw std::out_of_range("Deque::pop_back");
    }
    _back = (_back + _size - 1) % _size;
}

template <class T>
void Deque<T>::resize() {
    size_t new_size = _size * 2;
    if (new_size < 2) {
        new_size = 2;
    }
    size_t n;
    if (_size == 0) {
        n = 0;
    } else {
        n = (_back + _size - _front) % _size;
    }
    T* new_data = new T[new_size]();
    try {
        for (size_t i = 0; i < n; ++i) {
            new_data[i] = _data[(_front + i) % _size];
        }
    } catch (...) {
        delete[] new_data;
        throw;
    }
    delete[] _data;
    _data = new_data;
    _size = new_size;
    _front = 0;
    _back = n;
}

template <class T>
void Deque<T>::swap(Deque& other) noexcept {
    size_t tmp_size = _size;
    _size = other._size;
    other._size = tmp_size;

    T* tmp_data = _data;
    _data = other._data;
    other._data = tmp_data;

    size_t tmp_front = _front;
    _front = other._front;
    other._front = tmp_front;

    size_t tmp_back = _back;
    _back = other._back;
    other._back = tmp_back;
}

#endif  // LIB_DEQUE_DEQUE_H_
