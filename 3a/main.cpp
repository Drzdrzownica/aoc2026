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

    auto& grid=input;
    long long ans=0;
    for(int i=0;i<grid.size();i++){
        for(int j=0;j<grid[0].size();j++){
            if(grid[i][j]!='#')continue;
            for(int sideLength=1;sideLength<input.size();sideLength++){
                if(i+sideLength>=grid.size())break;
                if(j+sideLength>=grid[0].size())break;
                if(
                    grid[i+sideLength][j+sideLength]=='#' and
                    grid[i+sideLength][j]=='#' and
                    grid[i][j+sideLength]=='#'
                )ans++;
            }
        }
    }




    cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}