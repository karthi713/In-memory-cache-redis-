#ifndef HASHER_H
#define HASHER_H
#include "hashtable.h"

class Hasher {
private :
    hashTable table[2];
    int rehashIndex;
    hashTable* currentHashTable;
    bool isRehashing;
    float loadFactor;
    int rehashStepPerQuery;

public:
    Hasher(int initialSize);
    ~Hasher();
    string get(string key);
    string insert(string key,string val);
    string remove(string key);	
    void startRehash();
    void rehashProgressively();
    void rehashStep();
    bool shouldRehash();
    void finishRehash();


};


#endif
