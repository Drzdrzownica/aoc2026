#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <cmath>
#include <map>
#include <chrono>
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

vector<string> separateOn(string& s,char separator){
    vector<string> ans{""};
    for(char c:s){
        if(c==separator)ans.push_back("");
        else ans.back().push_back(c);
    }
    return ans;
}


vector<int> mults;
vector<pair<int,int>> swaps;
vector<int> divs;
vector<int> btns;
bool octal=false;
bool backspace=false;

void processToken(const string& s){
    if(s=="[oct]")octal=true;
    else if(s=="[bksp]")backspace=true;
    else if(s.size()==3)btns.push_back(s[1]-'0');
    else if(s[1]=='*')mults.push_back(s[2]-'0');
    else if(s[1]=='/')divs.push_back(s[2]-'0');
    else if(s[2]=='-')swaps.push_back({s[1]-'0',s[4]-'0'});
    else throw;
}

void addPress(std::set<ll>& to){
    std::set<ll> from=to;

    for(ll n:from){
        if(backspace)to.insert(n/10);
        for(int mult:mults)to.insert(n*mult);
        for(int div:divs)to.insert(n/div);
        for(int btn:btns)to.insert(n*10+btn);
        for(auto& [fromDigit,toDigit]:swaps){
            string s=to_string(n);
            for(char& c:s){
                if(c=='0'+fromDigit){
                    c='0'+toDigit;
                }
            }
            to.insert(stoll(s));
        }
        if(octal)to.insert(std::stoll(std::format("{:o}", n)));
    }

}

int main(){
    auto start = std::chrono::high_resolution_clock::now();

    string input=grabInput()[0];
    vector<string>tokens=separateOn(input,' ');

    for(string& token:tokens){
        processToken(token);
    }

    std::set<ll> avalible;
    avalible.insert(0);

    addPress(avalible);
    addPress(avalible);
    addPress(avalible);
    
    ll ans=0;
    for(int n:avalible)ans+=n;


    auto end = std::chrono::high_resolution_clock::now();
    auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    cout<<"\n\nanswer: >>> " << ans << " <<< Took "<<milliseconds<<" milliseconds"<<endl<<endl;

    return 0;
}