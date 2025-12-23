#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdexcept>

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(T val) : data(val), next(nullptr) {}
    };
    
    Node* head;
    int size;
    
public:
    LinkedList() : head(nullptr), size(0) {}
    
    ~LinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    
    void insert(int index, T value) {
        if (index < 0 || index > size) {
            throw std::out_of_range("Invalid index");
        }
        
        Node* newNode = new Node(value);
        if (index == 0) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* current = head;
            for (int i = 0; i < index - 1; i++) {
                current = current->next;
            }
            newNode->next = current->next;
            current->next = newNode;
        }
        size++;
    }
    
    void remove(int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Invalid index");
        }
        
        Node* temp;
        if (index == 0) {
            temp = head;
            head = head->next;
        } else {
            Node* current = head;
            for (int i = 0; i < index - 1; i++) {
                current = current->next;
            }
            temp = current->next;
            current->next = temp->next;
        }
        delete temp;
        size--;
    }
    
    T get(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Invalid index");
        }
        
        Node* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }
    
    void append(T value) {
        insert(size, value);
    }
    
    int getSize() const {
        return size;
    }
    
    bool isEmpty() const {
        return head == nullptr;
    }
};

#endif
