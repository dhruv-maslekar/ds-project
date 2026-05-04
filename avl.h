#ifndef AVL_H
#define AVL_H

#include <bits/stdc++.h>
using namespace std;

struct AVLNode {
    string key;
    vector<int> docIDs;
    AVLNode *left, *right;
    int height;

    AVLNode(string k, int id) {
        key = k;
        docIDs.push_back(id);
        left = right = NULL;
        height = 1;
    }
};

class AVL {
public:
    AVLNode* root = NULL;

    int height(AVLNode* n) {
        return n ? n->height : 0;
    }

    int balance(AVLNode* n) {
        return n ? height(n->left) - height(n->right) : 0;
    }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* t = x->right;

        x->right = y;
        y->left = t;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* t = y->left;

        y->left = x;
        x->right = t;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }

    AVLNode* insert(AVLNode* node, string key, int id) {
        if (!node) return new AVLNode(key, id);

        if (key < node->key)
            node->left = insert(node->left, key, id);
        else if (key > node->key)
            node->right = insert(node->right, key, id);
        else {
            node->docIDs.push_back(id);
            return node;
        }

        node->height = 1 + max(height(node->left), height(node->right));

        int b = balance(node);

        if (b > 1 && key < node->left->key) return rightRotate(node);
        if (b < -1 && key > node->right->key) return leftRotate(node);

        if (b > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (b < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void insertWord(string word, int docID) {
        root = insert(root, word, docID);
    }

    AVLNode* search(AVLNode* node, string key) {
        if (!node || node->key == key) return node;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    vector<int> getDocs(string word) {
        AVLNode* node = search(root, word);
        if (!node) return {};
        return node->docIDs;
    }
};

#endif