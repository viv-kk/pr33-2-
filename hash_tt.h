#ifndef HASHMAPIMPL_H
#define HASHMAPIMPL_H

#include "hash_t.h"
#include <iostream>

using namespace std;

template<typename K, typename V>
HashNode<K, V>::HashNode(const K& k, const V& v) 
    : key(k), value(v), next(nullptr) {}

template<typename K, typename V>
size_t HashMapT<K, V>::hash(const K& key) const {
    size_t hash_val = 5381;
    for (char c : key) {
        hash_val = ((hash_val << 5) + hash_val) + c;
    }
    return hash_val % capacity;
}

template<typename K, typename V>
void HashMapT<K, V>::rehash() {
    size_t oldCapacity = capacity;
    capacity *= 2;
    
    HashNode<K, V>** newTable = new HashNode<K, V>*[capacity];
    for (size_t i = 0; i < capacity; ++i) {
        newTable[i] = nullptr;
    }

    for (size_t i = 0; i < oldCapacity; ++i) {
        HashNode<K, V>* node = table[i];
        while (node != nullptr) {
            HashNode<K, V>* next = node->next;
            size_t index = hash(node->key);
            node->next = newTable[index];
            newTable[index] = node;
            node = next;
        }
    }
    
    delete[] table;
    table = newTable;
}

template<typename K, typename V>
HashMapT<K, V>::HashMapT(size_t initialCapacity, double lf) 
    : capacity(initialCapacity), sizeCount(0), loadFactor(lf) {
    table = new HashNode<K, V>*[capacity];
    for (size_t i = 0; i < capacity; ++i) {
        table[i] = nullptr;
    }
}

template<typename K, typename V>
HashMapT<K, V>::~HashMapT() {
    clear();
    delete[] table;
}

template<typename K, typename V>
void HashMapT<K, V>::put(const K& key, const V& value) {
    if (static_cast<double>(sizeCount) / capacity >= loadFactor) {
        rehash();
    }

    size_t index = hash(key);
    HashNode<K, V>* node = table[index];
    HashNode<K, V>* prev = nullptr;

    while (node != nullptr) {
        if (node->key == key) {
            node->value = value;
            return;
        }
        prev = node;
        node = node->next;
    }

    HashNode<K, V>* newNode = new HashNode<K, V>(key, value);
    if (prev == nullptr) {
        table[index] = newNode;
    } else {
        prev->next = newNode;
    }
    ++sizeCount;
}

template<typename K, typename V>
bool HashMapT<K, V>::get(const K& key, V& value) const {
    size_t index = hash(key);
    HashNode<K, V>* node = table[index];
    while (node != nullptr) {
        if (node->key == key) {
            value = node->value;
            return true;
        }
        node = node->next;
    }
    return false;
}

template<typename K, typename V>
bool HashMapT<K, V>::remove(const K& key) {
    size_t index = hash(key);
    HashNode<K, V>* node = table[index];
    HashNode<K, V>* prev = nullptr;

    while (node != nullptr) {
        if (node->key == key) {
            if (prev == nullptr) {
                table[index] = node->next;
            } else {
                prev->next = node->next;
            }
            delete node;
            --sizeCount;
            return true;
        }
        prev = node;
        node = node->next;
    }
    return false;
}

template<typename K, typename V>
bool HashMapT<K, V>::contains(const K& key) const {
    V dummy;
    return get(key, dummy);
}

template<typename K, typename V>
void HashMapT<K, V>::clear() {
    for (size_t i = 0; i < capacity; ++i) {
        HashNode<K, V>* node = table[i];
        while (node != nullptr) {
            HashNode<K, V>* next = node->next;
            delete node;
            node = next;
        }
        table[i] = nullptr;
    }
    sizeCount = 0;
}

template<typename K, typename V>
size_t HashMapT<K, V>::size() const {
    return sizeCount;
}

// Реализация итератора
template<typename K, typename V>
HashMapT<K, V>::Iterator::Iterator(HashMapT<K, V>* m, size_t b, HashNode<K, V>* n)
    : map(m), bucket(b), node(n) {}

template<typename K, typename V>
bool HashMapT<K, V>::Iterator::operator!=(const Iterator& other) const {
    return node != other.node;
}

template<typename K, typename V>
typename HashMapT<K, V>::Iterator& HashMapT<K, V>::Iterator::operator++() {
    if (node) {
        node = node->next;
    }
    
    while (!node && bucket < map->capacity - 1) {
        bucket++;
        node = map->table[bucket];
    }
    
    return *this;
}

template<typename K, typename V>
std::pair<K, V> HashMapT<K, V>::Iterator::operator*() const {
    return std::make_pair(node->key, node->value);
}

template<typename K, typename V>
typename HashMapT<K, V>::Iterator HashMapT<K, V>::begin() {
    for (size_t i = 0; i < capacity; ++i) {
        if (table[i] != nullptr) {
            return Iterator(this, i, table[i]);
        }
    }
    return end();
}

template<typename K, typename V>
typename HashMapT<K, V>::Iterator HashMapT<K, V>::end() {
    return Iterator(this, capacity, nullptr);
}

// Константный итератор
template<typename K, typename V>
HashMapT<K, V>::ConstIterator::ConstIterator(const HashMapT<K, V>* m, size_t b, const HashNode<K, V>* n)
    : map(m), bucket(b), node(n) {}

template<typename K, typename V>
bool HashMapT<K, V>::ConstIterator::operator!=(const ConstIterator& other) const {
    return node != other.node;
}

template<typename K, typename V>
typename HashMapT<K, V>::ConstIterator& HashMapT<K, V>::ConstIterator::operator++() {
    if (node) {
        node = node->next;
    }
    
    while (!node && bucket < map->capacity - 1) {
        bucket++;
        node = map->table[bucket];
    }
    
    return *this;
}

template<typename K, typename V>
std::pair<K, V> HashMapT<K, V>::ConstIterator::operator*() const {
    return std::make_pair(node->key, node->value);
}

// Константные версии begin() и end()
template<typename K, typename V>
typename HashMapT<K, V>::ConstIterator HashMapT<K, V>::begin() const {
    for (size_t i = 0; i < capacity; ++i) {
        if (table[i] != nullptr) {
            return ConstIterator(this, i, table[i]);
        }
    }
    return end();
}

template<typename K, typename V>
typename HashMapT<K, V>::ConstIterator HashMapT<K, V>::end() const {
    return ConstIterator(this, capacity, nullptr);
}

#endif