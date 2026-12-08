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





int main(){
    vector<string> input = grabInput();

    vector<vector<string>> inputTokens;
    for(auto& line:input)inputTokens.push_back(separateOnSpaces(line));
    string seed = inputTokens[0][1];
    ll passStart = stoll(inputTokens[1][2]);
    ll passlen = stoll(inputTokens[2][2]);
    for(int i=1;(ll)seed.size()<passStart+passlen;i++){
        string addition=seed.substr(i-1,i);
        reverse(addition.begin(),addition.end());
        seed+=addition;
    }
    string ans=seed.substr(passStart-1,passlen);
    std::cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}