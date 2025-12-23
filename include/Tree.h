#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <string>
#include <vector>

template <typename T>
class TreeNode {
public:
    T data;
    std::vector<TreeNode*> children;
    
    TreeNode(T val) : data(val) {}
    
    ~TreeNode() {
        for (auto child : children) {
            delete child;
        }
    }
};

template <typename T>
class Tree {
private:
    TreeNode<T>* root;
    
    TreeNode<T>* search(TreeNode<T>* node, T value) {
        if (node == nullptr) return nullptr;
        if (node->data == value) return node;
        
        for (auto child : node->children) {
            TreeNode<T>* result = search(child, value);
            if (result != nullptr) return result;
        }
        return nullptr;
    }
    
    void deleteTree(TreeNode<T>* node) {
        if (node != nullptr) {
            delete node;
        }
    }
    
public:
    Tree(T rootValue) {
        root = new TreeNode<T>(rootValue);
    }
    
    ~Tree() {
        deleteTree(root);
    }
    
    void addChild(T parentValue, T childValue) {
        TreeNode<T>* parent = search(root, parentValue);
        if (parent != nullptr) {
            parent->children.push_back(new TreeNode<T>(childValue));
        }
    }
    
    TreeNode<T>* findNode(T value) {
        return search(root, value);
    }
    
    TreeNode<T>* getRoot() {
        return root;
    }
    
    void printTree(TreeNode<T>* node, int level = 0) {
        if (node == nullptr) return;
        for (int i = 0; i < level; i++) std::cout << "  ";
        std::cout << node->data << std::endl;
        for (auto child : node->children) {
            printTree(child, level + 1);
        }
    }
};

#endif
