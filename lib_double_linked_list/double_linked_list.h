// Copyright 2026 Ksenia Kh

#ifndef LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_
#define LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_

#include <iostream>

template <typename T> struct TNode {
    T _data;
    TNode* _next;
    TNode* _prev;

    explicit TNode(const T& value);
};

template <class T>
class List {
private:
    TNode<T>* _head;
    TNode<T>* _tail;
    size_t _size;

public:
    List();
    ~List();
    List(const List& other);
    List(List&& other) noexcept;

    List& operator=(const List& other);
    List& operator=(List&& other) noexcept;

    void push_back(const T& value);
    void push_front(const T& value);
    void pop_back();
    void pop_front();

    T& front() { return _head->_data; }
    const T& front() const { return _head->_data; }

    T& back() { return _tail->_data; }
    const T& back() const { return _tail->_data; }

    bool empty() const { return _size == 0; }
    size_t size() const { return _size; }

    void clear();
    void reverse();
    void remove(const T& value);
};

#endif  // LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_

template <class T>
TNode<T>::TNode(const T& value) {
    _data = value;
    _prev = nullptr; 
    _next = nullptr;
}

template<class T>
List<T>::List() {
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
}

template<class T>
List<T>::~List() {
    clear();
}

template<class T>
List<T>::List(const List& other) {
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
    TNode<T>* cur = other._head;
    while (cur != nullptr) {
        push_back(cur->_data);
        cur = cur->_next;
    }
}

template<class T>
List<T>::List(List&& other) noexcept {
    _head = other._head;
    _tail = other._tail;
    _size = other._size;
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
}

template<class T>
List<T>& List<T>::operator= (const List& other) {
    if (this != &other) {
        clear();
        TNode<T>* cur = other._head;
        while (cur != nullptr) {
            push_back(cur->_data);
            cur = cur->_next;
        }
    }
    return *this;
}

template<class T>
List<T>& List<T>::operator=(List&& other) noexcept {
    if (this != &other) {
        clear();
        _head = other._head;
        _tail = other._tail;
        _size = other._size;
        other._head = nullptr;
        other._tail = nullptr;
        other._size = 0;
    }
    return *this;
}

template<class T>
void List<T>::push_back(const T& value) {
    TNode<T>* node = new TNode<T>(value);
    node->_prev = _tail;
    if (_tail != nullptr) {
        _tail->_next = node;
    }
    else {
        _head = node;
    }
    _tail = node;
    ++_size;
}

template<class T>
void List<T>::push_front(const T& value) {
    TNode<T>* node = new TNode<T>(value);
    node->_next = _head;
    if (_head != nullptr) {
        _head->_prev = node;
    }
    else {
        _tail = node;
    }
    _head = node;
    ++_size;
}

template<class T>
void List<T>::pop_back() {
    if (_tail == nullptr) {
        return;
    }
    TNode<T>* old = _tail;
    _tail = _tail->_prev;
    if (_tail != nullptr) {
        _tail->_next = nullptr;
    }
    else {
        _head = nullptr;
    }
    delete old;
    --_size;
}

template<class T>
void List<T>::pop_front() {
    if (_head == nullptr) {
        return;
    }
    TNode<T>* old = _head;
    _head = _head->_next;
    if (_head != nullptr) {
        _head->_prev = nullptr;
    }
    else {
        _tail = nullptr;
    }
    delete old;
    --_size;
}

template<class T>
void List<T>::clear() {
    TNode<T>* cur = _head;
    while (cur != nullptr) {
        TNode<T>* _next = cur->_next;
        delete cur;
        cur = _next;
    }
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
}

template<class T>
void List<T>::reverse() {
    TNode<T>* cur = _head;
    while (cur != nullptr) {
        TNode<T>* _next = cur->_next;
        cur->_next = cur->_prev;
        cur->_prev = _next;
        cur = _next;
    }
    TNode<T>* tmp = _head;
    _head = _tail;
    _tail = tmp;
}

template<class T>
void List<T>::remove(const T& value) {
    TNode<T>* cur = _head;
    while (cur != nullptr) {
        TNode<T>* _next = cur->_next;
        if (cur->_data == value) {
            if (cur->_prev != nullptr) {
                cur->_prev->_next = cur->_next;
            }
            else {
                _head = cur->_next;
            }
            if (cur->_next != nullptr) {
                cur->_next->_prev = cur->_prev;
            }
            else {
                _tail = cur->_prev;
            }
            delete cur;
            --_size;
        }
        cur = _next;
    }
}