// ============================================================================
//  AVLTree.h  -  MODULE 2 (Hierarchical Structures): Balanced Tree (AVL)
// ----------------------------------------------------------------------------
//  An AVL tree is a BST that repairs itself. At every node:
//      balance factor = height(left) - height(right)  must be -1, 0 or +1.
//  After each insert/delete we walk back up; if a node becomes unbalanced
//  (+2 or -2) we fix it with a ROTATION. Height is guaranteed O(log n),
//  so search / insert / delete are ALWAYS O(log n) - even for sorted input.
//
//  Used in the hotel for: the GUEST MASTER INDEX keyed by GUEST ID.
//    Guest IDs are handed out in increasing order (1001, 1002, 1003 ...).
//    A plain BST fed increasing keys degenerates into a straight line
//    (height = n, search = O(n)). The AVL tree rotates to stay bushy.
//    The benchmark menu proves this: 2000 sequential IDs -> BST height 2000,
//    AVL height 11.
//
//  The four imbalance cases:
//    LL (left-left)   -> single right rotation
//    RR (right-right) -> single left rotation
//    LR (left-right)  -> left rotation on child, then right rotation
//    RL (right-left)  -> right rotation on child, then left rotation
// ============================================================================
#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <iostream>
#include <string>

template <typename K, typename V>
class AVLTree {
private:
    struct Node {
        K     key;
        V     value;
        Node* left;
        Node* right;
        int   height;    // height of the subtree rooted here (leaf = 1)
        Node(const K& k, const V& v) : key(k), value(v), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;
    int   count;

    static int h(Node* n) { return n ? n->height : 0; }
    static int maxInt(int a, int b) { return a > b ? a : b; }
    static void update(Node* n) { n->height = 1 + maxInt(h(n->left), h(n->right)); }
    static int balanceOf(Node* n) { return n ? h(n->left) - h(n->right) : 0; }

    /*        y                x
             / \              / \
            x   C    --->    A   y
           / \                  / \
          A   B                B   C        (right rotation)  */
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* B = x->right;
        x->right = y;
        y->left  = B;
        update(y);
        update(x);
        rotations++;
        if (traceRotations) std::cout << "    [AVL] right rotation at key " << keyLabel(y->key) << "\n";
        return x;
    }

    /*      x                    y
           / \                  / \
          A   y      --->      x   C
             / \              / \
            B   C            A   B          (left rotation)  */
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* B = y->left;
        y->left  = x;
        x->right = B;
        update(x);
        update(y);
        rotations++;
        if (traceRotations) std::cout << "    [AVL] left rotation at key " << keyLabel(x->key) << "\n";
        return y;
    }

    // Decide which of the 4 cases applies and fix it.
    Node* rebalance(Node* node) {
        update(node);
        int bf = balanceOf(node);
        if (bf > 1) {                                   // left-heavy
            if (balanceOf(node->left) < 0)              // LR case
                node->left = rotateLeft(node->left);
            return rotateRight(node);                   // LL case
        }
        if (bf < -1) {                                  // right-heavy
            if (balanceOf(node->right) > 0)             // RL case
                node->right = rotateRight(node->right);
            return rotateLeft(node);                    // RR case
        }
        return node;                                    // already balanced
    }

    Node* insertRec(Node* node, const K& key, const V& value, bool& inserted) {
        if (node == nullptr) { inserted = true; return new Node(key, value); }
        comparisons++;
        if (key < node->key)      node->left  = insertRec(node->left,  key, value, inserted);
        else if (node->key < key) node->right = insertRec(node->right, key, value, inserted);
        else { inserted = false; return node; }        // duplicate: nothing changed
        return rebalance(node);                         // fix on the way back up
    }

    Node* findRec(Node* node, const K& key) const {
        if (node == nullptr) return nullptr;
        comparisons++;
        if (key < node->key) return findRec(node->left, key);
        if (node->key < key) return findRec(node->right, key);
        return node;
    }

    static Node* minNode(Node* n) { while (n->left) n = n->left; return n; }

    Node* removeRec(Node* node, const K& key, bool& removed) {
        if (node == nullptr) return nullptr;
        if (key < node->key)      node->left  = removeRec(node->left,  key, removed);
        else if (node->key < key) node->right = removeRec(node->right, key, removed);
        else {
            removed = true;
            if (node->left == nullptr || node->right == nullptr) {
                Node* child = node->left ? node->left : node->right;
                delete node;
                return child;                           // may be nullptr; nothing to rebalance here
            }
            Node* succ = minNode(node->right);          // two children: use in-order successor
            node->key   = succ->key;
            node->value = succ->value;
            bool dummy = false;
            node->right = removeRec(node->right, succ->key, dummy);
        }
        return rebalance(node);
    }

    template <typename Fn>
    void inorderRec(Node* node, Fn& fn) const {
        if (!node) return;
        inorderRec(node->left, fn);
        fn(node->key, node->value);
        inorderRec(node->right, fn);
    }

    void destroyRec(Node* node) {
        if (!node) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

    // Recursively verify the AVL property and BST ordering (shown in the Inspector and benchmark).
    bool validRec(Node* node, const K* lo, const K* hi, int& heightOut) const {
        if (!node) { heightOut = 0; return true; }
        if (lo && !(*lo < node->key)) return false;
        if (hi && !(node->key < *hi)) return false;
        int lh, rh;
        if (!validRec(node->left, lo, &node->key, lh)) return false;
        if (!validRec(node->right, &node->key, hi, rh)) return false;
        int diff = lh - rh;
        if (diff > 1 || diff < -1) return false;
        heightOut = 1 + maxInt(lh, rh);
        return heightOut == node->height;
    }

    template <typename KeyToStr>
    void printRec(Node* node, int depth, KeyToStr& toStr, std::ostream& out) const {
        if (!node) return;
        printRec(node->right, depth + 1, toStr, out);
        for (int i = 0; i < depth; i++) out << "        ";
        out << toStr(node->key) << "(h" << node->height << ")\n";
        printRec(node->left, depth + 1, toStr, out);
    }

    // Printing helper for the rotation trace: works for numeric keys.
    template <typename T> static std::string keyLabel(const T& k) { return std::to_string(k); }
    static std::string keyLabel(const std::string& k) { return k; }

public:
    mutable long long comparisons = 0;
    long long rotations = 0;
    bool traceRotations = false;   // Inspector can switch this on to SEE rotations happen

    AVLTree() : root(nullptr), count(0) {}
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    ~AVLTree() { destroyRec(root); }

    bool insert(const K& key, const V& value) {
        bool inserted = false;
        root = insertRec(root, key, value, inserted);
        if (inserted) count++;
        return inserted;
    }

    V* find(const K& key) {
        Node* n = findRec(root, key);
        return n ? &n->value : nullptr;
    }
    const V* find(const K& key) const {
        Node* n = findRec(root, key);
        return n ? &n->value : nullptr;
    }

    bool remove(const K& key) {
        bool removed = false;
        root = removeRec(root, key, removed);
        if (removed) count--;
        return removed;
    }

    template <typename Fn> void inorder(Fn fn) const { inorderRec(root, fn); }

    template <typename KeyToStr>
    void printSideways(KeyToStr toStr, std::ostream& out = std::cout) const {
        if (!root) { out << "(empty tree)\n"; return; }
        printRec(root, 0, toStr, out);
    }

    bool isValidAVL() const { int hh; return validRec(root, nullptr, nullptr, hh); }
    int  height() const { return h(root); }
    int  size()   const { return count; }
    bool empty()  const { return count == 0; }
};

#endif
