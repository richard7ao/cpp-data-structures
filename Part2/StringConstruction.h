#ifndef STRINGCONSTRUCTION_H
#define STRINGCONSTRUCTION_H
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
using std::string;
using namespace std;


// TODO: your code goes here:
int stringConstruction(string& format,int cloneCost, int appendCost){
    
    int n = format.size();
    int finalCost =0;
    string s1="",s2="",remS="";
    finalCost = appendCost;
    string remainingString = format;
    
    for(int i=0;i<n-1;i++){
        bool flag=false;
        int sc= s1.size();
        int biggest=0;
        string biggestclone;
        if(sc>1){
            for(int j=0;j<sc-1;j++){
                int start = j;
                for(int y=sc-1;y>start+1;y--){
                    string sub = s1.substr(j,y);
                    if(remainingString.find(sub) && sub.size()*appendCost>cloneCost&& biggest<sub.size() ){
                        biggest=sub.size();
                        biggestclone=sub;
                        flag=true;
                        finalCost+=cloneCost;
                        }   
                    }
                }   
            }
        if(flag){
            for(int p = 0; p<biggest;p++){
                remainingString.erase(0,1);
                s1=s1+format[i+p];
            }
        }
        else{
            s1 = s1 + format[i];
            remainingString.erase(0,1);
            finalCost +=appendCost;
        }
        
        
    }
    return finalCost;

    

}




// do not write or edit anything below this line

#endif
