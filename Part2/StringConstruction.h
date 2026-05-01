#ifndef STRINGCONSTRUCTION_H
#define STRINGCONSTRUCTION_H
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <algorithm>
using std::string;
using namespace std;


// TODO: your code goes here:
int stringConstruction(string& format,int cloneCost, int appendCost){

    int n = format.size();
    int finalCost =0;
    string s1="",s2="",remS="";
    string remainingString = format;
    int count=1;
    s1+= format[0];
    remainingString.erase(0,1);
    finalCost+=appendCost;
    vector<string> previousClones;
    //cout << "appended" << endl;
    
    while(remainingString.size()>0){
        bool flag=false;
        bool flag2 = false;
        int sc= s1.size();
        int biggest=1;
        string biggestclone;
        //if(remainingString.size()<=sc){
            for(int j=0;j<sc;j++){
                int start = j;
                for(int y=sc;y>start;y--){
                    string sub = s1.substr(start,y-start);
                    std::size_t found = remainingString.find(sub);
                    if(found!=std::string::npos && (cloneCost<sub.size()*appendCost) && biggest<sub.size()){
                        biggest=sub.size();
                        biggestclone=sub;
                        flag=true;
                        }
                    }
                }
        //}   
        if(flag){
            for(int p = 0; p<biggest;p++){
                remainingString.erase(0,1);
                s1=s1+format[count+p];
                count++;
            }
            finalCost+=cloneCost;
            previousClones.push_back(biggestclone);
            //cout << "Cloned" << endl;
        }
        else{
            s1 = s1 + format[count];
            remainingString.erase(0,1);
            finalCost+=appendCost;
            count++;
            //cout << "appended" << endl;

        }
        
        
        
    }
    return finalCost;

    

}




// do not write or edit anything below this line

#endif
