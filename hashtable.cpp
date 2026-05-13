#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include "hashtable.h"
#include "NodeEntry.h"
using namespace std;

hashTable::hashTable() {
    this->size = 0;
    this->used = 0;
}

hashTable::hashTable(int size){
    this->size =size;
    this->used = 0;
    table.resize(size);
    for(int i=0;i<size ;i++){
        table[i]=nullptr;
    }
}

hashTable::~hashTable(){
    for(int i=0;i<size;i++){
        NodeEntry* entry = table[i];
        while (entry != nullptr) {
            NodeEntry* temp = entry;
            entry = entry->next;
            delete temp;
        }
    }
}
// MurmurHash3 32-bit implementation
uint32_t murmur3_32(const void* key, int len, uint32_t seed) {
    const uint8_t* data = (const uint8_t*) key;
    const int nblocks = len / 4;
    uint32_t h1 = seed;
    const uint32_t c1 = 0xcc9e2d51;
    const uint32_t c2 = 0x1b873593;
    
    // Body - process 4-byte blocks
    const uint32_t* blocks = (const uint32_t*)(data + nblocks*4);
    for(int i = -nblocks; i; i++) {
        uint32_t k1 = blocks[i];
        k1 *= c1;
        k1 = (k1 << 15) | (k1 >> 17);
        k1 *= c2;
        h1 ^= k1;
        h1 = (h1 << 13) | (h1 >> 19);
        h1 = h1*5 + 0xe6546b64;
    }
    
    // Tail - process remaining bytes
    const uint8_t* tail = (const uint8_t*)(data + nblocks*4);
    uint32_t k1 = 0;
    
    switch(len & 3) {
        case 3: k1 ^= tail[2] << 16;
        case 2: k1 ^= tail[1] << 8;
        case 1: k1 ^= tail[0];
                k1 *= c1; 
                k1 = (k1 << 15) | (k1 >> 17); 
                k1 *= c2; 
                h1 ^= k1;
    };
    
    // Finalization
    h1 ^= len;
    
    // fmix32
    h1 ^= h1 >> 16;
    h1 *= 0x85ebca6b;
    h1 ^= h1 >> 13;
    h1 *= 0xc2b2ae35;
    h1 ^= h1 >> 16;
    
    return h1;
}

int hashTable::hash_func(string key){
    // MurmurHash3 32-bit function
    uint32_t hash = murmur3_32(key.c_str(), key.size(), 0);
    return (int)(hash % size);
}

string hashTable:: get(string key){
    int index=hash_func(key);
    NodeEntry* entry=table[index];
    while(entry!=nullptr){
        if(entry->key==key){
            return entry->val;
        }
        entry=entry->next;
    }
    throw runtime_error("Key not found");

}

string hashTable:: insert(string key,string val){
    int index=hash_func(key);
    NodeEntry* entry=table[index];
    while(entry!=nullptr){
        if(entry->key==key){
            string old_val=entry->val;
            entry->val=val;
            return old_val;
        }
        entry=entry->next;
    }
    NodeEntry* newNode=new NodeEntry(key,val);
    newNode->next=table[index];
    table[index]=newNode;
    used++;
    return "";
}

string hashTable:: remove(string key){
    int index=hash_func(key);
    NodeEntry* entry=table[index];
    NodeEntry* prev=nullptr;
    while(entry!=nullptr){
        if(entry->key==key){
            if(prev==nullptr){
                table[index]=entry->next;
            }
            else{
                prev->next=entry->next;
            }
            string val=entry->val;
            delete entry;
            used--;
            return val;
        }
        prev=entry;
        entry=entry->next;
    }
    throw runtime_error("Key not found");
}


