// Copyright 2026 Ksenia Kh

#ifndef LIB_LIST_LIST_H_
#define LIB_LIST_LIST_H_

#include <cstddef>
#include <iterator>
#include <utility>

template <class T>
struct TNode {
    T _data;
    TNode* _next;

    explicit TNode(const T& value);
};

template <class T>
class List {
 public:
    class Iterator {
     public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit Iterator(TNode<T>* node = nullptr) : _node(node) {}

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


        bool operator==(const Iterator& o) const {
            return _node == o._node;
        }
        bool operator!=(const Iterator& o) const {
            return _node != o._node;
        }

     private:
        TNode<T>* _node;
        friend class ConstIterator;
    };

    class ConstIterator {
     public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit ConstIterator(const TNode<T>* node = nullptr) : _node(node) {}
        explicit ConstIterator(const Iterator& it) : _node(it._node) {}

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

        bool operator==(const ConstIterator& o) const {
            return _node == o._node;
        }
        bool operator!=(const ConstIterator& o) const {
            return _node != o._node;
        }

     private:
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
    const T& back() const { return _tail->_data; }

    bool empty() const { return _size == 0; }
    size_t size() const { return _size; }

    void clear();

    iterator begin() {
        return iterator(_head);
    }
    iterator end() {
        return iterator(nullptr);
    }
    const_iterator begin()  const {
        return const_iterator(_head);
    }
    const_iterator end()    const {
        return const_iterator(nullptr);
    }
    const_iterator cbegin() const {
        return const_iterator(_head);
    }
    const_iterator cend()   const {
        return const_iterator(nullptr);
    }

 private:
    TNode<T>* _head;
    TNode<T>* _tail;
    size_t _size;
};

template <class T>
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
List<T>& List<T>::operator=(const List& other) {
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
    } else {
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
    if (_head == nullptr) return;
    if (_head == _tail) {
        delete _head;
        _head = nullptr;
        _tail = nullptr;
        _size = 0;
        return;
    }
    TNode<T>* cur = _head;
    while (cur->_next != _tail) cur = cur->_next;
    delete _tail;
    _tail = cur;
    _tail->_next = nullptr;
    --_size;
}

template<class T>
void List<T>::pop_front() {
    if (_head == nullptr) return;
    TNode<T>* old = _head;
    _head = _head->_next;
    if (_head == nullptr) _tail = nullptr;
    delete old;
    --_size;
}

template<class T>
void List<T>::clear() {
    TNode<T>* cur = _head;
    while (cur != nullptr) {
        TNode<T>* nxt = cur->_next;
        delete cur;
        cur = nxt;
    }
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
}

#endif  // LIB_LIST_LIST_H_
