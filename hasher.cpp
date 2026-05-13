#include<iostream>
#include<string>
#include<vector>
#include<cstdint>
#include "hasher.h"
#include "hashtable.h"
#include "NodeEntry.h"
using namespace std;

Hasher::Hasher(int initialSize) {
    table[0] = hashTable(initialSize);
    table[1] = hashTable(initialSize * 2);
    rehashIndex = -1;
    currentHashTable = &table[0];
    isRehashing = false;
    loadFactor = 0.75;
    rehashStepPerQuery = 10;
}

Hasher:: ~Hasher(){

}

string Hasher::  get(string key){
   if(isRehashing) rehashProgressively();
   
   try {
       return currentHashTable->get(key);
   } catch (...) {
       // If not found in current table, check the old table during rehashing
       if(isRehashing) {
           hashTable* oldTable = (currentHashTable == &table[0]) ? &table[1] : &table[0];
           return oldTable->get(key);
       }
       throw;
   }
}
     

string Hasher:: insert(string key,string val){
    if(isRehashing) rehashProgressively();
    if(shouldRehash()){
        startRehash();
    }

    return currentHashTable->insert(key,val);
}

string Hasher:: remove(string key){
    if(isRehashing) rehashProgressively();
  
    if(isRehashing)
    {
        hashTable * oldTable = (currentHashTable == &table[0]) ? &table[1] : &table[0];
        try {
            return currentHashTable->remove(key);
        } catch (...) {
            return oldTable->remove(key);
        }
    }

    return currentHashTable->remove(key);
}

bool Hasher:: shouldRehash(){
    return (float)currentHashTable->used / currentHashTable->size > loadFactor;
}

void Hasher:: startRehash(){
    isRehashing=true;
    rehashIndex=0;
    currentHashTable = (currentHashTable == &table[0]) ? &table[1] : &table[0];

}

void Hasher:: rehashProgressively(){
    if(!isRehashing) return;
    for(int i=0;i<rehashStepPerQuery;i++){
        rehashStep();
    }

    hashTable* oldTable = (currentHashTable == &table[0]) ? &table[1] : &table[0];
     if(rehashIndex>=oldTable->size){
        finishRehash();
    }
}

void Hasher:: rehashStep(){
    if(!isRehashing) return;
    hashTable* oldTable = (currentHashTable == &table[0]) ? &table[1] : &table[0];
    NodeEntry* entry = oldTable->table[rehashIndex];
    while(entry!=nullptr){
        currentHashTable->insert(entry->key,entry->val);
        entry=entry->next;
    }
    rehashIndex++;
    if(rehashIndex>=oldTable->size){
        finishRehash();
    }
}

void Hasher:: finishRehash(){
    isRehashing=false;
    rehashIndex=-1;
    hashTable* oldTable = (currentHashTable == &table[0]) ? &table[1] : &table[0];
    *oldTable=hashTable(2*currentHashTable->size ); // Clear old table
}



