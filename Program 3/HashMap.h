// HashMap.h -- CS3 Programming Assignment #3
//
// A map from std::string keys to values of type V, implemented as a hash
// table with separate chaining. Each bucket holds a singly linked chain of
// Nodes that YOU allocate and free. Do not use std::list, std::forward_list,
// std::unordered_map, std::map, or std::hash anywhere in this file or in
// HashMap.tpp.
//
// Name: Gregory Leong
// SDSU ID: 133207552
//
// RULES
//  - Do NOT change anything in the public section. The grader compiles
//    against this exact public interface.
//  - You MAY add private data members and private helper functions.
//  - Do NOT rename or remove the private members provided below.
//  - Implement every function in HashMap.tpp.

#ifndef HASHMAP_H
#define HASHMAP_H

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

template <class V>
class HashMap {
public:
    // Default bucket count used by the default constructor.
    static constexpr std::size_t DEFAULT_BUCKETS = 16;

    // Postcondition: an empty map with DEFAULT_BUCKETS buckets.
    HashMap();

    // Precondition:  initialBuckets >= 1.
    // Postcondition: an empty map with exactly initialBuckets buckets.
    explicit HashMap(std::size_t initialBuckets);

    // Postcondition: every node has been freed.
    ~HashMap();

    // Copying and moving are disabled for this assignment.
    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;
    HashMap(HashMap&&) = delete;
    HashMap& operator=(HashMap&&) = delete;

    // Postcondition: key maps to value. If key was already present, its old
    // value is replaced and size() is unchanged. The table may resize;
    // after put returns, loadFactor() must be at most 2.0.
    // Returns: true if key was newly inserted, false if an existing value
    //          was replaced.
    bool put(const std::string& key, const V& value);

    // Returns: the value mapped to key, or std::nullopt if key is absent.
    std::optional<V> get(const std::string& key) const;

    // Returns: true if key is present.
    bool contains(const std::string& key) const;

    // Postcondition: key is absent and its node has been freed.
    // Returns: true if key was present (and removed), false otherwise.
    // remove() never shrinks the bucket array.
    bool remove(const std::string& key);

    // Returns: number of key-value pairs stored.
    std::size_t size() const;

    // Returns: size() == 0.
    bool empty() const;

    // ---- Instrumentation (used by the grader and by your experiments) ----

    // Returns: current number of buckets.
    std::size_t bucketCount() const;

    // Returns: size() / bucketCount() as a double.
    double loadFactor() const;

    // Returns: the number of nodes in the longest chain (0 if empty).
    std::size_t longestChain() const;

    // Hash function for keys. You design this. It must not call std::hash.
    // Returns: a hash value for s; the bucket index is
    //          hashString(s) % bucketCount().
    static std::size_t hashString(const std::string& s);

private:
    struct Node {
        std::string key;
        V value;
        Node* next;
    };

    std::vector<Node*> buckets_;
    std::size_t size_ = 0;


    std::size_t true_size_ = 0;

    // Suggested helper: move every node into a new bucket array of
    // newBucketCount buckets WITHOUT allocating new nodes.
    void rehash(std::size_t newBucketCount);



    std::vector<Node*> copy_into_newBuckets_(std::vector<Node*> a, std::size_t newBucketCount) {
        std::vector<Node*> new_buckets;
        new_buckets.reserve(newBucketCount);
        size_t counter = 0;
        for (auto it = a.begin(); it != a.end(); ++it, counter++) {
            if (*it != nullptr && *it-> next == nullptr) {
                // Case 1: No next pointer
                // parse number of index of A -> key % size_
                // new_buckets[hashString(*it->key) / size_] = *it;
                // NEEDS TO BE A PUT
            } else if (*it != nullptr && *it->next != nullptr) {
                // Go to the end of the list and copy that node
                // Maybe loop after using linkedlist_len;
                for (int i = linkedlist_len(*it); i > 0 ; --i) {
                    Node& thing = linkedlist_end(*it);
                    // new_buckets[hashString(thing->key) / size_] = thing;
                    // NEEDS TO BE A PUT

                }
            }
        }
        return new_buckets;
    };

    // Add your own private members below this line.

    // Loop through the next next next next
    int linkedlist_len(Node* d) const {
        int counter = 0; // Valid node
        if (d->next != nullptr) {
            return ++counter + linkedlist_len(d->next);
        }
        return counter + 1;
    }

    Node* end_ofLinkedList(Node* d) {
        if (d->next == nullptr ) {
            return d;
        }
        return end_ofLinkedList(d->next);

    }


    bool linkedlist_findNode(const std::string& key, Node* d, const V& value) {
        while (d->next != nullptr) {
            d = d->next;
            if (d->key == key && d->value != value) {
                d->value = value;
                return true;
            }
            if (d->key == key) {
                return false;
                // ex: if (linkedlist_getNode(key, d)->key != nullptr)
            }
        }
        return false;
    }

    bool linkedlist_findNode_withConst(const std::string& key, Node* d, const V& value) const{
        while (d->next != nullptr) {
            d = d->next;
            if (d->key == key && d->value != value) {
                d->value = value;
                return true;
            }
            if (d->key == key) {
                return false;
                // ex: if (linkedlist_getNode(key, d)->key != nullptr)
            }
        }
        return false;
    }

    int modKeyFormula(const std::string& key) {
        char c = key[0];
        // Used to calculate the formula for the
        return c % size_;
    }

    void linkedlist_delete(Node* d) {
        if (d->next == nullptr) {
            delete d;
            return;
        }
        // Deletes the singly linked list from the bucket
        linkedlist_delete(d->next);
        delete d;
    }

    void linkedlist_deleteNode(const std::string& key) {
        // Check if it is the start of the linkedlist node
        for (auto it = buckets_.begin(); it != buckets_.end(); ++it) {
            if (*it != nullptr && *it->next == nullptr) {
                delete *it;
            }
        }
    }

};

#include "HashMap.tpp"

#endif // HASHMAP_H
