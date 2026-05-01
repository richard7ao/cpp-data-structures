#ifndef NODE_H
#define NODE_H

#include <iostream>
using std::cout;
using std::cerr;
using std::endl;

template<typename T>
class Node{
public:
    T data;
    Node *next;
    Node *previous;
    Node(T data): data(data), next(nullptr), previous(nullptr) {}
};





template<typename T>
class NodeIterator {
  
private:
    
    Node<T>* current;
    
public:
    

    NodeIterator(Node<T>* currentIn)
        : current(currentIn) {        
    }

    T & operator*() {
        return current->data;
    }

    void operator++(){
        current = current->next;
    }

    bool operator==(const NodeIterator<T> compare){
        return current == compare.current;
    }

    bool operator!=(const NodeIterator<T> compare){
        return current != compare.current;
    }

    Node<T>* getCurrent(){
        return current;
    }

    Node<T>* setCurrent(Node<T>* newCurrent){
        current = newCurrent;
        return current;
    }

    void delCurrent() {
        delete current;
    }

    
        
};


#endif
