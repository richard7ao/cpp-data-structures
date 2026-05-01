#ifndef SUDOKU_H
#define SUDOKU_H

#include "Searchable.h"
#include <set>
#include <math.h>
#include <map>
#include <iostream>
#include <algorithm>
#include<utility>


using namespace std;

// TODO: Your Sudoku class goes here:
class Sudoku{
private:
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

    const int removeValueFomRow(const int row, const int value) {
		int deleted = 0;
		for (int i = 0; i < size; ++i) {
			if (board.at(row).at(i).erase(value) == 1)
				deleted++;
		}
		return deleted;
	}

	const int removeValueFomColumn(int column,  int value) {
		int deleted = 0;
		for (int i = 0; i < size; ++i) {
			if (board.at(i).at(column).erase(value) == 1)
				deleted++;
		}
		return deleted;
	}

	const int removeValueFomBox( int boxRow,  int boxCol,  int value) {
		int deleted = 0;
		for (double i = sqrt(size) * boxRow; i < sqrt(size) * (boxRow + 1); ++i) {
			for (double j = sqrt(size) * boxCol; j < sqrt(size) * (boxCol + 1); ++j) {
				if (board.at((int)i).at((int)j).erase(value) == 1)
					deleted++;
			}
		}
		return deleted;
	}

    const bool setSquare(const int row, const int column, const int value){
        board.at(row).at(column).clear();
        board.at(row).at(column).insert(value);
        int count=0;
        while (count!=100){
            loop();
            count++;
        }
        return true;
    }

    bool loop(){
        for (int i = 0; i < size; ++i) {
			for (int j = 0; j < size; ++j) {
                int val = *board.at(i).at(j).begin();
                if (board.at(i).at(j).size() == 1) {
                    removeValueFomRow(i, val);
					removeValueFomColumn(j, val);
				    removeValueFomBox((int)(i / sqrt(size)), (int)(j / sqrt(size)), val);
                    board.at(i).at(j).insert(val);
                    }
                if(board.at(i).at(j).size() == 0){
                    return false;
                    }
                }
            }
            return true;
        }

};





#endif
