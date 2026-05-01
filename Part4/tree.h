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
                        return node;
                    }
                    tempRoot = tempRoot->rightChild.get();
                }
                else if (data < tempRoot->data) {
                    if (tempRoot->leftChild.get() == nullptr){
                        TreeNode<T> *node = new TreeNode<T>(data);
                        tempRoot->setLeftChild(node);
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
