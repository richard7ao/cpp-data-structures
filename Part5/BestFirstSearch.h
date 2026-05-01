#ifndef BEST_FIRST_SEARCH_H
#define BEST_FIRST_SEARCH_H

#include "Searchable.h"
#include <memory>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;
using std::unique_ptr;
//Last commit
class priority{
public:
    bool operator()(const unique_ptr<Searchable> & first, const unique_ptr<Searchable> & second){
        return first && first->heuristicValue() > second->heuristicValue();
    }
};

class BestFirstSearch {


protected:

    /// Make sure you increment this every time you 'expand' a node, by getting it successors and putting them on the queue        
    int nodes = 0;
    priority_queue<unique_ptr<Searchable>, vector<unique_ptr<Searchable>>, priority> priorityQueue;

    
    
public:

    BestFirstSearch(std::unique_ptr<Searchable> && startFrom) {
        // TODO Put startFrom onto the queue:
        priorityQueue.push(move(startFrom));
        
    }
    
    int getNodesExpanded() const {
        return nodes;
    }
    
    Searchable * solve() {
        // TODO Implement search, returning a pointer to the solution (if one is found)
        while (priorityQueue.size()!=0) {
            if (priorityQueue.top()->isSolution()){
                return priorityQueue.top().get();
            }
            else{
                vector<unique_ptr<Searchable>> successors = priorityQueue.top()->successors();
                priorityQueue.pop();
                for (int i = 0; i < successors.size(); ++i) {
                    priorityQueue.push(move(successors[i]));
                }
                ++nodes;
            }
        }
        return nullptr;
    }
};


// Do not edit below this line

#endif
