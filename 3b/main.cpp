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

int main(){
    vector<string> input = grabInput();

    //pun intended, because this technically both is and isn't a hash set.
        //I probably should avoid puns like that because now, looking at the code sometime later I got quite confused, but I wasn't planning on looking at it again back then
    std::set<pair<int,int>> hashSet;
    std::vector<pair<int,int>> hashVector;

    auto& grid=input;
    for(size_t i=0;i<grid.size();i++){
        for(size_t j=0;j<grid[0].size();j++){
            if(grid[i][j]=='#'){
                hashVector.push_back({i,j});
                hashSet.insert({i,j});
            }
        }
    }

    long long ans=0;
    for(size_t i=0;i<hashVector.size();i++){
        for(size_t j=i+1;j<hashVector.size();j++){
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
    cout<<"\n\nanswer: >>> " << ans << " <<<\n\n";

    return 0;
}