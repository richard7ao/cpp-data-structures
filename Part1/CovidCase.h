#ifndef COVIDCASE_H
#define COVIDCASE_H
#include <iostream>
#include <string>
#include <cmath>
#include <math.h>

#define R 3960

using namespace std;
using std::ostream;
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
};

ostream & operator << (ostream & output, CovidCase & println){
    println.write(output);
    return output;
}





// don't write any code below this line

#endif

