#ifndef SUDOKU_H
#define SUDOKU_H

#include "Searchable.h"
#include<set>
#include<math.h>
#include<map>
#include<iostream>
//#include "SudokuSquare.h"
using namespace std;

// TODO: Your Sudoku class goes here:
class Sudoku : public Searchable{
private:
int size;
    vector<vector<set<int>>> board;
    long int changes;
    set<tuple<int,int>> correct;
public:
    Sudoku(int size): size(size){
        for(int x= 0; x< size; x++){
            vector<set<int>> setVector;
            for(int y= 0; y< size; y++){
                set<int> intSet;
                for(int element= 1; element<= size; element++){
                    intSet.insert(element);
                }
                setVector.push_back(intSet);
            }
            board.push_back(setVector);
        }
    }

    const int getSquare(const int row,const int col) const{
        if(board[row][col].size()== 1){
            return *board[row][col].begin();
        }
        return -1;
    }


        bool isSolution() const{
        for(int x= 0; x< size; x++){
            for(int y= 0; y< size; y++){
                if(board[x][y].size() != 1){
                    return false;
                }
            }
        }
        return true;
    }

    int solutionsLeft(){
        int count=0;
        for(int x= 0; x< size; x++){
            for(int y= 0; y< size; y++){
                if(board[x][y].size() != 1){
                    count+=1;
                }
            }
        }
        return count;

    }

    void write(ostream & o) const{
        for(int y= 0; y< size; y++){
            for(int x= 0; x< size; x++){
                if(board[x][y].size()== 1){
                    o<< *board[x][y].begin();
                    }
                else{
                    o<< " ";
                    }
            }
            o<< "\n";
        }
    }
   

    vector<unique_ptr<Searchable>> successors()const{
		vector<unique_ptr<Searchable>> successors;
		int x;
        int y;
        int minSize;
		for(int row= 0; row< size; row++){
            for(int col= 0; col< size; col++){
                if(board[row][col].size() != 1 &&board[row][col].size()< minSize){
                    minSize= board[row][col].size();
                    x= row;
                    y= col;
                }
            }
        }
        set<int>::iterator itr;
        for(itr= board[x][y].begin(); itr != board[x][y].end(); itr++){
            Sudoku *tempS= new Sudoku(*this);
            if(tempS->setSquare(x,y,*itr)){
                successors.push_back(unique_ptr<Searchable>(tempS));
            }
            
        }
        if(successors.size()== 1 && !successors.front()->isSolution()){
            unique_ptr<Searchable> temp(move(successors.front()));
            successors.pop_back();
            successors= temp->successors();
        }
        return successors;
	}
    int heuristicValue() const {
        int heuristicValue = 0;
        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                if (board.at(row).at(col).size() != 1)
                    heuristicValue += board.at(row).at(col).size();
            }
        }
        return heuristicValue;
    }


    void deleteRowVal(const int row,const int value){
        for(int y= 0; y< size; y++){
            if(board[row][y].erase(value)){
                changes +=1;}
        }
    }

    void deleteValCol(const int column,const int value){
        for(int x= 0; x< size; x++){
            if(board[x][column].erase(value)){
                changes +=1;}
        }
    }

    void deleteValBox(int row, int col, int value){
        for(int x= sqrt(size)*row; x< sqrt(size)*(row + 1); x++){
            for(int y= sqrt(size)*col; y< sqrt(size)*(col + 1); y++){
                if(board[x][y].erase(value)){
                    changes +=1;}
            }
        }
    }


     const bool setSquare(const int row,const int column,const int value){
        board[row][column].clear();
        deleteValAll(row,column,value);
        correct.insert({row,column});
        board[row][column].insert(value);
        changes= 1;
        
        while(changes != 0){
            changes= 0;
            if(!loop()){
                return false;
            }
            else{
                if(correct.size() ==(size*size)){
                return true;
            }
            deleteDup();
            }
            

            
        }
        return true;
    }
    void deleteValAll(int x,int y,int value){
        deleteRowVal(x,value);
        deleteValCol(y,value);
        deleteValBox(x/sqrt(size),y/sqrt(size),value);
    }

    const bool loop(){
        for(int y= 0; y< size; y++){
            for(int x= 0; x< size; x++){
                if(board[x][y].size()== 1){
                    if(correct.find({x,y})== correct.end()){
                        correct.insert({x,y});
                        int value= *board[x][y].begin();
                        deleteValAll(x,y,value);
                        board[x][y].insert(value);
                    }
                }
                else if(board[x][y].size()== 0 || board[x][y].size()>size){//Range changing
                    return false;
                }
                
            }
        }
        return true;
    }

    const void deleteDup(){
        //deletes dups in rows
        for(int x= 0; x< size; x++){
            map<set<int>,int> hashmap;
            for(int y= 0; y< size; y++){
                if(board[x][y].size()== 2){
                    set<int> pairs= board[x][y];
                    if(hashmap.find(pairs) != hashmap.end()){
                        int posy= hashmap.find(pairs)->second;
                        if(board[x][y]== board[x][posy]){
                            for(int i : pairs){
                                deleteRowVal(x,i);
                                board[x][y].insert(i);
                                board[x][posy].insert(i);
                                changes -= 2;//To balance the changes int if it gets to large theres an over flow error
                            }
                            
                        }
                    }
                    else{
                        hashmap.insert({pairs,y});
                    }
                }
            }
        }
        //deletes dups in columns
        for(int y= 0; y< size; y++){
            map<set<int>,int> hashmap;
            for(int x= 0; x< size; x++){
                if(board[x][y].size()== 2){
                    set<int> pairs= board[x][y];
                    if(hashmap.find(pairs) != hashmap.end()){
                        int posx= hashmap.find(pairs)->second;
                        if(board[x][y]== board[posx][y]){
                            for(int i : pairs){
                                deleteValCol(y,i);
                                board[x][y].insert(i);
                                board[posx][y].insert(i);
                                changes -= 2;//To balance the changes int if it gets to large theres an over flow error
                            }
                            
                        }
                    }
                    else{
                        hashmap.insert({pairs,x});
                    }
                }
            }
        }
        //deletes dups in boxes
         for(int row= 0; row< sqrt(size); row++){
            for(int col= 0; col< sqrt(size); col++){
                map<set<int>,pair<int,int>> hashmap;
                for(int x= sqrt(size) * row; x< sqrt(size) *(row + 1) ; x++){
                    for(int y= sqrt(size) * col; y< sqrt(size) *(col + 1) ; y++){
                        if(board[x][y].size()== 2){
                            set<int> pairs= board[x][y];
                            if(hashmap.find(pairs) != hashmap.end()){
                                int posx= hashmap.find(pairs)->second.first;
                                int posy= hashmap.find(pairs)->second.second;
                                if(board[x][y]== board[posx][posy]){
                                    for(int i : pairs){
                                        deleteValBox(row,col,i);
                                        board[x][y].insert(i);
                                        board[posx][posy].insert(i);
                                        changes -= 2;//To balance the changes int if it gets to large theres an over flow error
                                    }
                                }
                            }
                            else{
                                hashmap.insert({pairs,pair<int,int>(x,y)});
                            }
                        }
                    }
                }
            }
        }
    }

    

    





};





#endif
