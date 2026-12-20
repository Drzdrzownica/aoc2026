#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

typedef long long ll;
using namespace std;

bool isNumber(char c){
    return (c>='0' and c<='9');
}

vector<long long> getLongsArrayFromString(const string& s){
    vector<long long> ans{};
    long long num=0;
    for(size_t i=0;i<s.size();i++){
        char c=s[i];
        if(isNumber(c)){
            num*=10;
            num+=c-'0';
            if(i+1==s.size() or isNumber(s[i+1])==false){
                ans.push_back(num);
                num=0;
            }
        }
    }
    return ans;
}

vector<int> transform(string& s){
    vector<int> ans;
    for(char c:s){
        if(c=='r')ans.push_back(0);
        if(c=='o')ans.push_back(1);
        if(c=='y')ans.push_back(2);
        if(c=='g')ans.push_back(3);
        if(c=='b')ans.push_back(4);
        if(c=='v')ans.push_back(5);
    }
    return ans;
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

//a hacky way of sorting into a non-increasing sequence, except putting the 0s in the front.
void reorder(vector<int>& transformedInput){
    for(int& n:transformedInput){
        if(n==0)n=5;
        else n--;
    }
    sort(transformedInput.begin(),transformedInput.end());
    reverse(transformedInput.begin(),transformedInput.end());
    for(int& n:transformedInput){
        if(n==5)n=0;
        else n++;
    }
}
int main(){

    vector<string> input = grabInput();

    vector<int> transformedInput=transform(input[0]);

    reorder(transformedInput);

    long long ans=0;

    int pos=0;
    for(int n:transformedInput){
        if(n>pos)pos=n;
        else{
            ans+=6;
            pos=n;
        }
        // cout<<pos+ans<<"\n";
    }
    ans+=pos;
    cout<<"\n\nanswer: >>> " << ans << " <<<\n\n";

    return 0;
}