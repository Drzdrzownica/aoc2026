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

struct ThirdEquallySpacedlocation:IndirectLocation{
    bool inferLocation(std::map<string,pair<ll,ll>>& exactLocation) override{
        if(exactLocation.contains(point1) and exactLocation.contains(point2)){
            auto [x1,y1]=exactLocation[point1];
            auto [x2,y2]=exactLocation[point2];
            exactLocation[who]={
                x2+(x2-x1),
                y2+(y2-y1)
            };
            return true;
        }else return false;
    }
    string point1;
    string point2;
};

int main(){
    vector<string> input = grabInput();

    std::set<string> processed;
    std::vector<string> forProcessing;

    std::map<string,pair<ll,ll>> exactLocation;
    std::map<string,vector<IndirectLocation*>> dependOnMe;


    std::set<string> DEBUGallLocations;


    for(string& line: input){
        vector<string> tokens=separateOnSpaces(line);
        DEBUGallLocations.insert(tokens[0]);
        if(tokens[2]=="at"){
            exactLocation[tokens[0]]=separateCommaSeparatedNumberString(tokens[3]);
            forProcessing.push_back(tokens[0]);
        }else if(tokens[2]=="between"){
            DEBUGallLocations.insert(tokens[3]);
            DEBUGallLocations.insert(tokens[5]);
            MiddleLocation* obj1 = new MiddleLocation;
            obj1->who=tokens[0];
            obj1->betweenWho1=tokens[3];
            obj1->betweenWho2=tokens[5];
            MiddleLocation* obj2 = new MiddleLocation;
            *obj2=*obj1;
            dependOnMe[tokens[3]].push_back(obj1);
            dependOnMe[tokens[5]].push_back(obj2);


            ThirdEquallySpacedlocation* obj3=new ThirdEquallySpacedlocation;
            obj3->point1=tokens[3];
            obj3->point2=tokens[0];
            obj3->who=tokens[5];
            ThirdEquallySpacedlocation* obj4=new ThirdEquallySpacedlocation;
            *obj4=*obj3;
            dependOnMe[tokens[3]].push_back(obj3);
            dependOnMe[tokens[0]].push_back(obj4);


            ThirdEquallySpacedlocation* obj5=new ThirdEquallySpacedlocation;
            obj5->point1=tokens[5];
            obj5->point2=tokens[0];
            obj5->who=tokens[3];
            ThirdEquallySpacedlocation* obj6=new ThirdEquallySpacedlocation;
            *obj6=*obj5;
            dependOnMe[tokens[5]].push_back(obj5);
            dependOnMe[tokens[0]].push_back(obj6);

        }else{
            DEBUGallLocations.insert(tokens[4]);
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

    std::cout<<DEBUGallLocations.size()<<" all, known "<<exactLocation.size();

    std::cout<<"\n\n! "<<exactLocation.contains("X")<<" !\n\n";

    auto [x,y]=exactLocation["X"];
    string ans=to_string(x)+","+to_string(y);

    std::cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}