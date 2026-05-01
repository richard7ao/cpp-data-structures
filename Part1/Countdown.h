#ifndef COUNTDOWN_H
#define COUNTDOWN_H

#include <string>
#include <sstream>
#include <vector>

using namespace std;

//Last commit
// this is provided code for the last part of the README

std::string intToString(const int x) {
    std::ostringstream str;
    str << x;
    return str.str();
}

class CountdownSolution {
  
private:
    std::string solution;
    int value;
    
public:
    
    CountdownSolution() : solution(), value(0) {}
    
    CountdownSolution(const std::string & solutionIn, const int valueIn)
        : solution(solutionIn), value(valueIn) {
    }
    
    const std::string & getSolution() const {
        return solution;
    }
    
    int getValue() const {
        return value;
    }
    
};

// Do not edit above this line

// TODO: write code here:
double evaluateCountdown(std::string _string){
    std::vector<double> result;
    std::istringstream iss(_string);
    for(std::string _string; iss >> _string; )
        if (_string == "+"){
            double num1 = result[result.size()-1];
            result.erase(result.end()-1);
            double num2 = result[result.size()-1];
            result.erase(result.end()-1);
            result.push_back(num2 + num1);
        } else if (_string == "-"){
            double num1 = result[result.size()-1];
            result.erase(result.end()-1);
            double num2 = result[result.size()-1];
            result.erase(result.end()-1);
            result.push_back(num2 - num1);
        }
        else if (_string == "*"){
            double num1 = result[result.size()-1];
            result.erase(result.end()-1);
            double num2 = result[result.size()-1];
            result.erase(result.end()-1);
            result.push_back(num2 * num1);
        }
        else if (_string == "/"){
            double num1 = result[result.size()-1];
            result.erase(result.end()-1);
            double num2 = result[result.size()-1];
            result.erase(result.end()-1);
            result.push_back(num2 / num1);
        }else {
            result.push_back(stod(_string));
        }
    return result[0];
}
vector<int> sortB(vector<int> _vector){
    bool swap = true;
    while(swap)
    {
        swap = false;
        for (int i = 0; i < _vector.size()-1; i++)
        {
            if (_vector[i]>_vector[i+1] )
            {
                int temp=_vector[i];
                _vector[i] = _vector[i+1];
                _vector[i+1] = temp;
                swap = true;
            }
        }
    }
    return _vector;
}

void create(vector<int>& nums,vector<vector<int>>&v,int i){
        if(i>=nums.size())
        {
            v.push_back(nums);
            return;
        }
        for(int j=i;j<nums.size();j++)
        {
            int count=i;
            swap(nums[count],nums[j]);
            create(nums,v,count+1);
            swap(nums[count],nums[j]);
            
        }
          
    }
    vector<vector<int>> getCombinations(vector<int>& nums) {
        vector<vector<int>>v;
        int i=0;
        create(nums,v,i);
        return v;
        
    }

CountdownSolution solveCountdownProblem(vector<int> nums, int target){
    vector<std::string> operVec;
    operVec.push_back("+");
    operVec.push_back("-");
    operVec.push_back("*");
    operVec.push_back("/");
    double closetvalue;
    std::string closetstring;
    vector<int> numVec = sortB(nums);
    vector<vector<int>> combinations = getCombinations(numVec);
    bool flag =true;
    while(flag){
        int count=1;
        for(int a = 0; a < operVec.size(); ++a){
            for(int b = 0; b < operVec.size(); ++b){
                for(int c = 0; c < operVec.size(); ++c){
                    for(int d = 0; d < operVec.size(); ++d){
                        for(int e = 0; e < operVec.size(); ++e){
                            for (int numofnum=0; numofnum < 6; ++numofnum) {
                                string s="";
                                s = s + intToString(nums[0]);
                                for(int i = 1; i <= numofnum ; ++i){
                                    s = s + " " + intToString(nums[i]) ;
                                }
                                if (numofnum>=1){
                                    s = s + " " + operVec[a];
                                }
                                if (numofnum>=2){
                                    s = s + " " + operVec[b];
                                }
                                if (numofnum>=3){
                                    s = s + " " + operVec[c];
                                }
                                if (numofnum>=4){
                                    s = s + " " + operVec[d];
                                }
                                if (numofnum>=5){
                                    s = s + " " + operVec[e];
                                }
                                double result = evaluateCountdown(s);
                                if(!result){
                                    result = result * -1;
                                }
                                double difference = target - result;
                                if (difference ==0){
                                    return CountdownSolution(s, result);
                                } else if (closetvalue > abs(target - result)){
                                    closetvalue = difference;
                                    closetstring = s;
                                }
                            }
                        }
                    }
                }
            }
        }
        if(count>combinations.size()-1){
            flag = false;
        }
        else{
            numVec=combinations[count];
        }

        

    };
    return CountdownSolution(closetstring, closetvalue);

}






// Do not edit below this line


#endif
