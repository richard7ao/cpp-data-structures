#ifndef TREEMAP_H
#define TREEMAP_H

#include "tree.h"
template<typename Key, typename Value>
class KeyValuePair {
    
public:
    
    const Key k;
    Value v;
    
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
    
    KeyValuePair<Key,Value> *find(const Key & k){
        return &(tree.find(KeyValuePair<Key,Value>(k))->data);
    }
    
    
    
};



#endif
