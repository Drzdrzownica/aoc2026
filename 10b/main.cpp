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

typedef vector<pair<int,int>> PositionGroup;
PositionGroup tryMove(int di,int dj,PositionGroup positions,vector<string>& map){
    for(auto& [i,j]:positions){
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

    ll dots=0;
    for(int i=0;i<map.size();i++){
        for(int j=0;j<map[0].size();j++){
            if(map[i][j]=='@')starts.push_back({i,j});
            if(map[i][j]=='S')ends.push_back({i,j});
            
        }
    }

    std::set<PositionGroup> visited;
    vector<pair<int,PositionGroup>> queue;
    queue.push_back({0,starts});

    for(int i=0;true;i++){
        auto [moves,positions]=queue[i];
        if(positions==ends)return moves;
        PositionGroup move_N=tryMove(-1,0,positions,map);
        PositionGroup move_E=tryMove(0,1,positions,map);
        PositionGroup move_S=tryMove(1,0,positions,map);
        PositionGroup move_W=tryMove(0,-1,positions,map);
        if(visited.contains(move_N)==false){
            visited.insert(move_N);
            queue.push_back({moves+1,move_N});
        }
        if(visited.contains(move_E)==false){
            visited.insert(move_E);
            queue.push_back({moves+1,move_E});
        }
        if(visited.contains(move_S)==false){
            visited.insert(move_S);
            queue.push_back({moves+1,move_S});
        }
        if(visited.contains(move_W)==false){
            visited.insert(move_W);
            queue.push_back({moves+1,move_W});
        }
    }
}

int main(){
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
    
    ll ans=1;
    for(auto& map:maps){
        ll temp = mapSolution(map);
        cout<<"> "<< temp<< " <\n";
        ans*=temp;
    }

    std::cout<<"\n\n>>>> "<<ans<<" <<<\n\n";

    return 0;
}