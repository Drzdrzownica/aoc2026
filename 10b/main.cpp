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

typedef string PositionGroup;
PositionGroup tryMove(int di,int dj,PositionGroup positions,vector<string>& map){
    for(int I=0;I<positions.size();I+=2){
        char& i=positions[I];
        char& j=positions[I+1];
        if(map[i+di][j+dj]!='#'){
            i+=di;
            j+=dj;
        }
    }
    return positions;
}

ll mapSolution(vector<string>& map){
    PositionGroup starts;
    PositionGroup ends;

    for(int i=0;i<map.size();i++){
        for(int j=0;j<map[0].size();j++){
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
    deque<pair<int,PositionGroup>> queue;
    queue.push_back({1,starts});
    visited.insert(starts);
    while(true){
        auto [moves,positions]=queue.front();
        queue.pop_front();
        PositionGroup move_N=tryMove(-1,0,positions,map);
        PositionGroup move_E=tryMove(0,1,positions,map);
        PositionGroup move_S=tryMove(1,0,positions,map);
        PositionGroup move_W=tryMove(0,-1,positions,map);
        if(visited.contains(move_N)==false){
            if(move_N==ends)return moves;
            visited.insert(move_N);
            queue.push_back({moves+1,move_N});
        }
        if(visited.contains(move_E)==false){
            if(move_E==ends)return moves;
            visited.insert(move_E);
            queue.push_back({moves+1,move_E});
        }
        if(visited.contains(move_S)==false){
            if(move_S==ends)return moves;
            visited.insert(move_S);
            queue.push_back({moves+1,move_S});
        }
        if(visited.contains(move_W)==false){
            if(move_W==ends)return moves;
            visited.insert(move_W);
            queue.push_back({moves+1,move_W});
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
            return mapSolution(map);
        }));
    }
    
    ll ans=1;
    for(auto& n:partials){
        auto temp=n.get();
        cout<<"> "<< temp<< " <\n";
        ans*=temp;
    }
    std::cout<<"\n\n>>>> "<<ans<<" <<<\n\n";

    auto end = std::chrono::high_resolution_clock::now();
    std::cout<< "Took " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() <<" microseconds\n";
    return 0;
}