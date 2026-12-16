// Copyright 2026 Ksenia Kh

#ifndef LIB_STACK_ON_LIST_STACK_ON_LIST_H_
#define LIB_STACK_ON_LIST_STACK_ON_LIST_H_

#include <cstddef>

#include "../lib_list/list.h"

template <class T>
class Stack {
 private:
    List<T> _list;

 public:
    Stack();

    void push(const T& value);
    void pop();

    T& top();
    const T& top() const;

    bool empty() const;
    size_t size() const;

    void clear();
};

template <class T>
Stack<T>::Stack() : _list() {}

template <class T>
void Stack<T>::push(const T& value) {
    _list.push_front(value);
}

template <class T>
void Stack<T>::pop() {
    _list.pop_front();
}

template <class T>
T& Stack<T>::top() {
    return _list.front();
}

template <class T>
const T& Stack<T>::top() const {
    return _list.front();
}

template <class T>
bool Stack<T>::empty() const {
    return _list.empty();
}

template <class T>
size_t Stack<T>::size() const {
    return _list.size();
}

template <class T>
void Stack<T>::clear() {
    _list.clear();
}

#endif  // LIB_STACK_ON_LIST_STACK_ON_LIST_H_
