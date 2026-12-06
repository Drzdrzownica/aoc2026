#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <cmath>
#include <map>

typedef long long ll;
using namespace std;

bool isNumber(char c){
    return (c>='0' and c<='9');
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

    //pun intended, because this technically both is and isn't a hash set 
    std::set<pair<int,int>> hashSet;
    std::vector<pair<int,int>> hashVector;

    auto& grid=input;
    for(int i=0;i<grid.size();i++){
        for(int j=0;j<grid[0].size();j++){
            if(grid[i][j]=='#'){
                hashVector.push_back({i,j});
                hashSet.insert({i,j});
            }
        }
    }

    long long ans=0;
    for(int i=0;i<hashVector.size();i++){
        for(int j=i+1;j<hashVector.size();j++){
            auto [x1,y1]=hashVector[i];
            auto [x2,y2]=hashVector[j];
            int deltaX=x2-x1;
            int deltaY=y2-y1;
            {
                int x3=x1+deltaY;
                int y3=y1-deltaX;

                int x4=x2+deltaY;
                int y4=y2-deltaX;

                if(hashSet.contains({x3,y3}) and hashSet.contains({x4,y4})){
                    ans++;
                }
            }
            {
                int x3=x1-deltaY;
                int y3=y1+deltaX;

                int x4=x2-deltaY;
                int y4=y2+deltaX;

                if(hashSet.contains({x3,y3}) and hashSet.contains({x4,y4})){
                    ans++;
                }
            }
        }
    }

    
    //cout<<"\n\n<<< " << ans << " >>>\n\n";
    ans/=4;
    cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}