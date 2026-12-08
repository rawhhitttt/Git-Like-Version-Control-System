#pragma once

#include <vector>
#include <functional>

using namespace std;

template<typename K, typename V>
struct HashNode{
    K key;
    V value;
    HashNode* next;

    HashNode(const K& k, const V& v){
        key = k;
        value = v;
        next = nullptr;
    }
};

template<typename K, typename V>
class HashMap{
private:
    vector<HashNode<K, V>*> buckets;
    int bucketCount;
    int currentSize;

    int hashFunction(const K& key) const {
        return hash<K>{}(key) % bucketCount;
    }

public:
    HashMap(int size = 10){
        bucketCount = size;
        currentSize = 0;
        buckets.resize(bucketCount, nullptr);
    }

    ~HashMap(){
        for(int i = 0; i < bucketCount; i++){
            HashNode<K, V>* current = buckets[i];

            while(current){
                HashNode<K, V>* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insert(const K& key, const V& value){
        int index = hashFunction(key);

        HashNode<K, V>* current = buckets[index];

        while(current){
            if(current->key == key){
                current->value = value;
                return;
            }
            current = current->next;
        }

        HashNode<K, V>* newNode = new HashNode<K, V>(key, value);

        newNode->next = buckets[index];
        buckets[index] = newNode;

        currentSize++;

        if(loadFactor() > 0.75) rehash();
        
    }

    bool contains(const K& key) const{
        int index = hashFunction(key);

        HashNode<K, V>* current = buckets[index];

        while(current){
            if(current->key == key) return true;
            current = current->next;
        }
        return false;
    }

    V* get(const K& key){
        int index = hashFunction(key);
        HashNode<K, V>* current = buckets[index];

        while(current){
            if(current->key == key) return &current->value;
            current = current->next;
        }

        return nullptr;
    }

    int size() const {
        return currentSize;
    }
    
    void remove(const K& key){
        int index = hashFunction(key);

        HashNode<K, V>* current = buckets[index];
        HashNode<K, V>* prev = nullptr;

        while(current){
            if(current->key == key)
            {
                if(prev) prev->next = current->next;
               
                else buckets[index] = current->next;
            
                delete current;
                currentSize--;

                return;
            }

            prev = current;
            current = current->next;
        }
    }
    float loadFactor() const{
        return (float)currentSize / bucketCount;
    }
    bool empty() const{
        return currentSize == 0;
    }

    void rehash(){
        vector<HashNode<K, V>*> oldBuckets = buckets;
        int oldBucketCount = bucketCount;

        bucketCount *= 2;

        buckets.clear();
        buckets.resize(bucketCount, nullptr);

        currentSize = 0;

        for(int i = 0; i < oldBucketCount; i++){
            HashNode<K, V>* current = oldBuckets[i];

            while(current){
                insert(current->key, current->value);
                HashNode<K, V>* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
    int getBucketCount() const
    {
        return bucketCount;
    }
};