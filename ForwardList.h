#ifndef FORWARD_LIST_H
#define FORWARD_LIST_H

#include <iostream>
#include <vector>
#include <stdexcept>

template <class T>
class List {
private:
    struct Node {
        T data;
        Node* next = nullptr;
        Node(const T& value = T{}, Node* ptr = nullptr) : data(value), next(ptr) {}
    };
    Node* first = nullptr;

public:
    List() : first(nullptr) {}

    List(size_t size, const T& value = T{}) : first(nullptr) {
        if (size == 0) {
            return;
        }
        first = new Node(value);
        Node* cur = first;
        for (size_t i = 1; i < size; i++) {
            cur->next = new Node(value);
            cur = cur->next;
        }
    }

    List(const List& m) : first(nullptr) {
        if (!m.first) {
            return;
        }
        first = new Node(m.first->data, nullptr);
        Node* cur = first;
        Node* curr = m.first;
        while (curr->next != nullptr) {
            cur->next = new Node(curr->next->data, nullptr);
            cur = cur->next;
            curr = curr->next;
        }
    }

    List& operator=(const List& m) {
        if (this != &m) {
            List tmp(m);
            swap(tmp);
        }
        return *this;
    }

    ~List() {
        clear();
    }

    bool empty() const {
        return first == nullptr;
    }

    void push_front(const T& value) {
        first = new Node(value, first);
    }

    void pop_front() {
        if (first != nullptr) {
            Node* cur = first;
            first = first->next;
            delete cur;
        }
    }

    void clear() {
        while (first != nullptr) {
            Node* cur = first;
            first = first->next;
            delete cur;
        }
    }

    T& front() {
        if (empty()) {
            throw std::out_of_range("Error!");
        }
        return first->data;
    }

    const T& front() const {
        if (empty()) {
            throw std::out_of_range("Error!");
        }
        return first->data;
    }

    class Iterator {
    private:
        Node* cur;

    public:
        Iterator(Node* m = nullptr) : cur(m) {}

        T& operator*() {
            if (cur == nullptr) {
                throw std::out_of_range("Error!");
            }
            return cur->data;
        }

        T* operator->() {
            if (cur == nullptr) {
                throw std::out_of_range("Error!");
            }
            return &(cur->data);
        }

        Iterator& operator++() {
            if (cur != nullptr) {
                cur = cur->next;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator copy = *this;
            if (cur != nullptr) {
                cur = cur->next;
            }
            return copy;
        }

        bool operator==(const Iterator& m) const {
            return cur == m.cur;
        }

        bool operator!=(const Iterator& m) const {
            return cur != m.cur;
        }

        Node* get_cur() const {
            return cur;
        }
    };

    Iterator begin() {
        return Iterator(first);
    }

    Iterator end() {
        return Iterator(nullptr);
    }

    size_t size() const {
        size_t count = 0;
        Node* cur = first;
        while (cur) {
            count++;
            cur = cur->next;
        }
        return count;
    }

    void swap(List& m) {
        Node* temp = first;
        first = m.first;
        m.first = temp;
    }

    void insert_after_it(Iterator pos, const T& value) {
        Node* ptr = pos.get_cur();
        if (ptr != nullptr) {
            ptr->next = new Node(value, ptr->next);
        }
        else {
            push_front(value);
        }
    }

    void erase_after_it(Iterator pos) {
        Node* ptr = pos.get_cur();
        if (ptr != nullptr && ptr->next != nullptr) {
            Node* tmp = ptr->next;
            ptr->next = ptr->next->next;
            delete tmp;
        }
    }

    T& operator[](size_t index) {
        Node* cur = first;
        for (size_t i = 0; cur != nullptr; i++) {
            if (i == index)
                return cur->data;
            cur = cur->next;
        }
        throw std::out_of_range("Error!");
    }

    const T& operator[](size_t index) const {
        Node* cur = first;
        for (size_t i = 0; cur != nullptr; i++) {
            if (i == index)
                return cur->data;
            cur = cur->next;
        }
        throw std::out_of_range("Error!");
    }

    // Task
    std::vector<T> find_middle() const {
        std::vector<T> result;

        if (first == nullptr) {
            return result; 
        }

        Node* slow = first;
        Node* fast = first;
        Node* prev = nullptr;

        while (fast != nullptr && fast->next != nullptr) {
            fast = fast->next->next;
            prev = slow;
            slow = slow->next;
        }

        if (fast == nullptr) {
            result.push_back(prev->data);
            result.push_back(slow->data);
        }
        else {
            result.push_back(slow->data);
        }

        return result;
    }

private:
    Node* insert_after(T el, Node* prev) {
        if (!prev) {
            push_front(el);
            return first;
        }
        Node* tmp = new Node(el);
        tmp->next = prev->next;
        prev->next = tmp;
        return tmp;
    }

    Node* insert_front(T value) {
        Node* tmp = new Node;
        tmp->next = first;
        first = tmp;
        tmp->data = value;
        return first;
    }

    Node* erase_after(Node* prev) {
        if (!prev) {
            return erase_front();
        }
        Node* tmp = nullptr;
        if (prev->next) {
            tmp = prev->next->next;
            delete prev->next;
            prev->next = tmp;
        }
        return tmp;
    }

    Node* erase_front() {
        if (!first) {
            return nullptr;
        }
        Node* tmp = first;
        first = first->next;
        delete tmp;
        return first;
    }
};

#endif 