#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <chrono>
#include <future>
#include <unordered_map>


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

PositionGroup applyUnmoves(const int& di,const int& dj,vector<int>& canMoveBack,int I,PositionGroup ans){
    for(int k=0;I>0;k++,I/=2){
        if(I%2){
            char& i = ans[canMoveBack[k]];
            char& j = ans[canMoveBack[k]+1];
            i-=di;
            j-=dj;
        }
    }
    return ans;
}

void tryUnMove(const int& di,const int& dj,PositionGroup positions,const vector<string>& map,vector<PositionGroup>& directUnMoves){
    vector<int> canMoveBack;
    bool flag=false;
    for(size_t I=0;I<positions.size();I+=2){
        char& i=positions[I];
        char& j=positions[I+1];
        if(map[i+di][j+dj]!='#' and map[i-di][j-dj]=='#')return;
        else if(map[i+di][j+dj]!='#' and map[i-di][j-dj]!='#'){
            i-=di;
            j-=dj;
            flag=true;
        }else if(map[i+di][j+dj]=='#' and map[i-di][j-dj]!='#'){
            canMoveBack.push_back(I);
        }
    }
    if(flag)directUnMoves.push_back(positions);
    for(int I=1;I<pow(2,canMoveBack.size());I++){
        directUnMoves.push_back(applyUnmoves(di,dj,canMoveBack,I,positions));
    }
}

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

    std::unordered_map<PositionGroup,int> visited;
    vector<pair<int,PositionGroup>> currentForwardQueue;
    vector<pair<int,PositionGroup>> nextForwardQueue;
    vector<pair<int,PositionGroup>> currentBackwardQueue;
    vector<pair<int,PositionGroup>> nextBackwardQueue;
    currentForwardQueue.push_back({1,starts});
    currentBackwardQueue.push_back({-1,ends});
    visited[starts]=1;
    visited[ends]=-1;
    while(true){
        if((currentBackwardQueue.size()*50)<(currentForwardQueue.size())){
            for(const auto& [moves,positions]:currentBackwardQueue){
                vector<PositionGroup> directUnMoves;

                tryUnMove(-1, 0,positions,map,directUnMoves);
                tryUnMove( 0, 1,positions,map,directUnMoves);
                tryUnMove( 1, 0,positions,map,directUnMoves);
                tryUnMove( 0,-1,positions,map,directUnMoves);


                for(auto& potentialPosition:directUnMoves){
                    const auto& it = visited.find(potentialPosition);
                    if(it==visited.end()){
                        visited[potentialPosition]=moves-1;
                        nextBackwardQueue.push_back({moves-1,potentialPosition});
                    }else{
                        const auto& m=it->second;
                        if(m>0)return m-moves-1;
                    }
                }
            }
            currentBackwardQueue.resize(0);
            swap(currentBackwardQueue,nextBackwardQueue);
        }else{
            for(const auto& [moves,positions]:currentForwardQueue){
                vector<PositionGroup> directMoves;
                directMoves.reserve(4);
                directMoves.push_back(tryMove(-1, 0,positions,map));
                directMoves.push_back(tryMove( 0, 1,positions,map));
                directMoves.push_back(tryMove( 1, 0,positions,map));
                directMoves.push_back(tryMove( 0,-1,positions,map));
                
                for(const auto& potentialPosition:directMoves){
                    const auto& it = visited.find(potentialPosition);
                    if(it==visited.end()){
                        visited[potentialPosition]=moves+1;
                        nextForwardQueue.push_back({moves+1,potentialPosition});
                    }else{
                        const auto& m=it->second;
                        if(m<0)return moves-m-1;
                    }
                }
            }
            currentForwardQueue.resize(0);
            swap(currentForwardQueue,nextForwardQueue);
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