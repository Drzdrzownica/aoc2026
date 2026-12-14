#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <cmath>
#include <map>
#include <format>
#include <deque>
#include <chrono>
#include <unordered_set>
#include <future>


typedef long long ll;
using namespace std;


vector<string> grabInput(){
    std::ifstream file("input");
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Could not open file!\n";
        throw;
    }

    vector<string> input;
    while (std::getline(file,line)){
        input.push_back(line);
    }
    file.close();
    return input;
}

vector<string> separateOnSpaces(string& s){
    vector<string> ans{""};
    for(char c:s){
        if(c==' ')ans.push_back("");
        else ans.back().push_back(c);
    }
    return ans;
}


struct RangeDataType{
    vector<pair<ll,ll>> locationDelta; //"from" is inclusive (by extension "to" is not inclusive)
    
    void normalize(){
        sort(locationDelta.begin(),locationDelta.end());
        vector<pair<ll,ll>> locationRedone;
        locationRedone.push_back(locationDelta[0]);
        for(size_t i=1;i<locationDelta.size();i++){
            if(locationDelta[i].first==locationDelta[i-1].first){
                locationRedone.back().second+=locationDelta[i].second;
            }else{
                locationRedone.push_back(locationDelta[i]);
            }
        }
        swap(locationRedone,locationDelta);
    }

    RangeDataType extractRangeFrom(ll from){ 
        normalize();
        RangeDataType ans;
        if(locationDelta.size()==0)return ans;
        if(locationDelta[0].first>=from){
            swap(ans.locationDelta,locationDelta);
            return ans;   
        }if(locationDelta.back().first<from){
            return ans;
        }
        ll accum=0;
        
        while(true){
            if(locationDelta.back().first>from){
                ans.locationDelta.push_back(locationDelta.back());
                accum-=locationDelta.back().second;
                locationDelta.pop_back();
            }else if(locationDelta.back().first==from){
                accum-=locationDelta.back().second;

                if(accum!=0){
                    ans.locationDelta.push_back(locationDelta.back());
                    locationDelta.pop_back();
                
                    locationDelta.push_back({from,-accum});
                    ans.locationDelta.back().second+=accum;
                }
                break;
            }else{
                if(accum){
                    ans.locationDelta.push_back({from,accum});
                    locationDelta.push_back({from,-accum});
                }
                break;
            }
        }
        reverse(ans.locationDelta.begin(),ans.locationDelta.end());
        return ans;
    }

    void mergeOtherRange(const RangeDataType& other){
        for(auto& n:other.locationDelta){
            locationDelta.push_back(n);
        }
        normalize();
    }
    void moveRangeInPositiveDirection(ll n){
        for(auto& [location,delta]:locationDelta){
            location+=n;
        }
    }

    void flipRange(){
        for(auto& [location,delta]:locationDelta){
            delta*=-1;
            location*=-1;
            location++;
        }
        normalize();
    }

};






int main(){

    //auto start = std::chrono::high_resolution_clock::now();
    vector<string> input = grabInput();

    vector<vector<ll>> constants;
    vector<vector<string>> tokens;
    for(auto& line:input){
        tokens.push_back(separateOnSpaces(line));

        constants.push_back({});
        vector<string> tokens=separateOnSpaces(line);
        for(auto& token:tokens){
            try{
                ll temp=stoll(token);
                constants.back().push_back(temp);
            }catch(...){}
        }
    }




    vector<vector<pair<ll,ll>>> ranges; // row, { {i,valFrom_I_onward} , ... }
    RangeDataType currentRange;
    currentRange.locationDelta.push_back({LONG_LONG_MIN/4,1});
    currentRange.locationDelta.push_back({LONG_LONG_MAX/4,-1});
    
    for(size_t i=0;i<constants.size();i++){
        if(constants[i].size()==2){
            RangeDataType modifiedRange;
            if(tokens[i][7]=="<"){

                modifiedRange=currentRange.extractRangeFrom(constants[i][1]);
                swap(modifiedRange,currentRange);
            }else{
                modifiedRange=currentRange.extractRangeFrom(constants[i][1]+1);
            }


            if(tokens[i][3]=="+"){
                modifiedRange.moveRangeInPositiveDirection(constants[i][0]);
            }else{
                modifiedRange.flipRange();
                modifiedRange.moveRangeInPositiveDirection(constants[i][0]);
            }

            currentRange.mergeOtherRange(modifiedRange);
        }else{
            if(tokens[i][3]=="+"){
                currentRange.moveRangeInPositiveDirection(constants[i][0]);
            }else{
                currentRange.flipRange();
                currentRange.moveRangeInPositiveDirection(constants[i][0]);
            }
        }
        ll accum=0;
        vector<pair<ll,ll>> tempAns;
        //ll Invariant=0;
        for(size_t i=0;i<currentRange.locationDelta.size();i++){
            auto& [location,delta] = currentRange.locationDelta[i];
            accum+=delta;
            //if(i+1!=currentRange.locationDelta.size())Invariant+=accum*(currentRange.locationDelta[i+1].first-currentRange.locationDelta[i].first);
            tempAns.push_back({location,accum});
        }
        //cout<<"\nInvariant:"<<Invariant<<"\n";
        ranges.push_back(tempAns);
        //auto end = std::chrono::high_resolution_clock::now();
        //std::cout<< "done:\t"<<i+1<<"\t/"<<input.size()<<"\tcurrent sign post count: "<< tempAns.size()<<"\t current runtime: "<<std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() <<" microseconds\n";

    }

    for(size_t i=0;i<ranges.back().size();i++){
        auto& [from,amount]=ranges.back()[i];
        std::cout<<from<<" : "<<amount<<"\n";
    }

    return 0;
}