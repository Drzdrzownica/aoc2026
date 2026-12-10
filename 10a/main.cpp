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

struct position{
    int i;
    int j;
    int steps;
};

ll mapSolution(vector<string>& map){
    vector<pair<int,int>> starts;
    for(int i=0;i<map.size();i++){
        for(int j=0;j<map[0].size();j++){
            if(map[i][j]=='@')starts.push_back({i,j});
        }
    }

    for(auto& [x,y]:starts){
        cout<<x<<":"<<y<<"\n";
    }
    cout<<"---\n";

    ll ans=0;

    for(auto& [si,sj]:starts){
        vector<position> queue;
        queue.push_back({si,sj,0});
        for(int i=0;true;i++){
            auto& item=queue[i];
            int x=item.i;
            int y=item.j;
            int s=item.steps;
            //cout<<"a"<<item.steps<<"\n";
            if(map[x][y]=='S'){
                ans+=item.steps;
                //cout<<"vvv\n"<<item.steps<<"\n^^^\n";
                break;
            }else if(map[x][y]=='#'){
                continue;
            }else{
                //cout<<item.steps<<":"<<map[x][y]<<"\n";
                map[x][y]='#';
                queue.push_back({x,y+1,s+1});
                queue.push_back({x+1,y,s+1});
                queue.push_back({x-1,y,s+1});
                queue.push_back({x,y-1,s+1});
            }
        }
    }
    return ans;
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