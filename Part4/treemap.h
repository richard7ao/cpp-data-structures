#ifndef TREEMAP_H
#define TREEMAP_H

#include "tree.h"
//Last commit
template<typename Key, typename Value>
class KeyValuePair {
    
public:
    
    const Key k;
    Value v;
    
    // TODO your code for KeyValuePair goes here
    KeyValuePair(): k(){}

    KeyValuePair(Key k): k(k){}

    KeyValuePair(const Key k, Value v): k(k), v(v){}

    KeyValuePair<Key, Value> operator=(const KeyValuePair<Key, Value> &kv){
        return new KeyValuePair(kv.k,kv.v);
    }

    bool operator<(const KeyValuePair &kv){
        return (k)<(kv.k);
    }
    
    
    
};



template<typename Key, typename Value>
ostream & operator<< (ostream & o, const KeyValuePair<Key,Value> & kv){
    o << kv.k << "," << kv.v;
    return o;
}



template<typename Key, typename Value>
class TreeMap {
  
private:
    BinarySearchTree<KeyValuePair<Key,Value> > tree;
    
public:
    
    KeyValuePair<Key,Value> * insert(const Key & k, const Value & v) {
        return &(tree.insert(KeyValuePair<Key,Value>(k,v))->data);
    }
    
    void write(ostream & o) const {
        tree.write(o);
    }
    
    // TODO your code for TreeMap goes here:
    KeyValuePair<Key,Value> *find(const Key & k){
        return &(tree.find(KeyValuePair<Key,Value>(k))->data);
    }
    
    
    
};


// do not edit below this line

#endif
