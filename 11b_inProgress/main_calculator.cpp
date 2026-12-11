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

ll udnoOp(vector<string>& tokens,ll n,ll constant){
    if(tokens[3]=="+")return n-constant;
    else{
        n*=-1;
        n+=constant;
        return n;
    }
}

bool meetsCondition(vector<string>& tokens,ll n,ll constant){
    if(tokens[7]==">" and n>constant)return true;
    if(tokens[7]=="<" and n<constant)return true;
    return false;
}

int main(){

    auto start = std::chrono::high_resolution_clock::now();
    vector<string> input = grabInput();

    reverse(input.begin(),input.end());

    vector<vector<ll>> constants;
    for(auto& line:input){
        constants.push_back({});
        vector<string> tokens=separateOnSpaces(line);
        for(auto& token:tokens){
            try{
                ll temp=stoll(token);
                constants.back().push_back(temp);
            }catch(...){}
        }
    }

    std::vector<ll> current;
    current.push_back(2026);
    std::vector<ll> next;
    current.reserve(1400000000);
    next.reserve(1400000000);


    for(int i=0;i<input.size();i++){
        auto& line=input[i];
        vector<string> tokens=separateOnSpaces(line);
        for(ll beforeUnOp:current){
            ll afterUnOp=udnoOp(tokens,beforeUnOp,constants[i][0]);
            if(constants[i].size()==1  or meetsCondition(tokens,afterUnOp ,constants[i][1])       )next.push_back(afterUnOp);
            if(constants[i].size()==2 and meetsCondition(tokens,beforeUnOp,constants[i][1])==false)next.push_back(beforeUnOp);
        }

        auto end = std::chrono::high_resolution_clock::now();

        cout<< "done:\t"<<i+1<<"\t/"<<input.size()<<"\tcurrent answer: "<< next.size()<<"\t current runtime: "<<std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() <<" microseconds\n";
        swap(next,current);
        next.resize(0);
    }

    cout<<"\n\n";
    for(ll n:current){
        cout<< n<<"\t";
    }

    ll ans =current.size();

    std::cout<<"\n\n>>>> "<<ans<<" <<<\n\n";
    auto end = std::chrono::high_resolution_clock::now();
    std::cout<< "Took " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() <<" microseconds\n";
    return 0;
}