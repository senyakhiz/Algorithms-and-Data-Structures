// Copyright 2026 Ksenia Kh

#ifndef LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_
#define LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_

#include <cstddef>
#include <iterator>
#include <iostream>

template <typename T>
struct TNode {
    T _data;
    TNode* _next;
    TNode* _prev;

    explicit TNode(const T& value);
};

template <class T>
class List {
 public:
    class Iterator {
     public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator() : _list(nullptr), _node(nullptr) {}
        Iterator(List* list, TNode<T>* node) : _list(list), _node(node) {}

        reference operator*()  const {
            return _node->_data;
        }
        pointer   operator->() const {
            return &_node->_data;
        }

        Iterator& operator++() {
            _node = _node->_next;
            return *this;
        }
        Iterator  operator++(int) {
            Iterator tmp(*this);
            ++(*this);
            return tmp;
        }

        Iterator& operator--() {
            if (_node == nullptr) {
                _node = _list->_tail;
            } else {
                _node = _node->_prev;
            }
            return *this;
        }
        Iterator operator--(int) {
            Iterator tmp(*this);
            --(*this);
            return tmp;
        }

        bool operator==(const Iterator& o) const {
            return _node == o._node;
        }
        bool operator!=(const Iterator& o) const {
            return _node != o._node;
        }

     private:
        List* _list;
        TNode<T>* _node;
        friend class ConstIterator;
    };

    class ConstIterator {
     public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        ConstIterator() : _list(nullptr), _node(nullptr) {}
        ConstIterator(const List* list, const TNode<T>* node)
            : _list(list), _node(node) {}
        ConstIterator(const Iterator& it) 
            : _list(it._list), _node(it._node) {}

        reference operator*()  const {
            return _node->_data;
        }
        pointer   operator->() const {
            return &_node->_data;
        }

        ConstIterator& operator++() {
            _node = _node->_next;
            return *this;
        }
        ConstIterator  operator++(int) {
            ConstIterator tmp(*this);
            ++(*this);
            return tmp;
        }

        ConstIterator& operator--() {
            if (_node == nullptr) {
                _node = _list->_tail;
            } else {
                _node = _node->_prev;
            }
            return *this;
        }
        ConstIterator operator--(int) {
            ConstIterator tmp(*this);
            --(*this);
            return tmp;
        }

        bool operator==(const ConstIterator& o) const {
            return _node == o._node;
        }
        bool operator!=(const ConstIterator& o) const {
            return _node != o._node;
        }

     private:
        const List* _list;
        const TNode<T>* _node;
    };

    using iterator = Iterator;
    using const_iterator = ConstIterator;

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
    const T& back()  const { return _tail->_data; }

    bool empty() const { return _size == 0; }
    size_t size() const { return _size; }

    void clear();
    void reverse();
    void remove(const T& value);

    iterator        begin() { return iterator(this, _head); }
    iterator        end() { return iterator(this, nullptr); }
    const_iterator  begin()  const { return const_iterator(this, _head); }
    const_iterator  end()    const { return const_iterator(this, nullptr); }
    const_iterator  cbegin() const { return const_iterator(this, _head); }
    const_iterator  cend()   const { return const_iterator(this, nullptr); }

 private:
    TNode<T>* _head;
    TNode<T>* _tail;
    size_t    _size;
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
    for (const T& v : other) push_back(v);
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
List<T>& List<T>::operator=(const List& other) {
    if (this != &other) {
        clear();
        for (const T& v : other) push_back(v);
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
    } else {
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
    } else {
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
    } else {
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
    } else {
        _tail = nullptr;
    }
    delete old;
    --_size;
}

template<class T>
void List<T>::clear() {
    TNode<T>* cur = _head;
    while (cur) {
        TNode<T>* nxt = cur->_next;
        delete cur;
        cur = nxt;
    }
    _head = _tail = nullptr;
    _size = 0;
}

template<class T>
void List<T>::reverse() {
    TNode<T>* cur = _head;
    while (cur) {
        TNode<T>* nxt = cur->_next;
        cur->_next = cur->_prev;
        cur->_prev = nxt;
        cur = nxt;
    }
    TNode<T>* tmp = _head;
    _head = _tail;
    _tail = tmp;
}

template<class T>
void List<T>::remove(const T& value) {
    TNode<T>* cur = _head;
    while (cur != nullptr) {
        TNode<T>* nxt = cur->_next;
        if (cur->_data == value) {
            if (cur->_prev != nullptr) {
                cur->_prev->_next = cur->_next;
            } else {
                _head = cur->_next;
            }
            if (cur->_next != nullptr) {
                cur->_next->_prev = cur->_prev;
            } else {
                _tail = cur->_prev;
            }
            delete cur;
            --_size;
        }
        cur = nxt;
    }
}
