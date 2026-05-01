#ifndef NODE_H
#define NODE_H

#include <iostream>
using std::cout;
using std::cerr;
using std::endl;

// Do not add any #include statements here.  If you have a convincing need for adding a different `#include` please post in the forum on KEATS.
//Last commit
// TODO your code for the Node class goes here:

template<typename T>
class Node{
public:
    T data;
    Node *next;
    Node *previous;
    Node(T data): data(data), next(nullptr), previous(nullptr) {}
};

// (Note the 'NodeIterator' class will report lots of errors until Node exists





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

    // TODO: complete the code for NodeIterator here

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

// do not edit below this line

#endif
