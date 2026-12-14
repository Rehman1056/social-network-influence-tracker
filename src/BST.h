#pragma once

#include <iostream>

using namespace std; 

template <typename T>
class BSTNode {
public:
    T data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(T value) : data(value), left(nullptr), right(nullptr) {}
};

template <typename T>
class BST {

private:
    BSTNode<T>* root;

    BSTNode<T>* recursiveInsert(BSTNode<T>* node, T value) {

        if (node == nullptr) {
            return new BSTNode<T>(value);
        }

        if (value < node->data) {
            node->left = recursiveInsert(node->left, value);
        }
        else {
            node->right = recursiveInsert(node->right, value);
        }

        return node;
    }

    bool recursiveSearch(BSTNode<T>* node, T value) const {

        if (node == nullptr)
            return false;

        if (node->data == value)
            return true;

        if (value < node->data)
            return recursiveSearch(node->left, value);

        return recursiveSearch(node->right, value);
    }

    void clear(BSTNode<T>* node) {

        if (node != nullptr) {

            clear(node->left);
            clear(node->right);

            delete node;
        }
    }

public:

    BST() : root(nullptr) {}

    ~BST() {

        clear(root);
        root = nullptr;
    }

    void insertRecursive(T value) {

        root = recursiveInsert(root, value);
    }

    void insertIterative(T value) {

        BSTNode<T>* newNode = new BSTNode<T>(value);

        if (root == nullptr) {

            root = newNode;
            return;
        }

        BSTNode<T>* curr = root;
        BSTNode<T>* parent = nullptr;

        while (curr != nullptr) {

            parent = curr;

            if (value < curr->data)
                curr = curr->left;
            else
                curr = curr->right;
        }

        if (value < parent->data)
            parent->left = newNode;
        else
            parent->right = newNode;
    }

    bool search(T value) const {

        return recursiveSearch(root, value);
    }

    BSTNode<T>* getRoot() {

        return root;
    }
};