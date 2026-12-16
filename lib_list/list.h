//Copyright 2026 Ksenia Kh 

#ifndef LIB_LIST_LIST_H_
#define LIB_LIST_LIST_H_

#include <cstddef>
#include <utility>

template <class T>
struct TNode {
    T _data;
    TNode* _next;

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
};

#endif  // LIB_LIST_LIST_H_

template<class T>
TNode<T>::TNode(const T& value) { 
    _data = value;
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
    if (_tail == nullptr) {
        _head = node;
    }
    else {
        _tail->_next = node;
    }
    _tail = node;
    ++_size;
}

template<class T>
void List<T>::push_front(const T& value) {
    TNode<T>* node = new TNode<T>(value);
    node->_next = _head;
    _head = node;
    if (_tail == nullptr) {
        _tail = node;
    }
    ++_size;
}

template<class T>
void List<T>::pop_back() {
    if (_head == nullptr) {
        return;
    }
    if (_head == _tail) {
        delete _head;
        _head = nullptr;
        _tail = nullptr;
        _size = 0;
        return;
    }
    TNode<T>* cur = _head;
    while (cur->_next != _tail) {
        cur = cur->_next;
    }
    delete _tail;
    _tail = cur;
    _tail->_next = nullptr;
    --_size;
}

template<class T>
void List<T>::pop_front() {
    if (_head == nullptr) {
        return;
    }
    TNode<T>* old = _head;
    _head = _head->_next;
    if (_head == nullptr) {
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
