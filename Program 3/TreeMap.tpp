// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name: Gregory Leong
// SDSU ID: 133207552
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <stdexcept>

template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    // TODO
    deleteTree(root_);
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    // TODO
    (void)key; (void)value;
    return put_InOrder_initialCheck(new Node(key, value));
}

template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    // TODO

    std::optional<V> value;
    pre_OrderTraversal_get(key, root_, value);

    (void)key;
    return value;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    // TODO

    // Preference for root

    bool value = false;
    inOrderTraversal_contains(root_, key, value);
    if (value)
        return true;
    (void)key;
    return false;
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    return size_ == 0;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    // TODO
    return calculateHeight(root_);
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    // TODO
    K maxKey = key;
    bool marker = false;

    // const K& key, Node* d, K& maxKey
    // Traverse through all the nodes
    if (root_ != nullptr) {
        inOrderTraversal_floorKeyComparison(root_, key, maxKey, marker);
        return maxKey;
    }

    (void)key;
    return std::nullopt;
}

template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    // TODO

    std::vector<K> keys;
    keys.reserve(size_);

    postOrderTraversal_keys(root_, keys);
    return keys;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
