#ifndef SUDOKU_H
#define SUDOKU_H

#include "Searchable.h"
#include <set>

using namespace std;

// TODO: Your Sudoku class goes here:
class Sudoku{
public:
    int size;
    vector<vector<set<int>>> board;

    Sudoku(int size): size(size){
        for (int i = 0; i < size; ++i) {
            vector<set<int>> setVector;
            for (int j = 0; j < size; ++j) {
                set<int> intSet;
                for (int z = 1; z <= size; ++z) {
                    intSet.insert(z);
                }
                setVector.push_back(intSet);
            }
            board.push_back(setVector);
        }
    }

    const int getSquare(const int row, const int column) const {
        if (board.at(row).at(column).size() == 1) {
            return *board.at(row).at(column).begin();
        }
        return -1;
    }

};





#endif
