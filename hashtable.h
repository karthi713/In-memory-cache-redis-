#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include<vector>
#include<string>
#include "NodeEntry.h"

using namespace std;
class hashTable {
public:
	vector<NodeEntry*> table;
	int size;
	int used;
	

	hashTable();
	hashTable(int size);
	~hashTable();
	string get( string key);
	string insert(string key,string val);
	string remove(string key);
	int hash_func(string key);
	

} ;


#endif
