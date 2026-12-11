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

ll phase2(ll n,vector<string>& input, vector<vector<ll>>& constants,int startAt){

    std::vector<ll> current;
    current.push_back(startAt);
    std::vector<ll> next;

    for(int i=startAt;i<input.size();i++){
        auto& line=input[i];
        vector<string> tokens=separateOnSpaces(line);
        for(ll beforeUnOp:current){
            ll afterUnOp=udnoOp(tokens,beforeUnOp,constants[i][0]);
            if(constants[i].size()==1  or meetsCondition(tokens,afterUnOp ,constants[i][1])       )next.push_back(afterUnOp);
            if(constants[i].size()==2 and meetsCondition(tokens,beforeUnOp,constants[i][1])==false)next.push_back(beforeUnOp);
        }

        auto end = std::chrono::high_resolution_clock::now();
        // cout<< "done:\t"<<i+1<<"\t/"<<input.size()<<"\tcurrent answer: "<< next.size()<<"\n";

        swap(next,current);
        next.resize(0);
    }
    return current.size();
}

struct bafricationRange{
    bool doesBifricate=false;
    ll fromInclusive=LONG_LONG_MIN;
    ll toInclusive=LONG_LONG_MAX;
    ll mult=2;
    bool isInRange(ll n){
        return (n>=fromInclusive and n<=toInclusive);
    }
};

int main(){
    ll ans = 0;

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

    vector<bafricationRange> alwaysBifricates(input.size());
    //hardcoded. I can dynamic later but I'm tired man...
    alwaysBifricates[0].doesBifricate=true;
    alwaysBifricates[0].fromInclusive=-110705794448069;
    alwaysBifricates[0].toInclusive=alwaysBifricates[0].fromInclusive+119431463951518-1;
    for(int i=1;i<input.size();i++){
        auto& line=input[i];
        vector<string> tokens=separateOnSpaces(line);

        alwaysBifricates[i]=alwaysBifricates[i-1];
        if(constants[i].size()==2)alwaysBifricates[i].doesBifricate=true;
        if(constants[i].size()==2)alwaysBifricates[i].mult*=2;
        else alwaysBifricates[i].doesBifricate=true;

        if(constants[i].size()==1 and tokens[3]=="+"){
            alwaysBifricates[i].fromInclusive+=stoll(tokens[4]);
            alwaysBifricates[i].toInclusive+=stoll(tokens[4]);
        }
        if(constants[i].size()==1 and tokens[3]=="-"){
            alwaysBifricates[i].fromInclusive*=-1;
            alwaysBifricates[i].toInclusive*=-1;
            swap(alwaysBifricates[i].fromInclusive,alwaysBifricates[i].toInclusive);
            alwaysBifricates[i].fromInclusive+=stoll(tokens[2]);
            alwaysBifricates[i].toInclusive+=stoll(tokens[2]);
        }
        if(constants[i].size()==2 and tokens[3]=="+"){
            ll tempFromInclusive;
            ll tempToInclusive;
            if(tokens[7]=="<"){
                if(constants[i][0]<=0){
                    alwaysBifricates[i].mult/=2;
                    continue;
                }
                tempFromInclusive=constants[i][1];
                tempToInclusive = tempFromInclusive + constants[i][0]-1;
            }else if(tokens[7]==">"){
                if(constants[i][0]>=0){
                    alwaysBifricates[i].mult/=2;
                    continue;
                }
                //by symmetry. I'm not sure if this is correct. But by now I'm not sure of my onw name.
                tempToInclusive=constants[i][1];
                tempFromInclusive = tempToInclusive - constants[i][0]+1;
            }
            alwaysBifricates[i].fromInclusive=max(alwaysBifricates[i].fromInclusive,tempFromInclusive);
            alwaysBifricates[i].toInclusive = min(alwaysBifricates[i].toInclusive , tempToInclusive);
        }
        if(constants[i].size()==2 and tokens[3]=="-"){
            //todo
        }


        if(alwaysBifricates[i].fromInclusive>alwaysBifricates[i].toInclusive){
            alwaysBifricates[i].doesBifricate=false;
            break;
        }
    }

    std::vector<ll> current;
    current.push_back(2026);
    std::vector<ll> next;

    int PHAZE1Size=70;

    for(int i=0;i<PHAZE1Size;i++){
        auto& line=input[i];
        vector<string> tokens=separateOnSpaces(line);
        for(ll beforeUnOp:current){
            if(alwaysBifricates[i].doesBifricate and alwaysBifricates[i].isInRange(beforeUnOp)){
                ans+=alwaysBifricates[i].mult;
            }else{
                ll afterUnOp=udnoOp(tokens,beforeUnOp,constants[i][0]);
                if(constants[i].size()==1  or meetsCondition(tokens,afterUnOp ,constants[i][1])       )next.push_back(afterUnOp);
                if(constants[i].size()==2 and meetsCondition(tokens,beforeUnOp,constants[i][1])==false)next.push_back(beforeUnOp);
            }
        }

        auto end = std::chrono::high_resolution_clock::now();

        cout<< "done:\t"<<i+1<<"\t/"<<input.size()<<"\tcurrent answer: "<< next.size()<<"\t current runtime: "<<std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() <<" microseconds\n";
        swap(next,current);
        next.resize(0);
    }


    std::vector<pair<ll,ll>> phase2progressRaport;
    for(int i=0;i<10000;i++){
        phase2progressRaport.push_back({(current.size()*i) / 10000,i});
    }
    reverse(phase2progressRaport.begin(),phase2progressRaport.end());


    cout<<"\n";

    for(ll i=0;i<current.size();i++){
        ll& n=current[i];
        ans+=phase2(n,input,constants,PHAZE1Size);
        if(phase2progressRaport.size() and phase2progressRaport.back().first==i){
            cout<<"Phase 2:  "<<phase2progressRaport.back().second<<" / 10 000 done. Current answer: "<< ans<< "\n";
            phase2progressRaport.pop_back();
        }
    }







    // cout<<"\n\n";
    // for(ll n:current){
    //     cout<< n<<"\t";
    // }

    // ll ans =current.size();

    std::cout<<"\n\n>>>> "<<ans<<" <<<\n\n";
    auto end = std::chrono::high_resolution_clock::now();
    std::cout<< "Took " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() <<" microseconds\n";
    return 0;
}