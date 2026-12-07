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

std::pair<ll,ll> separateCommaSeparatedNumberString(const string& s){
    vector<string> vec{""};
    for(char c:s){
        if(c==',')vec.push_back("");
        else vec.back().push_back(c);
    }
    return {stoll(vec[0]),stoll(vec[1])};
}

struct IndirectLocation{
    virtual bool inferLocation(std::map<string,pair<ll,ll>>& exactLocation){
        return "";
    }
    string who;
};

struct RelativeLocation:IndirectLocation{
    bool inferLocation(std::map<string,pair<ll,ll>>& exactLocation) override{
        if(exactLocation.contains(fromWho)){
            auto [x,y]=exactLocation[fromWho];
            exactLocation[who]={x+plusX,y+plusY};
            return true;
        }else return false;
    }
    string fromWho;
    ll plusX;
    ll plusY;
};

struct MiddleLocation:IndirectLocation{
    bool inferLocation(std::map<string,pair<ll,ll>>& exactLocation) override{
        if(exactLocation.contains(betweenWho1) and exactLocation.contains(betweenWho2)){
            auto [x1,y1]=exactLocation[betweenWho1];
            auto [x2,y2]=exactLocation[betweenWho2];
            exactLocation[who]={(x1+x2)/2,(y1+y2)/2};
            return true;
        }else return false;
    }
    string betweenWho1;
    string betweenWho2;
};

int main(){
    vector<string> input = grabInput();

    std::set<string> processed;
    std::vector<string> forProcessing;

    std::map<string,pair<ll,ll>> exactLocation;
    std::map<string,vector<IndirectLocation*>> dependOnMe;



    for(string& line: input){
        vector<string> tokens=separateOnSpaces(line);
        if(tokens[2]=="at"){
            exactLocation[tokens[0]]=separateCommaSeparatedNumberString(tokens[3]);
            forProcessing.push_back(tokens[0]);
        }else if(tokens[2]=="between"){
            MiddleLocation* obj1 = new MiddleLocation;
            obj1->who=tokens[0];
            obj1->betweenWho1=tokens[3];
            obj1->betweenWho2=tokens[5];
            MiddleLocation* obj2 = new MiddleLocation;
            *obj2=*obj1;
            dependOnMe[tokens[3]].push_back(obj1);
            dependOnMe[tokens[5]].push_back(obj2);
        }else{
            auto [x,y]=separateCommaSeparatedNumberString(tokens[2]);
            RelativeLocation* obj = new RelativeLocation;
            obj->who=tokens[0];
            obj->fromWho=tokens[4];
            obj->plusX=x;
            obj->plusY=y;
            dependOnMe[tokens[4]].push_back(obj);
        }
    }

    while(forProcessing.size()){
        string processing=forProcessing.back();
        forProcessing.pop_back();
        if(processed.contains(processing))continue;
        
        for(auto& dependeeObj:dependOnMe[processing]){
            string who=dependeeObj->who;
            if(exactLocation.contains(who))continue;
            if(dependeeObj->inferLocation(exactLocation)){
                forProcessing.push_back(who);
            }
        }

        processed.insert(processing);
    }
    auto [x,y]=exactLocation["SHOVEL"];
    string ans=to_string(x)+","+to_string(y);

    std::cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}