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


void parseLine(string& line,map<int,vector<int>>& neighbours){
    int key=0;
    vector<int> vals;
    for(char c:line){
        if(c=='-' or c==',')vals.push_back(0);
        else if(vals.size()){
            int& val=vals.back();
            val*=10;
            val+=c-'0';
        }else{
            key*=10;
            key+=c-'0';
        }
    }
    for(int n:vals){
        neighbours[n].push_back(key);
        neighbours[key].push_back(n);
    }
}
vector<int> borderWalk(set<int>& corners,set<int>& edges,map<int,vector<int>> neighbours){
    auto begin_node=*corners.begin();
    vector<int> ans{begin_node};
    corners.erase(begin_node);

    tryAgain:
    for(int n:neighbours[ans.back()]){
        if(corners.contains(n) or edges.contains(n)){
            corners.erase(n);
            edges.erase(n);
            ans.push_back(n);
            goto tryAgain;
        }
    }
    return ans;
}
pair<int,int> borderWalkToCoords(int i,int side){
    if(i<side)return {0,i};
    i-=(side-1);
    if(i<side)return {i,side-1};
    i-=(side-1);
    if(i<side)return {side-1,side-1-i};
    i-=(side-1);
    if(i<side)return {side-1-i,0};
    throw;
}

vector<int> commonValues(vector<int>& vec1,vector<int>& vec2){
    std::map<int,int> map;
    for(int n:vec1)map[n]++;
    for(int n:vec2)map[n]++;
    vector<int> ans;
    for(auto& [a,b]:map){
        if(b==2)ans.push_back(a);
    }
    return ans;
}

void flip(vector<vector<int>>& grid){
    for(int i=0;i<grid.size();i++){
        for(int j=i+1;j<grid.size();j++){
            swap(grid[i][j],grid[j][i]);
        }
    }
}

string requiresTransaltionOnly(vector<vector<int>>& grid){
    int x1,x2,x3,x2026,y1,y2,y3,y2026;
    for(int i=0;i<grid.size();i++){
        for(int j=0;j<grid.size();j++){
            if(grid[i][j]==1)x1=i,y1=j;
            if(grid[i][j]==2)x2=i,y2=j;
            if(grid[i][j]==3)x3=i,y3=j;
            if(grid[i][j]==2026)x2026=i,y2026=j;
        }
    }
    std::cout<<x1<<":"<<y1<<" , "<<x2<<":"<<y2<<" , "<<x3<<":"<<y3<<" , "<<x2026<<":"<<y2026<<"\n\n";
    int dx=x1-47;
    int dy=y1-30;
    if(dx==x2-29 and dx==x3-56 and dy==y2-59 and dy==y3-35){
        return to_string(x2026-dx)+","+to_string(y2026-dy);
    }
    return "";
}

void rotare90(vector<vector<int>>& grid){
    vector<vector<int>>rotated= grid;
    for(int i=0;i<grid.size();i++){
        for(int j=0;j<grid.size();j++){
            rotated[grid.size()-1-j][i]=grid[i][j];
        }
    }
    grid=rotated;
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

    map<int,vector<int>> neighbours;    
    for(auto& line:input){
        parseLine(line,neighbours);
    }
    int side=sqrt(neighbours.size());
    vector<vector<int>> grid(side,vector<int>(side,-1));

    set<int> corners;
    set<int> edges;
    std::set<int> used;

    for(auto& [node,vec]:neighbours){
        if(vec.size()==2)corners.insert(node);
        else if(vec.size()==3)edges.insert(node);
    }

    for(int n:corners)used.insert(n);
    for(int n:edges)used.insert(n);


    vector<int> border = borderWalk(corners,edges,neighbours);

    for(int i=0;i<border.size();i++){
        int n=border[i];
        auto [y,x] = borderWalkToCoords(i,side);
        grid[y][x]=n;
    }

    for(int i=1;i<grid.size()-1;i++){
        for(int j=1;j<grid[0].size()-1;j++){
            
            vector<int> candidates = commonValues(neighbours[grid[i-1][j]],neighbours[grid[i][j-1]]);
            for(int n:candidates){
                if(used.contains(n))continue;
                else{
                    used.insert(n);
                    grid[i][j]=n;
                }
            }
        }
    }





    // for(auto l:grid){
    //     for(int m:l){
    //         std::cout<<m<<"\t";
    //     }
    //     std::cout<<"\n";
    // }


    string ans="";
    for(int k=0;k<4;k++){
        string translation = requiresTransaltionOnly(grid);
        if(translation.size()){
            ans=translation;
            break;
        }
        flip(grid);
        translation = requiresTransaltionOnly(grid);
        if(translation.size()){
            ans=translation;
            break;
        }
        flip(grid);
        rotare90(grid);
    }



    //3 - 0,>1<,2
    //5 - 0,1,>2<,3,4

    std::cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}