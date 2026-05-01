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
bool sortdistance(pair<double,CovidCase> &first, pair<double,CovidCase> &second){
    if(first.first<second.first){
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

    

    double supportVisitGreedyTSP(double latitude, double longitute, int time, int length){
        double distance = 0;
        CovidCase startPoint(latitude,longitute);
        CovidCase currentPoint = startPoint;
        vector<TimeAndCaseData> currentCase;
        vector<pair<double, CovidCase>> remainingLocations;
        currentCase = getCasesOverTime(length);
        int count = -1;//Theres a value for time 0 and value for end of all cases   
        for(int i=0; i<currentCase.size()-1;i++){
            if(currentCase[i].getTime()<=time){
                count++;
            }
        }
        vector<CovidCase> activeCases = currentCase[count].getActiveCases();
        for(CovidCase data: activeCases){
            remainingLocations.push_back(pair<double, CovidCase>(currentPoint.distanceTo(data), data));
        }
        while(remainingLocations.size()>0){
            vector<pair<double, CovidCase>> temp;
            for(pair<double, CovidCase> data : remainingLocations){
                temp.push_back(pair<double, CovidCase>(currentPoint.distanceTo(data.second), data.second));
            }
            remainingLocations = temp;
            sort(remainingLocations.begin(), remainingLocations.end(), sortdistance);
            distance = distance + remainingLocations[0].first;
            currentPoint.setNewLocation(remainingLocations[0].second.getLatitude(), remainingLocations[0].second.getLongitude());
            remainingLocations.erase(remainingLocations.begin());
        }
        distance += currentPoint.distanceTo(startPoint);
        return distance;
    }
};





// don't write any code below this line

#endif

