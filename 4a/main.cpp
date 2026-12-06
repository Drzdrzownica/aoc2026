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


bool isInstructionCorrect(string& line,string instruction){
    for(int i=instruction.size();i<line.size();i++){
        if(line[i]==instruction[i%instruction.size()])continue;
        else if(line[i]=='?')continue;
        else if(instruction[i%instruction.size()]=='?'){
            instruction[i%instruction.size()]=line[i];
            continue;
        }else return false;
    }
    return true;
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

    long long ans=0;

    for(auto& line:input){
        string instruction;
        for(int i=0;true;i++){
            instruction+=line[i];
            if(isInstructionCorrect(line,instruction)){
                ans+=instruction.size();
                break;
            }
        }
    }


    cout<<"\n\n>>> " << ans << " <<<\n\n";

    return 0;
}