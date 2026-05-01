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
class Sudoku {
private:
public:
    int size;
    vector<vector<set<int>>> board;

    Sudoku(int size): size(size){
        for (int x = 0; x < size; ++x) {
            vector<set<int>> setVector;
            for (int y = 0; y < size; ++y) {
                set<int> intSet;
                for (int z = 1; z <= size; ++z) {
                    intSet.insert(z);
                }
                setVector.push_back(intSet);
            }
            board.push_back(setVector);
        }
    }

    const int getSquare(const int row, const int col) const {
        if (board[row][col].size() == 1) {
            return *board[row][col].begin();
        }
        return -1;
    }

    const int removeValueFomRow(const int row, const int value) {
		int deleted = 0;
		for (int x = 0; x < size; ++x) {
			if (board[row][x].erase(value) == 1)
				deleted++;
		}
		return deleted;
	}

	const int removeValueFomColumn(int column,  int value) {
		int deleted = 0;
		for (int x = 0; x < size; ++x) {
			if (board[x][column].erase(value) == 1)
				deleted++;
		}
		return deleted;
	}

	const int removeValueFomBox( int boxRow,  int boxCol,  int value) {
		int deleted = 0;
		for (double x = sqrt(size) * boxRow; x < sqrt(size) * (boxRow + 1); ++x) {
			for (double y = sqrt(size) * boxCol; y < sqrt(size) * (boxCol + 1); ++y) {
				if (board[(int)x][(int)y].erase(value) == 1)
					deleted++;
			}
		}
		return deleted;
	}

    const bool setSquare(const int row, const int col, const int value){
        board[row][col].clear();
        board[row][col].insert(value);
        int count=0;//so it doesnt go on infinitely
        while (count!=100){
            loop();
            count++;
        }
        return true;
    }

    bool loop(){
        for (int x = 0; x < size; ++x) {
			for (int y = 0; y < size; ++y) {
                int val = *board[x][y].begin();
                if (board[x][y].size() == 1) {
                    removeValueFomRow(x, val);
					removeValueFomColumn(y, val);
				    removeValueFomBox((int)(x / sqrt(size)), (int)(y / sqrt(size)), val);
                    board[x][y].insert(val);
                    }
                }
            }
            return true;
        }

        bool isSolution() const {
        for (int x = 0; x < size; ++x) {
            for (int y = 0; y < size; ++y) {
                if (board[x][y].size() != 1) {
                    return false;
                }
            }
        }
        return true;
    }

    void write(ostream & o) const {
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                if (board[x][y].size() == 1){
                    o << *board[x][y].begin();
                    }
                else{
                    o << " ";
                    }
            }
            o << "\n";
        }
    }

    int heuristicValue() const {
        int heuristicValue = 0;
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                if (board[x][y].size() > 1)
                    heuristicValue += board[x][y].size();
            }
        }
        return heuristicValue;
    }

    void successors(){
        return ;
    }

};





#endif
