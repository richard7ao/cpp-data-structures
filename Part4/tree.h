#ifndef TREE_H
#define TREE_H

#include "treenode.h"
#include <utility>
#include <iostream>


// TODO your code goes here:

template<typename T>
class BinarySearchTree {
private:
    unique_ptr<TreeNode<T>> root;
public:
    BinarySearchTree(): root(nullptr){
    }
    BinarySearchTree(const BinarySearchTree<T> &tree){
        root = unique_ptr<TreeNode<T>>(copyConstructor(tree.root.get()));
    }
    

    TreeNode<T>* copyConstructor(const TreeNode<T> *tree) {
        if (tree == nullptr) {
            return nullptr;
        }
        TreeNode<T>* node = new TreeNode<T>(tree->data);
        if  (tree->leftChild != nullptr){
            node->setLeftChild(copyConstructor(tree->leftChild.get()));
        }
        if  (tree->rightChild != nullptr){
            node->setRightChild(copyConstructor(tree->rightChild.get()));
        }
        return node;
    }

    ostream& write(ostream& output) const{
        root->write(output);
        return output;
    }
    void leftRotation(TreeNode<T>* node){
        TreeNode<T>* rightChild = node->rightChild.release();
        TreeNode<T>* parent = node->parent;
        if(parent == nullptr){
            rightChild->parent = nullptr;
            root.release();
            root = unique_ptr<TreeNode<T>>(rightChild);
        } 
        else{
            if(parent->rightChild == nullptr){
                parent->leftChild.release();
                parent->setLeftChild(rightChild);
                }
            else{
                parent->rightChild.release();
                parent->setRightChild(rightChild);
                }
        }
        rightChild->setLeftChild(node);
    }

    void rightRotation(TreeNode<T>* node){
        TreeNode<T>* leftChild = node->leftChild.release();
        TreeNode<T>* parent = node->parent;
        if(parent == nullptr){
            leftChild->parent = nullptr;
            root.release();
            root = unique_ptr<TreeNode<T>>(leftChild);
        } else{
            if(parent->leftChild.get() == nullptr){
                parent->rightChild.release();
                parent->setRightChild(leftChild);
                }
            else{
                parent->leftChild.release();
                parent->setLeftChild(leftChild);
            }
        }
        leftChild->setRightChild(node);
    }


    void leftRightRotation(TreeNode<T>* node){
        TreeNode<T>* leftChild = node->leftChild.release();
        TreeNode<T>* leftRightChild = leftChild->rightChild.release();
        node->setLeftChild(leftRightChild);
        leftRightChild->setLeftChild(leftChild);
        rightRotation(node);
    }

    void rightLeftRotation(TreeNode<T>* node){
        TreeNode<T>* rightChild = node->rightChild.release();
        TreeNode<T>* rightLeftChild = rightChild->leftChild.release();
        node->setRightChild(rightLeftChild);
        rightLeftChild->setRightChild(rightChild);
        leftRotation(node);
    }
    void rebalance(TreeNode<T>* node){
        if (node->leftChild == nullptr){
            if (node->rightChild.get()->leftChild.get() == nullptr){
                leftRotation(node);
            }
            else{
                rightLeftRotation(node);
            }
        }
        else{
            if (node->leftChild.get()->leftChild.get() == nullptr){
                leftRightRotation(node);
            }
            else{
                rightRotation(node);
            }
        }
    }
    void balanceFactor(TreeNode<T> *node){
        TreeNode<T> *temp = node->parent;
        if(temp != nullptr){
            temp = temp->parent;
            if (temp != nullptr){
                int a=0;
                int b=0;
                if (temp->leftChild.get() != nullptr) {
                    a = maxDepth(temp->leftChild.get());
                }
                if (temp->rightChild.get() != nullptr) {
                    b = maxDepth(temp->rightChild.get());
                }
                if (a - b == 2 || b - a == 2) {
                    rebalance(temp);
                }
            }
        }
    }
    TreeNode<T>* insert(T data){
        TreeNode<T> *tempRoot=root.get();
        if (tempRoot == nullptr) {
            root = unique_ptr<TreeNode<T>>(new TreeNode<T>(data));
            return tempRoot;
        }
        else{
            while(true){
                if (tempRoot->data<data) {
                    if (tempRoot->rightChild.get() == nullptr){
                        TreeNode<T> *node = new TreeNode<T>(data);
                        tempRoot->setRightChild(node);
                        balanceFactor(node);
                        return node;
                    }
                    tempRoot = tempRoot->rightChild.get();
                }
                else if (data < tempRoot->data) {
                    if (tempRoot->leftChild.get() == nullptr){
                        TreeNode<T> *node = new TreeNode<T>(data);
                        tempRoot->setLeftChild(node);
                        balanceFactor(node);
                        return node;
                    }
                    tempRoot = tempRoot->leftChild.get();
                }
                else{
                    return tempRoot;
                }
            }
        }
    }

    TreeNode<T>* find(T data){
        TreeNode<T> *tempRoot=root.get();
        while(true) {
            if (data < tempRoot->data) {
                if (tempRoot->leftChild.get() == nullptr){
                    return nullptr;
                }
                tempRoot = tempRoot->leftChild.get();
            } 
            else if (tempRoot->data < data) {
                if (tempRoot->rightChild.get() == nullptr){
                    return nullptr;
                }
                tempRoot = tempRoot->rightChild.get();
            }
            else {
                return tempRoot;
            }
        }
    }
    void operator=(const BinarySearchTree &tree){
        root = unique_ptr<TreeNode<T>>(copyConstructor(tree.root.get()));
    }

    TreeNodeIterator<T> begin(){
        if(root == nullptr){
            return TreeNodeIterator<T>(nullptr);
        }
        else{
            TreeNode<T> *tempRoot = root.get();
            while(tempRoot->leftChild.get() != nullptr){
                tempRoot = tempRoot->leftChild.get();
            }
            return TreeNodeIterator<T>(tempRoot);
        }
    }
    TreeNodeIterator<T> end(){
        return TreeNodeIterator<T>(nullptr);
    }
    int maxDepth(){
        return maxDepth(root.get());
    }

    int maxDepth(TreeNode<T> *node){
        if (node){
            int leftDepth = maxDepth(node->leftChild.get());
            int rightDepth = maxDepth(node->rightChild.get());
            if (leftDepth < rightDepth){
                return(rightDepth + 1);
            } else {
                
                return(leftDepth + 1);
            }
        }
        else
        {
            
            return 0;
        }

    }

    




};


// do not edit below this line

#endif
