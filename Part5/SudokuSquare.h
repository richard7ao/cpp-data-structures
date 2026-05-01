#ifndef SUDOKUSQUARE_H
#define SUDOKUSQUARE_H

// Do not add any #include statements to this file
//Last commit
class SudokuSquareSet{

    // TODO: write your code here
    unsigned int bitSet;
    int setSize;

public:
    SudokuSquareSet(): setSize(0){}

    int size() const{
        return setSize;
    }

    bool empty(){
        if(setSize > 0){
            return false;
        }
        else{
            return true;
        }
    }

    void clear(){
        for(int i = 0; i < setSize; i++){
            erase(i);
        }
        setSize = 0;
    }

    bool operator==(SudokuSquareSet &other){
        if(other.size() == setSize){
            for(int i = 0; i < setSize; i++){
                if((bitSet &(1 << i)) !=(other.bitSet &(1 << i))){
                    return false;
                    }
            }
            return true;
        }
        else{
            return false;
        }
    }

    bool operator!=(SudokuSquareSet &other){
        if(other.size() == setSize){
            for(int i = 0; i < setSize; i++){
                if((bitSet &(1 << i)) !=(other.bitSet &(1 << i))){
                    return true;
                    }
            }
            return false;
        }
        else{
            return true;
        }
    }

    void erase(int value){
        bitSet &= ~(1U <<(value - 1));
        --setSize;
    }

    class iterator{
    private:
        int index;
        int useLastBit;
        SudokuSquareSet& squareSet;

    public:

        iterator(SudokuSquareSet &bitSet, bool start): squareSet(bitSet){
            if(start){
                index = 0;
                useLastBit = 0;
                return;
            }

            index = squareSet.size();
            
        }

        int getIndex() const{
            return index;
        }

        int operator*(){
            while(1){
                if(squareSet.bitSet &(1 << useLastBit)){
                    return ++useLastBit;
                }
                useLastBit++;
            }
        }

        int operator++(){
            return ++index;
        }

        bool operator!=(const iterator &other){
            return index != other.index;
        }

        bool operator==(const iterator &other){
            return index == other.index;
        }
    };
    

    iterator insert(int value){
        iterator itr = find(value);
        bitSet |= 1U <<(value - 1);
        ++setSize;
        return itr;
    }


    iterator begin(){
        return iterator(*this, true);
    }

    iterator end(){
        return iterator(*this, false);
    }

    iterator find(int num){
        iterator itr = begin();
        while(itr != end()){
            if(itr.getIndex() != num){
                ++itr;
            }
            else{
                return itr;
            }
            
        }
        return itr;
    }
};


// Do not write any code below this line
static_assert(sizeof(SudokuSquareSet) == sizeof(unsigned int) + sizeof(int), "The SudokuSquareSet class needs to have exactly two 'int' member variables, and no others");


#endif
