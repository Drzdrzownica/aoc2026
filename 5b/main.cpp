#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <cmath>
#include <map>
#include <format>
#include <chrono>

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
        for(int mult:mults){
            int N=n*mult;
            if(N>9999)continue;
            to.insert(N);
        }
        for(int div:divs)to.insert(n/div);
        for(int btn:btns){
            int N=n*10+btn;
            if(N>9999)continue;
            to.insert(N);
        }
        for(auto& [fromDigit,toDigit]:swaps){
            string s=to_string(n);
            for(char& c:s){
                if(c=='0'+fromDigit){
                    c='0'+toDigit;
                }
            }
            to.insert(stoll(s));
        }
        if(octal){
            int N=std::stoll(std::format("{:o}", n));
            if(N<=9999)to.insert(N);
        }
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

    int oldAmount=1;
    
    while(true){
        addPress(avalible);
        int newAmount=avalible.size();
        if(newAmount==oldAmount)break;
        oldAmount=newAmount;
    }
    
    ll ans=0;
    for(int n:avalible)ans+=n;
    
    auto end = std::chrono::high_resolution_clock::now();
    auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    cout<<"\n\nanswer: >>> " << ans << " <<< Took "<<milliseconds<<" milliseconds"<<endl<<endl;

    return 0;
}