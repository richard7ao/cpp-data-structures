#ifndef BREADTH_FIRST_SEARCH_H
#define BREADTH_FIRST_SEARCH_H

#include "Searchable.h"

#include <memory>
using std::unique_ptr;

#include <deque>
using std::deque;
class BreadthFirstSearch {

protected:

    deque<unique_ptr<Searchable> > Q;
     
    int nodes = 0;
public:

    BreadthFirstSearch(std::unique_ptr<Searchable> && startFrom) {
        Q.push_back(std::move(startFrom));
    }

    int getNodesExpanded() const {
        return nodes;
    }

    Searchable * solve() {
        
        while (!Q.empty()) {
            
            if (Q.front()->isSolution()) {
                return Q.front().get();
            }
                  
            ++nodes;
            unique_ptr<Searchable> current(std::move(Q.front()));
            
           
            Q.pop_front();
           
            vector<unique_ptr<Searchable>> successors = current->successors();
            
            for (auto & successor : successors) {
                Q.push_back(std::move(successor));
            }
        }
        return nullptr;
    }
};

#endif
