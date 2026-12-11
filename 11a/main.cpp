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

int main(){

    auto start = std::chrono::high_resolution_clock::now();
    vector<string> input = grabInput();


    long long acc=2026;

    for(auto& line:input){
        cout.flush();
        vector<string> tokens=separateOnSpaces(line);
        if(tokens.size()>6 and tokens[7]==">" and acc<=stoll(tokens[8])){
            continue;
        }
        cout.flush();
        if(tokens.size()>6 and tokens[7]=="<" and acc>=stoll(tokens[8])){
            continue;
        }
        if(tokens[3]=="+")acc+=stoll(tokens[4]);
        else if(tokens[3]=="-")acc=stoll(tokens[2])-acc;
        else throw;
    }


    ll ans =acc;

    std::cout<<"\n\n>>>> "<<ans<<" <<<\n\n";
    auto end = std::chrono::high_resolution_clock::now();
    std::cout<< "Took " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() <<" microseconds\n";
    return 0;
}