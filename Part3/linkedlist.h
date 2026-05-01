#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "node.h"
#include <iostream>

#include <utility>

using namespace std;
// Do not add any #include statements here.  If you have a convincing need for adding a different `#include` please post in the forum on KEATS.
//Last commit
// TODO your code goes here:
template<typename T>
class LinkedList{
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
        }
        else{
            head ->  previous = node;
            node ->  next = head;
            head = node;
        }
        count+=1;
    }

    T front(){
        return head -> data;
    }

    void push_back(T data){
        Node<T> *node = new Node<T>(data);
        if(count == 0){
            head = node;
            tail = node;
        }
        else{
            tail -> next = node;
            node -> previous = tail;
            tail = node;
        }
        count+=1;
    }

    T back(){
        return tail -> data;
    }

    int size(){
        return count;
    }

    NodeIterator<T> begin() const{
        return NodeIterator<T>(head);
    }

    NodeIterator<T> end() const{
        return NodeIterator<T>(nullptr);
    }
    
    void reverse(){
        Node<T> *nodeT = nullptr;
        Node<T> *node = head;
        while (node !=  nullptr){
            nodeT = node -> previous;
            node -> previous = node -> next;
            node -> next = nodeT;
            node = node -> previous;
        }
        if(nodeT != nullptr){
            head = nodeT -> previous;
        }
    }

    NodeIterator<T> insert(NodeIterator<T> itr, T data){
        Node<T> *newData = new Node<T>(data);
        Node<T> *previousNode = itr.getCurrent() -> previous;
        newData -> next = itr.getCurrent();
        newData -> previous = previousNode;
        previousNode -> next = newData;
        itr.getCurrent() -> previous = newData;
        return NodeIterator<T>(newData);
    }

    NodeIterator<T> erase(NodeIterator<T> itr){
        if (count == 0){
            return NodeIterator<T>(nullptr);
            }
        else if (count == 1){
            itr.delCurrent();
            count-=1;
            return NodeIterator<T>(nullptr);
            }
        else if (itr.getCurrent() == tail){
            tail = itr.getCurrent() -> previous;
            tail -> next = nullptr;
            itr.delCurrent();
            count-=1;
            return NodeIterator<T>(nullptr);
            }
        else if (itr.getCurrent() == head){
            head = itr.getCurrent() -> next;
            head -> previous = nullptr;
            itr.delCurrent();
            count-=1;
            return NodeIterator<T>(head);
            }
        else{
            itr.getCurrent() -> next -> previous = itr.getCurrent() -> previous;
            itr.getCurrent() -> previous -> next = itr.getCurrent() -> next;
            NodeIterator<T> nodeT = NodeIterator<T>(itr.getCurrent());
            ++itr;
            nodeT.delCurrent();
            count-=1;
            return itr;
        }
    };
};



// do not edit below this line

#endif
