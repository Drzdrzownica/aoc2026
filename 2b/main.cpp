#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <cmath>
#include <map>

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

vector<int> transform(string& s){
    vector<int> ans;
    for(char c:s){
        if(c=='r')ans.push_back(0);
        if(c=='o')ans.push_back(1);
        if(c=='y')ans.push_back(2);
        if(c=='g')ans.push_back(3);
        if(c=='b')ans.push_back(4);
        if(c=='v')ans.push_back(5);
    }
    return ans;
}

int main(){
    std::ifstream file("input");
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Could not open file!\n";
        return 1;
    }

    vector<string> input;
    while (std::getline(file,line)){
        input.push_back(line);
    }
    file.close();

    vector<int> input2=transform(input[0]);

    {
        for(int& n:input2){
            if(n==0)n=5;
            else n--;
        }
        sort(input2.begin(),input2.end());
        reverse(input2.begin(),input2.end());
        for(int& n:input2){
            if(n==5)n=0;
            else n++;
        }

    }

    long long ans=0;

    int pos=0;
    for(int n:input2){
        if(n>pos)pos=n;
        else{
            ans+=6;
            pos=n;
        }
        cout<<pos+ans<<"\n";
    }
    ans+=pos;
    cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}