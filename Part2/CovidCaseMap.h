#ifndef COVIDCASEMAP_H
#define COVIDCASEMAP_H

#include "CovidCase.h"
#include <utility>

// TODO: your code goes here
bool sortbytime(pair<CovidCase,pair<int,bool>> &first,pair<CovidCase,pair<int,bool>> &second){
    if(first.second.first<second.second.first){
        return true;
    }
    else{
        return false;
    }
}
class TimeAndCaseData{
private:
    int time;
    int numCases;
    vector<CovidCase> activeCases;

public:
    TimeAndCaseData(int time, int numCases): time(time), numCases(numCases) {}
    TimeAndCaseData(int time, int numCases, vector<CovidCase> activeCases): time(time), numCases(numCases), activeCases(activeCases) {
    }

    const int getTime(){
        return time;
    }

    const int getNumberOfCases(){
        return numCases;
    }
    const vector<CovidCase> getActiveCases(){
        return activeCases;
    }
};
class CovidCaseMap{

private:
    vector<CovidCase> CovidList;

public:
    void addCase(CovidCase Case){
        CovidList.push_back(Case);
    }

    vector<TimeAndCaseData> getCasesOverTime(int activeTime) {
        vector<TimeAndCaseData> rVec;
        vector<CovidCase> activeCases;
        vector<pair<CovidCase,pair<int,bool>>> timeStampedData;
        for(CovidCase i : CovidList){
            timeStampedData.push_back(pair<CovidCase,pair<int,bool>>(i,pair<int,bool>(i.getTime(),true)) );            
        }
        sort(timeStampedData.begin(), timeStampedData.end(), sortbytime);
        rVec.push_back(TimeAndCaseData(0,0, activeCases));
        int count = 0;
        int numCases = 0;
        while(count < timeStampedData.size()){
            if(timeStampedData[count].second.second){
                numCases = numCases + 1;
                timeStampedData.push_back(pair<CovidCase,pair<int,bool>>(timeStampedData[count].first,pair <int,bool>(timeStampedData[count].second.first+activeTime,false)));
                activeCases.push_back(timeStampedData[count].first);
                sort(timeStampedData.begin(), timeStampedData.end(), sortbytime);
            } 
            else {
                numCases = numCases -1;
                activeCases.erase(activeCases.begin());
            }
            rVec.push_back(TimeAndCaseData(timeStampedData[count].second.first, numCases,activeCases));
            count +=1;
        }
        return rVec;
    }
};





// don't write any code below this line

#endif

