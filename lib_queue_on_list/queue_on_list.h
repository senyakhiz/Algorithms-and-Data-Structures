// Copyright 2026 Ksenia Kh

#ifndef LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_

#include <cstddef>

#include "../lib_list/list.h"

template <class T>
class Queue {
 private:
    List<T> _list;

 public:
    Queue();

    void push(const T& value);
    void pop();

    T& front();
    const T& front() const;

    T& back();
    const T& back() const;

    bool empty() const;
    size_t size() const;

    void clear();
};

template <class T>
Queue<T>::Queue() : _list() {}

template <class T>
void Queue<T>::push(const T& value) {
    _list.push_back(value);
}

template <class T>
void Queue<T>::pop() {
    _list.pop_front();
}

template <class T>
T& Queue<T>::front() {
    return _list.front();
}

template <class T>
const T& Queue<T>::front() const {
    return _list.front();
}

template <class T>
T& Queue<T>::back() {
    return _list.back();
}

template <class T>
const T& Queue<T>::back() const {
    return _list.back();
}

template <class T>
bool Queue<T>::empty() const {
    return _list.empty();
}

template <class T>
size_t Queue<T>::size() const {
    return _list.size();
}

template <class T>
void Queue<T>::clear() {
    _list.clear();
}

#endif  // LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
