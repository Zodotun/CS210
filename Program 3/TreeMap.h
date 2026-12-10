// TreeMap.h -- CS3 Programming Assignment #3
//
// An ordered map from keys of type K to values of type V, implemented as a
// red-black binary search tree. You may implement EITHER:
//   (a) a standard red-black tree (as in the textbook, equivalent to a
//       2-4 tree), or
//   (b) a left-leaning red-black tree (LLRB, equivalent to a 2-3 tree;
//       see the assignment handout for its definition).
// State which one you implemented in the comment below.
//
// Name: Gregory Leong
// SDSU ID: 133207552
// Variant implemented (standard RB or LLRB): LLRB
//
// RULES
//  - Do NOT change anything in the public section. The grader compiles
//    against this exact public interface.
//  - Do NOT rename or remove the private members provided below; some
//    grading tests inspect them. You MAY add private data members and
//    private helper functions
//    (for example, a parent pointer in Node if you use the standard variant).
//  - Do not use std::map, std::set, or any other library tree.
//  - Implement every function in TreeMap.tpp.

#ifndef TREEMAP_H
#define TREEMAP_H

#include <concepts>
#include <cstddef>
#include <optional>
#include <vector>

template <std::totally_ordered K, class V>
class TreeMap {
public:
    // Postcondition: an empty map.
    TreeMap() = default;

    // Postcondition: every node has been freed.
    ~TreeMap();

    // Copying and moving are disabled for this assignment.
    TreeMap(const TreeMap&) = delete;
    TreeMap& operator=(const TreeMap&) = delete;
    TreeMap(TreeMap&&) = delete;
    TreeMap& operator=(TreeMap&&) = delete;

    // Postcondition: key maps to value and every red-black property holds.
    // If key was already present, its old value is replaced, size() is
    // unchanged, and the tree's shape is unchanged.
    // Returns: true if key was newly inserted, false if a value was replaced.
    bool put(const K& key, const V& value);

    // Returns: the value mapped to key, or std::nullopt if key is absent.
    std::optional<V> get(const K& key) const;

    // Returns: true if key is present.
    bool contains(const K& key) const;

    // Returns: number of key-value pairs stored.
    std::size_t size() const;

    // Returns: size() == 0.
    bool empty() const;

    // Returns: the number of EDGES on the longest path from the root down to
    //          a node with no children. An empty tree has height -1; a tree
    //          with one node has height 0.
    int height() const;

    // Returns: the largest key that is <= key, or std::nullopt if every key
    //          in the map is greater than key (or the map is empty).
    std::optional<K> floorKey(const K& key) const;

    // Returns: all keys in ascending order.
    std::vector<K> keys() const;

    // EXTRA CREDIT. Leave the provided stub in place if you skip it.
    // Postcondition: key is absent, its node has been freed, and every
    // red-black property holds.
    // Returns: true if key was present (and removed), false otherwise.
    bool remove(const K& key);

private:
    enum class Color { Red, Black };

    struct Node {
        K key;
        V value;
        Color color;
        Node* left;
        Node* right;
        // Added
        Node* parent;
        size_t height_right;
        size_t height_left;
    };

    Node* root_ = nullptr;
    std::size_t size_ = 0;

    // Add your own private members below this line.


    // Other traversals causes memory leaks, hence post order

    void deleteTree(Node* d) {
        if (d == nullptr) {
            return;
        }

        deleteTree(d->left);
        deleteTree(d->right);
        delete d;
    }

    // Reason for having a Pre order is to easily modify the root
    // instead of waiting a few more operations to find it with other traversals


    void leftRotation(Node* d) {
        Node* e = d->right;
        d->right = e->left;
        if (e->left != nullptr) {
            e->left->parent = d;
        }
        e->parent = d->parent;
        if (d->parent == nullptr) {
            root_ = e;
        }
        else {
            if (d == d->parent->left) {
                d->parent->left = e;
            } else {
                d->parent->right = e;
            }
        }
        e->left = d;
        d->parent = e;
    }

    void rightRotation(Node* d) {
        Node* e = d->left;
        d->left = e->right;
        if (e->right != nullptr) {
            e->right->parent = d;
        }
        e->parent = d->parent;
        if (d->parent == nullptr) {
            root_ = e;
        } else if (d == d->parent->left){
                d->parent->left = e;
        } else  d->parent->right = e;

        e->right = d;
        d->parent = e;
    }

