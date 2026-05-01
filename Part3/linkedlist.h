#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "node.h"
#include <iostream>

#include <utility>

using namespace std;
// Do not add any #include statements here.  If you have a convincing need for adding a different `#include` please post in the forum on KEATS.

// TODO your code goes here:
template<typename T>
class LinkedList {
private:
    Node<T> *head;
    Node<T> *tail;
    int count;

public:
    LinkedList():head(nullptr), tail(nullptr), count(0){}
    LinkedList(initializer_list<T> list):head(nullptr), tail(nullptr), count(0){
        for(auto data : list){
            push_back(data);
        }
    }

    void push_front(T data){
        Node<T> *node = new Node<T>(data);
        if(count == 0){
            head = node;
            tail = node;
        }else{
            head->previous = node;
            node->next = head;
            head = node;

        }
        ++count;
    }

    T front(){
        return head->data;
    }

    void push_back(T data){
        Node<T> *node = new Node<T>(data);
        if(count == 0){
            head = node;
            tail = node;
        }else{
            tail->next = node;
            node->previous = tail;
            tail = node;
        }
        ++count;
    }

    T back(){
        return tail->data;
    }

    int size(){
        return count;
    }

    NodeIterator<T> begin() const {
        return NodeIterator<T>(head);
    }

    NodeIterator<T> end() const {
        return NodeIterator<T>(nullptr);
    }
    
    void reverse() {
        Node<T> *temp = nullptr;
        Node<T> *node = head;
        while (node !=  nullptr){
            temp = node->previous;
            node->previous = node->next;
            node->next = temp;
            node = node->previous;
        }
        if(temp != nullptr) {
            head = temp->previous;
        }
    }

    NodeIterator<T> insert(NodeIterator<T> itr, T data){
        Node<T> *newData = new Node<T>(data);
        Node<T> *previousNode = itr.getCurrent()->previous;
        newData->previous = previousNode;
        newData->next = itr.getCurrent();
        previousNode->next = newData;
        itr.getCurrent()->previous = newData;
        return NodeIterator<T>(newData);
    }

    NodeIterator<T> erase(NodeIterator<T> itr){
        if (count == 0){
            return NodeIterator<T>(nullptr);
        }else if (count == 1){
            itr.delCurrent();
            --count;
            return NodeIterator<T>(nullptr);
        }else if (itr.getCurrent() == head){
            head = itr.getCurrent()->next;
            head->previous = nullptr;
            itr.delCurrent();
            --count;
            return NodeIterator<T>(head);
        }else if (itr.getCurrent()==tail){
            tail = itr.getCurrent()->previous;
            tail->next = nullptr;
            itr.delCurrent();
            --count;
            return NodeIterator<T>(nullptr);
        }else{
            itr.getCurrent()->previous->next = itr.getCurrent()->next;
            itr.getCurrent()->next->previous = itr.getCurrent()->previous;
            NodeIterator<T> temp = NodeIterator<T>(itr.getCurrent());
            ++itr;
            temp.delCurrent();
            --count;
            return itr;
        }
    };
};



// do not edit below this line

#endif
