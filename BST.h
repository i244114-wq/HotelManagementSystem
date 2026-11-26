// ============================================================================
//  BST.h  -  MODULE 2 (Hierarchical Structures): Binary Search Tree
// ----------------------------------------------------------------------------
//  Rule for every node: everything in the LEFT subtree is smaller, everything
//  in the RIGHT subtree is bigger. Search = start at the root, go left or
//  right, repeat. Cost = height of the tree.
//
//  Used in the hotel for: the GUEST NAME DIRECTORY.
//    Key = (lower-case name, guest ID). The ID breaks ties, because two
//    guests can share the same name ("Ali Khan" twice).
//    * In-order traversal  -> alphabetical guest list, no sorting needed.
//    * Range search        -> "all guests named X" and "names starting with
//                             'Ah'" by visiting only the relevant branches.
//
//  Why a plain BST is acceptable HERE: names arrive in a roughly random
//  order, and random insertions give an expected height of O(log n).
//  Contrast: guest IDs arrive in increasing order (1001, 1002, ...) which
//  would turn a plain BST into a "linked list" of height n - that is why the
//  ID index uses an AVL tree instead (see AVLTree.h and the benchmark).
//
//  Every operation here is written RECURSIVELY (Module 4 showcase).
// ============================================================================
#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>

template <typename K, typename V>
class BST {
private:
    struct Node {
        K     key;
        V     value;
        Node* left;
        Node* right;
        Node(const K& k, const V& v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int   count;

    // ---- recursive helpers ----
    Node* insertRec(Node* node, const K& key, const V& value, bool& inserted) {
        if (node == nullptr) { inserted = true; return new Node(key, value); }  // empty spot found
        comparisons++;
        if (key < node->key)       node->left  = insertRec(node->left,  key, value, inserted);
        else if (node->key < key)  node->right = insertRec(node->right, key, value, inserted);
        else inserted = false;                                                   // duplicate key
        return node;
    }

    Node* findRec(Node* node, const K& key) const {
        if (node == nullptr) return nullptr;                 // not found
        comparisons++;
        if (key < node->key) return findRec(node->left, key);
        if (node->key < key) return findRec(node->right, key);
        return node;                                         // found
    }

    static Node* minNode(Node* node) {
        while (node->left != nullptr) node = node->left;
        return node;
    }

    // Three deletion cases: leaf, one child, two children.
    Node* removeRec(Node* node, const K& key, bool& removed) {
        if (node == nullptr) return nullptr;
        if (key < node->key)      node->left  = removeRec(node->left,  key, removed);
        else if (node->key < key) node->right = removeRec(node->right, key, removed);
        else {
            removed = true;
            if (node->left == nullptr) {           // case 1 & 2: 0 or 1 child (right)
                Node* r = node->right; delete node; return r;
            }
            if (node->right == nullptr) {          // case 2: 1 child (left)
                Node* l = node->left; delete node; return l;
            }
            // case 3: two children -> copy in-order successor, then delete it
            Node* succ = minNode(node->right);
            node->key   = succ->key;
            node->value = succ->value;
            bool dummy = false;
            node->right = removeRec(node->right, succ->key, dummy);
        }
        return node;
    }

    template <typename Fn>
    void inorderRec(Node* node, Fn& fn) const {
        if (node == nullptr) return;
        inorderRec(node->left, fn);
        fn(node->key, node->value);
        inorderRec(node->right, fn);
    }

    // Visit keys in [lo, hi] only, skipping branches that cannot contain them.
    template <typename Fn>
    void rangeRec(Node* node, const K& lo, const K& hi, Fn& fn) const {
        if (node == nullptr) return;
        if (lo < node->key) rangeRec(node->left, lo, hi, fn);            // smaller keys may exist on the left
        if (!(node->key < lo) && !(hi < node->key)) fn(node->key, node->value);
        if (node->key < hi) rangeRec(node->right, lo, hi, fn);           // bigger keys may exist on the right
    }

    int heightRec(Node* node) const {
        if (node == nullptr) return 0;
        int l = heightRec(node->left), r = heightRec(node->right);
        return 1 + (l > r ? l : r);
    }

    void destroyRec(Node* node) {
        if (node == nullptr) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

    template <typename KeyToStr>
    void printRec(Node* node, int depth, KeyToStr& toStr, std::ostream& out) const {
        if (node == nullptr) return;
        printRec(node->right, depth + 1, toStr, out);
        for (int i = 0; i < depth; i++) out << "        ";
        out << toStr(node->key) << "\n";
        printRec(node->left, depth + 1, toStr, out);
    }

public:
    mutable long long comparisons = 0;   // counted for the benchmark

    BST() : root(nullptr), count(0) {}
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    ~BST() { destroyRec(root); }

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
    template <typename Fn> void rangeVisit(const K& lo, const K& hi, Fn fn) const { rangeRec(root, lo, hi, fn); }

    // Sideways picture: root on the left, right subtree printed above.
    template <typename KeyToStr>
    void printSideways(KeyToStr toStr, std::ostream& out = std::cout) const {
        if (root == nullptr) { out << "(empty tree)\n"; return; }
        printRec(root, 0, toStr, out);
    }

    int  height() const { return heightRec(root); }
    int  size()   const { return count; }
    bool empty()  const { return count == 0; }
};

#endif
