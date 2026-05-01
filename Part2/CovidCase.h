#ifndef COVIDCASE_H
#define COVIDCASE_H
#include <iostream>
#include <string>
#include <cmath>
#include <math.h>
#include <sstream>
#include <cstring>
#include <vector>
#include <algorithm>

#define R 3960

using namespace std;
using std::ostream;
using std::vector;
//Last commit
// TODO: your code  goes here
class CovidCase {

private:
    double latitude;
    double longitude;
    string name;
    int age;
    int time;

public:
    CovidCase(double latitude, double longitude, string name, int age, int time):
    latitude(latitude), longitude(longitude), name(name), age(age), time(time){
    }
    CovidCase(double latitude, double longitude):
            latitude(latitude), longitude(longitude){
    }
    CovidCase(string s){
        s.erase(remove(s.begin(), s.end(), ','), s.end());
        s.erase(remove(s.begin(), s.end(), '\"'), s.end());
        s.erase(remove(s.begin(), s.end(), '\\'), s.end());
        s.erase(remove(s.begin(), s.end(), '{'), s.end());
        s.erase(remove(s.begin(), s.end(), '}'), s.end());
        vector<string> result;
        istringstream iss(s);
        for(string s; iss >> s; )
            result.push_back(s);
        latitude = stod(result[0]);
        longitude = stod(result[1]);
        name = result[2];
        age = stoi(result[3]);
        time = stoi(result[4]);
    }

    void write(ostream & output){
        output
        << "{" << latitude << ", "
        << longitude << ", "
        << "\"" << name << "\"" << ", "
        << age << ", "
        << time << "}";
    }



    



    const double getLatitude(){
        return latitude;
    }
    const double getLongitude(){
        return longitude;
    }
    const string getName(){
        return name;
    }
    const int getAge(){
        return age;
    }
    const int getTime(){
        return time;
    }
    double distanceTo(CovidCase covidCase){
        double lat1 = covidCase.getLatitude() *(M_PI / 180);
        double lat2 = latitude *(M_PI / 180);
        double dlon = (longitude - covidCase.getLongitude()) *(M_PI / 180);
        double dlat = (lat2 - lat1);
        double a = pow((sin(dlat/2)), 2) + cos(lat1) * cos(lat2) * pow((sin(dlon/2)), 2);
        double c = 2 * atan2(sqrt(a), sqrt(1-a));
        double distance = R * c;
        return distance;
    }

    bool operator==(CovidCase a){
        if(latitude == a.getLatitude() && longitude == a.getLongitude() && name == a.getName() && age == a.getAge() && time == a.getTime()){
            return true;
        }
        else{
            return false;
        }
    }

    void setNewLocation(double newlatitude, double newlongitude){
        latitude = newlatitude;
        longitude = newlongitude;
    }
    
};

ostream & operator << (ostream & output, CovidCase & println){
    println.write(output);
    return output;
}






// don't write any code below this line

#endif

