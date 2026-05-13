#ifndef NODE_ENTRY_H
#define NODE_ENTRY_H

#include<string>

typedef struct NodeEntry{
	 std::string key;
	 std::string val;
	 struct NodeEntry* next;
	
	NodeEntry(std::string k,std::string v): key(k),val(v),next(nullptr){}
	
} NodeEntry;

#endif