    int calculateHeight(Node* d) const {
        /* Explanation:
         * Assuming root_, the plus 1 is the savior for the function since it starts from the bottom and then goes up
         * Max because it only cares about the height.
         */
        if (d == nullptr) {
            return -1;
        }
        return std::ranges::max(calculateHeight(d->left), calculateHeight(d->right)) + 1;
    }

    // Assign every node a height number after insertion
    void reassign_LR_height_number(Node* d) {
        if (d == nullptr) {
            return;
        }
        reassign_height_number(d->left);
        d->left_height = calculateHeight(d->left);
        d->right_height = calculateHeight(d->right);
        reassign_height_number(d->right);
    }


    void fixInsert(Node* d) {
        while (d != root_ && d->parent->color == Color::Red) {
            // It's on the left side
            Node* grandparent = d->parent->parent;
            if (grandparent == nullptr) {
                break;
            }
            if (d->parent == d->parent->parent->left) {
                Node* uncle = grandparent->right;
                        if (uncle != nullptr && uncle->color == Color::Red) {
                            d->parent->color = Color::Black;
                            uncle->color = Color::Black;
                            d->parent->parent->color = Color::Red;
                            d = grandparent;
                        } else {
                            if (d == d->parent->right) {
                                d = d->parent;
                                leftRotation(d);
                            }

                            d->parent->color = Color::Black;
                            d->parent->parent->color = Color::Red;
                            rightRotation(d->parent->parent);
                        }
            }
            // It's on the right side
            else {
                Node* uncle = d->parent->parent->left;
                if (uncle != nullptr && uncle->color == Color::Red) {
                    d->parent->color = Color::Black;
                    uncle->color = Color::Black;
                    d->parent->parent->color = Color::Red;
                    d = grandparent;
                } else {
                    if (d == d->parent->left) {
                        d = d->parent;
                        rightRotation(d);
                    }

                    d->parent->color = Color::Black;
                    d->parent->parent->color = Color::Red;
                    leftRotation(d->parent->parent);
                }
            }
        }

        root_->color = Color::Black;
    }

    bool put_InOrder_AfterRoot(Node* d, Node* t, const V& value) {
        // Let Node d = inserted node
        // Let Node t = possible parent node as a single edge case threw this off from being a parent node
        if (d->key > t->key && t->right == nullptr)  {
            d->color = Color::Red;
            d->parent = t;
            t->right = d;
            if (d->parent->parent == nullptr)
                return true;
            fixInsert(d);
            return true;
        }
        if (d->key < t->key && t->left == nullptr) {
            d->color = Color::Red;
            d->parent = t;
            t->left = d;
            if (d->parent->parent == nullptr)
                return true;
            fixInsert(d);
            return true;
        }
        if (d->key > t->key && t->right != nullptr) {
            return put_InOrder_AfterRoot(d, t->right, d->value);
        }
         if (d->key < t->key && t->left != nullptr) {
            return put_InOrder_AfterRoot(d, t->left, d->value);
        }
        return false;
    }

    bool put_InOrder_initialCheck(Node* d) {
        if (root_ == nullptr) {
            root_ = d;
            root_->color = Color::Black;
            return true;
        }
        // Return in order to safeguard for further implementation
        return put_InOrder_AfterRoot(d, root_, d->value);
    }

    void pre_OrderTraversal_get(const K& key, Node* d, std::optional<V>& t) const {
        if (d == nullptr) {
            return;
        }
        if (d->key == key) {
            t = d->value;
        }
        pre_OrderTraversal_get(key, d->left, t);
        pre_OrderTraversal_get(key, d->right, t);
    }

    void inOrderTraversal_contains(Node* d, const K& key, bool& value) const {
        if (d == nullptr) {
            return;
        }
        inOrderTraversal_contains(d->left, key, value);
        if (d->key == key) {
            value = true;
            return;
        }
        inOrderTraversal_contains(d->right, key, value);
    }

    void inOrderTraversal_floorKeyComparison(Node* d, const K& key, K& maxKey, bool& marker) const{
        if (d == nullptr) {
            return;
        }
        inOrderTraversal_floorKeyComparison(d->left, key, maxKey, marker);
        if (d->key > maxKey) {
            maxKey = d->key;
            marker = true;
        }
        inOrderTraversal_floorKeyComparison(d->right, key, maxKey, marker);
    }

    void postOrderTraversal_keys(Node* d, std::vector<K>& keys) const {
        if (d == nullptr) {
            return;
        }

        postOrderTraversal_keys(d->left, keys);
        postOrderTraversal_keys(d->right, keys);
        keys.push_back(d->key);
    }

};

#include "TreeMap.tpp"

#endif // TREEMAP_H
