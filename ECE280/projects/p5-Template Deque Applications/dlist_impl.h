#ifndef DLIST_IMPL_H
#define DLIST_IMPL_H

template <class T>
bool Dlist<T>::isEmpty() const {
    return first == nullptr;
}

template <class T>
void Dlist<T>::insertFront(T *op) {
    node * const new_node = new node;
    new_node->op = op;
    new_node->prev = nullptr;
    new_node->next = first;

    if (isEmpty()) {
        first = last = new_node;
    } else {
        first->prev = new_node;
        first = new_node;
    }
}

template <class T>
void Dlist<T>::insertBack(T *op) {
    node * const new_node = new node;
    new_node->op = op;
    new_node->next = nullptr;
    new_node->prev = last;

    if (isEmpty()) {
        first = last = new_node;
    } else {
        last->next = new_node;
        last = new_node;
    }
}

template <class T>
T *Dlist<T>::removeFront() {
    if (isEmpty()) {
        throw emptyList();
    }

    const node * const old_first = first;
    T * const object_ptr = old_first->op;

    first = old_first->next;
    if (first == nullptr) {
        last = nullptr;
    } else {
        first->prev = nullptr;
    }

    delete old_first;
    return object_ptr;
}

template <class T>
T *Dlist<T>::removeBack() {
    if (isEmpty()) {
        throw emptyList();
    }

    const node * const old_last = last;
    T * const object_ptr = old_last->op;

    last = old_last->prev;
    if (last == nullptr) {
        first = nullptr;
    } else {
        last->next = nullptr;
    }

    delete old_last;
    return object_ptr;
}

template <class T>
Dlist<T>::Dlist() : first(nullptr), last(nullptr) {}

template <class T>
Dlist<T>::Dlist(const Dlist &other) : first(nullptr), last(nullptr) {
    copyAll(other);
}

template <class T>
Dlist<T>::Dlist(Dlist &&other) noexcept : first(other.first), last(other.last) {
    other.first = nullptr;
    other.last = nullptr;
}

template <class T>
Dlist<T> &Dlist<T>::operator=(const Dlist &other) {
    if (this != &other) {
        removeAll();
        copyAll(other);
    }
    return *this;
}

template <class T>
Dlist<T> &Dlist<T>::operator=(Dlist &&other) noexcept {
    if (this != &other) {
        removeAll();
        first = other.first;
        last = other.last;
        other.first = nullptr;
        other.last = nullptr;
    }
    return *this;
}

template <class T>
Dlist<T>::~Dlist() {
    removeAll();
}

template <class T>
void Dlist<T>::removeAll() {
    const node *current_node = first;
    while (current_node != nullptr) {
        const node * const next_node = current_node->next;
        delete current_node->op;
        delete current_node;
        current_node = next_node;
    }
    first = nullptr;
    last = nullptr;
}

template <class T>
void Dlist<T>::copyAll(const Dlist &other) {
    const node *current_node = other.first;
    while (current_node != nullptr) {
        T * const copied_op = new T(*(current_node->op));
        insertBack(copied_op);
        current_node = current_node->next;
    }
}

#endif
