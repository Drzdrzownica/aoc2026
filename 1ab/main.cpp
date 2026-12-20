#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>

typedef long long ll;
using namespace std;

bool isNumber(char c){
    return (c>='0' and c<='9');
}

vector<long long> getLongsArrayFromString(const string& s){
    vector<long long> ans{};
    long long num=0;
    for(size_t i=0;i<s.size();i++){
        char c=s[i];
        if(isNumber(c)){
            num*=10;
            num+=c-'0';
            if(i+1==s.size() or isNumber(s[i+1])==false){
                ans.push_back(num);
                num=0;
            }
        }
    }
    return ans;
}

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

vector<int> inputToVector(vector<string>& input){
    vector<int>nums(input.size(),0);
    for(size_t i=0;i<input.size();i++){
        for(char c:input[i]){
            nums[i]*=10;
            nums[i]+=c-'0';
        }
    }
    return nums;
}

int main(){
    vector<string> input = grabInput();
    
    vector<int>nums=inputToVector(input);

    std::unordered_map<int,int> map;
    for(int n:nums)map[n]++;

    vector<pair<int,int>> vals;
    for(auto& [key,val]:map){
        vals.push_back({val,key});
    }
    sort(vals.begin(),vals.end());

    //for part 2 comment out the following line:
    reverse(vals.begin(),vals.end());
    
    
    long long ans=1;
    for(int i=0;i<3;i++){
        cout<<vals[i].second<<" ,\n";
        ans*=vals[i].second;
    }

    std::cout<<"\n\n>>>  "<< ans <<"  <<<<";

    return 0;
}