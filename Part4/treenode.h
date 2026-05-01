#ifndef TREENODE_H
#define TREENODE_H

#include <iostream>
using std::cout;
using std::cerr;
using std::endl;
using std::ostream;

#include <memory>
using std::unique_ptr;

#include <utility>
using std::pair;
//Last commit
// TODO your code for the TreeNode class goes here:
template<typename T>
class TreeNode {
public:
    T data;
    unique_ptr<TreeNode<T>> leftChild;
    unique_ptr<TreeNode<T>> rightChild;
    TreeNode<T> *parent;

    TreeNode<T>(T data): data(data), parent(nullptr){}

    TreeNode<T>(): parent(nullptr){}

    void setLeftChild(TreeNode<T> *child)    {
        leftChild = unique_ptr<TreeNode<T>>(child);
        child->parent = this;
    }

    void setRightChild(TreeNode<T> *child){
        rightChild = unique_ptr<TreeNode<T>>(child);
        child->parent = this;
    }

    ostream& write(ostream& output) const{
        if (leftChild){
            leftChild->write(output);
        }
        output<<" "<<this->data<<" ";
        if (rightChild){
            rightChild->write(output);
        }
        return output;
    }
    int maxDepthRecursion(TreeNode<T> *node){
        if (node == nullptr){
            return 0;
        }else{
            int leftDepth = maxDepthRecursion(node->leftChild.get());
            int rightDepth = maxDepthRecursion(node->rightChild.get());

            if (leftDepth >= rightDepth){
                return(leftDepth + 1);
            }
            else {
                return(rightDepth + 1);
            }
        }
        

    }
    int maxDepth(){
        return maxDepthRecursion(this);
    }
};

template<typename T>
class TreeNodeIterator {
private:
    TreeNode<T> *current;


public:
    TreeNodeIterator(TreeNode<T> *currentIn): current(currentIn){}

    T& operator*(){
        return current->data;
    }

    bool operator!=(const TreeNodeIterator &compare){
        return current != compare.current;
    }

    bool operator==(const TreeNodeIterator &compare){
        return current == compare.current;
    }
    TreeNode<T> *plusplus(TreeNode<T> *current){
        if (current->rightChild == nullptr){
            TreeNode<T>* parent = current->parent;
            while (parent != nullptr && current == parent->rightChild.get()){
                current = parent;
                parent = parent->parent;
            }
            return parent;   
        }
        else{
            TreeNode<T> *temp = current->rightChild.get();
            while(temp->leftChild.get() != nullptr){
                temp = temp->leftChild.get();
            }
            return temp;
        }
    }

    void operator++(){
            current = plusplus(current);
        }

    

};

// do not edit below this line

#endif
