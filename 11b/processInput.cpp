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
    std::ifstream file("input_real");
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

void writeToFile(vector<string>& output,const string& fileName = "output"){
    std::ofstream file(fileName);

    for (const auto& line : output) {
        file << line << '\n';
    }
    file.close();
}

vector<string> separateOnSpaces(string& s){
    vector<string> ans{""};
    for(char c:s){
        if(c==' ')ans.push_back("");
        else ans.back().push_back(c);
    }
    return ans;
}



struct Operation{
    bool isAddition; //then acc+A else A-acc
    ll constant;
    bool isConditional;
    bool isConditionGreaterThan=false; //then > else <
    ll conditionConstant=-1;

    Operation(vector<string>& tokens){
        if(tokens[3]=="+"){
            isAddition=true;
            constant=stoll(tokens[4]);
        }
        else{
            isAddition=false;
            constant=stoll(tokens[2]);
        }
        if(tokens.size()<6)isConditional=false;
        else{
            isConditional=true;
            if(tokens[7]==">")isConditionGreaterThan=true;
            else isConditionGreaterThan=false;
            conditionConstant=stoll(tokens[8]);
        }
    }
    string reconstruct_line(){
        string ans="acc = ";
        if(isAddition){
            ans+= "acc + ";
            ans+=to_string(constant);
        }else{
            ans+=to_string(constant);
            ans+= " - acc";
        }
        if(isConditional){
            if(isConditionGreaterThan){
                ans+= " if acc > ";
                ans+=to_string(conditionConstant);
            }else{
                ans+= " if acc < ";
                ans+=to_string(conditionConstant);
            }
        }
        return ans;
    }
};



ll udnoOp(Operation& op,ll n){
    if(op.isAddition)return n-op.constant;
    else{
        n-=op.constant;
        n*=-1;

        //equal to 
        //n*=-1;
        //n+=op.constant;
        return n;
    }
}

bool meetsCondition(Operation& op,ll n){
    if(op.isConditional==false)return true;
    if(op.isConditionGreaterThan        and n>op.conditionConstant)return true;
    if(op.isConditionGreaterThan==false and n<op.conditionConstant)return true;
    return false;
}

int main(){

    auto start = std::chrono::high_resolution_clock::now();
    vector<string> input = grabInput();

    reverse(input.begin(),input.end());

    vector<Operation> originalOperations;
    for(auto& line:input){
        vector<string> tokens=separateOnSpaces(line);
        originalOperations.push_back(Operation(tokens));
    }

    vector<Operation> operations;


    for(int i=0;i<originalOperations.size();i++){
        Operation& operation=originalOperations[i];
        if(i==0 or operation.isConditional or operations.back().isConditional){
            operations.push_back(operation);
            continue;
        }else{
            auto& otherOp=operations.back();
            if(otherOp.isAddition){
                otherOp.constant+= operation.constant;
                otherOp.isAddition=operation.isAddition;
            }else{
                if(operation.isAddition){
                    otherOp.constant-=operation.constant;
                }else{
                    otherOp.constant-=operation.constant;
                    otherOp.isAddition=true;
                }
            }
        }
    }




    while(operations.back().isConditional==false){
        operations.pop_back();
    }




    reverse(operations.begin(),operations.end());
    vector<string> output;
    for(auto& op:operations){
        output.push_back(op.reconstruct_line());
    }

    for(auto& l:output){
        cout<<l<<"\n";
    }

    writeToFile(output);

    cout<<"\n in total "<<output.size()<<" lines\n";
    auto end = std::chrono::high_resolution_clock::now();
    std::cout<< "Took " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() <<" microseconds\n";
    return 0;
}