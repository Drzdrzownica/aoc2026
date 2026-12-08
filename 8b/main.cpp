#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <cmath>
#include <map>
#include <format>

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


char decode(string& seed,ll n){                         //6
    if(n<(long long)seed.size())return seed[n];
    int i=1;
    ll from=seed.size();                                //5
    ll to = seed.size()+1;//not inclusive               //6
    ll mapsFrom=0;
    ll mapsTo=1;////not inclusive
    while(to<=n){
        i++;
        from=to;                                        //6
        to=from+i;                                      //8 
        mapsFrom++;                                     //1
        mapsTo+=2;                                      //2
    }
    ll diff=n-from;
    return decode(seed,mapsTo-1-diff);
}


int main(){
    vector<string> input = grabInput();

    vector<vector<string>> inputTokens;
    for(auto& line:input)inputTokens.push_back(separateOnSpaces(line));
    string seed = inputTokens[0][1];
    ll passStart = stoll(inputTokens[1][2]);
   // ll passStart = 1;

    passStart+=100000000000000;
    ll passlen = stoll(inputTokens[2][2]);
    //ll passlen = 8;

    
    string ans="";
    for(ll i=0;i<passlen;i++){
        ans+=decode(seed,i+passStart-1);
    }
    std::cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}