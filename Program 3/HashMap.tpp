// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Gregory Leong
// SDSU ID: 133207552
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) {
    // TODO
    size_ = 0;
    true_size_ = initialBuckets;
    buckets_.reserve(initialBuckets);
    (void)initialBuckets;
}

template <class V>
HashMap<V>::~HashMap() {
    // TODO

    for (auto it = buckets_.begin(); it != buckets_.end(); ++it) {
        if (*it != nullptr) {
            linkedlist_delete(*it);
        }
        delete *it;
    }

}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    // TODO
    // Modulus the first string to get the vector[index]
    bool put = false;
    size_t indice = hashString(key);
    // If it is valid

    Node* temp = new Node(key, value);

    if (buckets_[indice % true_size_] == nullptr) {
        // Case 1
        buckets_[indice % true_size_] = temp;
        rehash(true_size_);
        size_++;
        put = true;
    }
    else if (buckets_[indice % true_size_] != nullptr) {
        // Case 3

        Node* fake = buckets_[indice % true_size_];
        if (fake->key == key) {
            fake->value = value;
            put = false;
        } else {
            temp = end_ofLinkedList(buckets_[indice % true_size_]);
            temp->next = new Node(key, value);
            put = true;
        }
    }


    (void)key; (void)value;
    return put;
}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    // TODO
    // TOFIX
    Node* temp = buckets_[hashString(key) % true_size_];
    if (temp != nullptr) {

        if (temp->key == key) {
            return temp->value;
        }
        while (temp->next != nullptr) {
            if (temp->key == key) {
                return temp->value;
            }
            temp = temp->next;
        }
    }

    (void)key;
    return std::nullopt;
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    // TODO
    bool result = false;
    for (auto it = buckets_.begin(); it != buckets_.end(); ++it) {

        Node* temp = *it;
        result = linkedlist_findNode_withConst(key, *it, temp->value);
        if (result) {
            return result;
        }
    }

    (void)key;
    return result;
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    // TODO
    // Search for the key

    Node* indice_of_key = buckets_[hashString(key) % true_size_];

    if (indice_of_key != nullptr && indice_of_key->key == key) {
        return true;
    }

    (void)key;
    return false;
}

template <class V>
std::size_t HashMap<V>::size() const {
    return size_;
}

template <class V>
bool HashMap<V>::empty() const {
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const {
    return buckets_.size();
}

template <class V>
double HashMap<V>::loadFactor() const {
    // TODO
    double load = 0;
    for (auto it = buckets_.begin(); buckets_.end() != it; ++it) {
        // It still needs to get the length of the linkedlist
        Node* d = *it;
        if (d->next != nullptr) {
            load += linkedlist_len(*it);
        } else {
            load++;
        }
    }
    return load / size_;
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    // TODO
    // I guess we can record the beginning element that has the longest chain
    size_t max = 0;
    for (auto it = buckets_.begin(); buckets_.end() != it; ++it) {
        int temp = linkedlist_len(*it);
        if (temp > max) {
            max = temp;
        }
    }
    // Location is not recorded
    return max;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    // TODO: design your own hash function. Do not call std::hash.
    // Justify your choice in your report.

    // Loop through the string and multiply them
    // Divide them by the length
    // Modulus by the length of the table
    int t = 1;
    if (!s.empty()) {
        for (char it : s) {
            t *= it;
        }
        return t / s.size();
    }

    (void)s;
    return 0;
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    // TODO
    if (loadFactor() > 0.5) {
        true_size_ = 2 * newBucketCount;
        buckets_.reserve(2 * newBucketCount);
    }
    // Copy all the elements in the previous
    (void)newBucketCount;
}
