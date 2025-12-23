#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>
#include <stdexcept>

template <typename K, typename V>
class HashTable {
private:
    static const int TABLE_SIZE = 1009;
    
    struct Entry {
        K key;
        V value;
        bool occupied;
        Entry() : occupied(false) {}
    };
    
    Entry* table;
    int size;
    
    int hash(const std::string& key) const {
        int hashValue = 0;
        for (char c : key) {
            hashValue = (hashValue * 31 + c) % TABLE_SIZE;
        }
        return (hashValue + TABLE_SIZE) % TABLE_SIZE;
    }
    
public:
    HashTable() : size(0) {
        table = new Entry[TABLE_SIZE];
    }
    
    ~HashTable() {
        delete[] table;
    }
    
    void insert(const K& key, const V& value) {
        int index = hash(key);
        while (table[index].occupied) {
            index = (index + 1) % TABLE_SIZE;
        }
        table[index].key = key;
        table[index].value = value;
        table[index].occupied = true;
        size++;
    }
    
    V get(const K& key) {
        int index = hash(key);
        while (table[index].occupied) {
            if (table[index].key == key) {
                return table[index].value;
            }
            index = (index + 1) % TABLE_SIZE;
        }
        throw std::runtime_error("Key not found");
    }
    
    bool contains(const K& key) {
        int index = hash(key);
        while (table[index].occupied) {
            if (table[index].key == key) {
                return true;
            }
            index = (index + 1) % TABLE_SIZE;
        }
        return false;
    }
    
    void remove(const K& key) {
        int index = hash(key);
        while (table[index].occupied) {
            if (table[index].key == key) {
                table[index].occupied = false;
                size--;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
        }
    }
    
    int getSize() const {
        return size;
    }
};

#endif
