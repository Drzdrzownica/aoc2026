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

vector<int> mults;
vector<pair<int,int>> swaps;
vector<int> divs;
vector<int> btns;

void addPress(std::set<ll> from,std::set<ll>& to){
    for(ll n:from){
        //noop
        to.insert(n);
        //backspace
        to.insert(n/10);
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

        int N=std::stoll(std::format("{:o}", n));
        if(N>9999)continue;
        to.insert(N);
    }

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

    ll ans=0;
    
    //I would parse input, but hard-coding it is faster and I'm solving this at a late hour with a terrible migraine

    mults.push_back(9);
    //backspacce
    swaps.push_back({1,9});
    btns.push_back(9);
    swaps.push_back({0,6});
    mults.push_back(8);
    btns.push_back(2);
    divs.push_back(3);
    //octal


    std::set<ll> avalible;
    avalible.insert(0);

    int oldAmount=1;
    
    while(true){
        addPress(avalible,avalible);
        int newAmount=avalible.size();
        if(newAmount==oldAmount)break;
        oldAmount=newAmount;
        cout<<"a";
    }
    
    for(int n:avalible)ans+=n;
    

    cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}