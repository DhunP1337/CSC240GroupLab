#ifndef HASHTABLE_H
#define HASHTABLE_H
// HashTable: string keys -> V, separate chaining. Never owns its values.
// Author: Adrian Frimpong
#include <string>

template <class V> class HashTable {
  public:
    HashTable(int capacity = 7);
    // Pre:  capacity > 0.
    // Post: Empty table; size() == 0, getCapacity() == capacity.
    ~HashTable();
    // Post: Buckets and nodes are freed; values are not deleted.
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(const std::string& key, V value);
    // Pre:  Table has been initialized.
    // Post: lookup(key) finds value. Returns true if key was new, false if it replaced one.
    bool lookup(const std::string& key, V& out) const;
    // Pre:  Table has been initialized.
    // Post: If key is present, out = its value and returns true; else false, out unchanged.
    bool remove(const std::string& key);
    // Pre:  Table has been initialized.
    // Post: If key was present it is gone and returns true; else table unchanged, false.
    int size() const;
    // Post: Function value = number of keys stored.
    int getCapacity() const;
    // Post: Function value = number of buckets.
    int bucketOf(const std::string& key) const;
    // Post: Function value = key's bucket, in [0, getCapacity()), same every call.

  private:
    struct Node {
        std::string key;
        V value;
        Node* next;
    };
    Node** buckets;
    int capacity;
    int count;
};

template <class V> HashTable<V>::HashTable(int capacity) {
    this->capacity = capacity;
    count = 0;
    buckets = new Node*[capacity];
    for (int i = 0; i < capacity; i++)
        buckets[i] = nullptr;
}

template <class V> HashTable<V>::~HashTable() {
    for (int i = 0; i < capacity; i++) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
    delete[] buckets;
}

template <class V> bool HashTable<V>::insert(const std::string& key, V value) {
    int index = bucketOf(key);
    for (Node* current = buckets[index]; current != nullptr; current = current->next) {
        if (current->key == key) {
            current->value = value;
            return false;
        }
    }
    buckets[index] = new Node{key, value, buckets[index]};
    count++;
    return true;
}

template <class V> bool HashTable<V>::lookup(const std::string& key, V& out) const {
    for (Node* current = buckets[bucketOf(key)]; current != nullptr; current = current->next) {
        if (current->key == key) {
            out = current->value;
            return true;
        }
    }
    return false;
}

template <class V> bool HashTable<V>::remove(const std::string& key) {
    // link points at whichever pointer leads to current, so head and middle unlink the same way.
    Node** link = &buckets[bucketOf(key)];
    while (*link != nullptr) {
        Node* current = *link;
        if (current->key == key) {
            *link = current->next;
            delete current;
            count--;
            return true;
        }
        link = &current->next;
    }
    return false;
}

template <class V> int HashTable<V>::size() const { return count; }

template <class V> int HashTable<V>::getCapacity() const { return capacity; }

template <class V> int HashTable<V>::bucketOf(const std::string& key) const {
    // Polynomial hash (Lab 13); unsigned so overflow wraps instead of going negative.
    unsigned long hash = 0;
    for (char c : key)
        hash = hash * 33 + static_cast<unsigned char>(c);
    return static_cast<int>(hash % capacity);
}

#endif
