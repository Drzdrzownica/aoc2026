#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <chrono>
#include <future>
#include <unordered_map>
#include <queue>
#include <unordered_set>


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

typedef string PositionGroup;
PositionGroup tryMove(const int& di,const int& dj,PositionGroup positions,const vector<string>& map){
    for(size_t I=0;I<positions.size();I+=2){
        char& i=positions[I];
        char& j=positions[I+1];
        if(map[i+di][j+dj]!='#'){
            i+=di;
            j+=dj;
        }
    }
    return positions;
}


struct PositionObject{
    int priority=0;
    int distanceFromStart=0;
    PositionGroup position="";
    void calculatePriority(const string& ending){
        priority=distanceFromStart;
        int maxDist=0;
        for(size_t i=0;i<ending.size();i+=2){
            maxDist=max(maxDist,abs(position[i]-ending[i])+abs(position[i+1]-ending[i+1]));
        }
        priority+=maxDist;
    }

    auto operator<=>(const PositionObject&) const = default;

};

ll mapSolution(const vector<string>& map){
    PositionGroup starts;
    PositionGroup ends;

    for(size_t i=0;i<map.size();i++){
        for(size_t j=0;j<map[0].size();j++){
            if(map[i][j]=='@'){
                starts.push_back(i);
                starts.push_back(j);
            }
            if(map[i][j]=='S'){
                ends.push_back(i);
                ends.push_back(j);
            }
        }
    }

    std::unordered_set<PositionGroup> visited;
    std::priority_queue<PositionObject,vector<PositionObject>,std::greater<PositionObject>> pq;
    pq.push({0,0,starts});
    visited.insert(starts);
    while(true){
        PositionObject current=pq.top();
        pq.pop();
        PositionGroup positions=current.position;
        vector<PositionGroup> directMoves;
        directMoves.reserve(4);
        directMoves.push_back(tryMove(-1, 0,positions,map));
        directMoves.push_back(tryMove( 0, 1,positions,map));
        directMoves.push_back(tryMove( 1, 0,positions,map));
        directMoves.push_back(tryMove( 0,-1,positions,map));
                
        for(const auto& potentialPosition:directMoves){
            if(visited.contains(potentialPosition))continue;
            if(potentialPosition==ends)return current.distanceFromStart+1;
            PositionObject insertable{0,current.distanceFromStart+1,potentialPosition};
            insertable.calculatePriority(ends);
            visited.insert(potentialPosition);
            pq.push(insertable);
        }
    }
}

int main(){

    auto start = std::chrono::high_resolution_clock::now();

    vector<string> input = grabInput();

    vector<vector<string>> maps;

    {
        vector<string> currentMap;
        for(auto& line:input){
            if(line.size()){
                currentMap.push_back(line);
            }else{
                maps.push_back(currentMap);
                currentMap.resize(0);
            }
        }
        maps.push_back(currentMap);
    }
    
    
    vector<std::future<ll>> partials;
    for(auto& map:maps){
        partials.push_back(std::async(std::launch::async,[&map](){
            auto tempStart = std::chrono::high_resolution_clock::now();

            auto tempAns = mapSolution(map);
            auto tempEnd = std::chrono::high_resolution_clock::now();
            auto microsec = std::chrono::duration_cast<std::chrono::microseconds>(tempEnd - tempStart).count();
            std::cout<< "Map with answer " <<tempAns<< " Took \t" << microsec <<"\t microseconds\n";
            return tempAns;
        }));
    }
    
    ll ans=1;
    for(auto& n:partials){
        auto temp=n.get();
        //cout<<"> "<< temp<< " <\n";
        ans*=temp;
    }
    std::cout<<"\n\n>>>> "<<ans<<" <<<\n\n";

    auto end = std::chrono::high_resolution_clock::now();
    auto microsec = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    auto secs = std::chrono::duration_cast<std::chrono::seconds>(end - start).count();
    std::cout<< "Took " << microsec <<" microseconds ("<<secs<<" seconds)\n";
    return 0;
}