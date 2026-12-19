#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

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


struct Cell{
    bool N_open=true;
    bool E_open=true;
    bool S_open=true;
    bool W_open=true;

    bool N_forcedOpen=false;
    bool E_forcedOpen=false;
    bool S_forcedOpen=false;
    bool W_forcedOpen=false;

    bool done=false;

    void isFinished(){
        int openSum=0;
        openSum+=N_open;
        openSum+=E_open;
        openSum+=S_open;
        openSum+=W_open;

        int forcedOpenSum=0;

        forcedOpenSum += N_forcedOpen;
        forcedOpenSum += E_forcedOpen;
        forcedOpenSum += S_forcedOpen;
        forcedOpenSum += W_forcedOpen;

        if(openSum==0 or openSum==2){
            done=true;
            return;
        }
        if(forcedOpenSum==2){
            N_open=N_forcedOpen;
            E_open=E_forcedOpen;
            S_open=S_forcedOpen;
            W_open=W_forcedOpen;
            done=true;
            return;
        }
        
    }

    char identifyChar(){
        if(N_open==false and E_open==false and S_open==false and W_open==false)return '#';
        if(N_open==true and E_open==true and S_open==false and W_open==false)return 'L';
        if(N_open==false and E_open==true and S_open==true and W_open==false)return 'F';
        if(N_open==false and E_open==false and S_open==true and W_open==true)return '7';
        if(N_open==true and E_open==false and S_open==false and W_open==true)return 'J';
        if(N_open==true and E_open==false and S_open==true and W_open==false)return '|';
        if(N_open==false and E_open==true and S_open==false and W_open==true)return '-';
        return '.';
    }

};

void tryPushNeighbours(vector<pair<int,int>>& toCheck,vector<vector<Cell>>& grid,int I,int J){
    if(I>0)toCheck.push_back({I-1,J});
    if(I+1<(int)grid.size())toCheck.push_back({I+1,J});
    if(J>0)toCheck.push_back({I,J-1});
    if(J+1<(int)grid[0].size())toCheck.push_back({I,J+1});
}

void tryInfluence(vector<vector<Cell>>& grid,int i,int j){
    Cell& cell=grid[i][j];
    if(i>0){
        Cell& neighbour=grid[i-1][j]; 
        if(cell.N_open==true)neighbour.S_forcedOpen=true;
        else neighbour.S_open=false;
    }
    if(i+1<(int)grid.size()){
        Cell& neighbour=grid[i+1][j]; 
        if(cell.S_open==true)neighbour.N_forcedOpen=true;
        else neighbour.N_open=false;        
    }
    if(j>0){
        Cell& neighbour=grid[i][j-1]; 
        if(cell.W_open==true)neighbour.E_forcedOpen=true;
        else neighbour.E_open=false;      
    }
    if(j+1<(int)grid[0].size()){
        Cell& neighbour=grid[i][j+1]; 
        if(cell.E_open==true)neighbour.W_forcedOpen=true;
        else neighbour.W_open=false;    
    }
}

ll printTime(char c,int i,int j){
    ll mult=1+i+(1000*j);
    switch (c)
    {
    case '|':
        return 2*mult;
    case '-':
        return 3*mult;
    case 'F':
        return 5*mult;
    case '7':
        return 7*mult;
    case 'L':
        return 11*mult;
    case 'J':
        return 13*mult;
    case '.':
        return 0;
    case '#':
        return 0;
    default:
        throw;
    }
}

vector<vector<Cell>> initiateGrid(vector<string>& input){
    vector<vector<Cell>> grid(input.size(),vector<Cell>(input[0].size()));
    for(auto& cell:grid[0])cell.N_open=false;
    for(auto& cell:grid.back())cell.S_open=false;
    for(size_t i=0;i<grid.size();i++){
        grid[i][0].W_open=false;
        grid[i].back().E_open=false;
    }
    for(size_t i=0;i<grid.size();i++){
        for(size_t j=0;j<grid[0].size();j++){
            char& character=input[i][j];
            Cell& cell=grid[i][j];
            if(character=='#'){
                cell.N_open=false;
                cell.E_open=false;
                cell.S_open=false;
                cell.W_open=false;
            }else if(character=='F'){
                cell.N_open=false;
                cell.E_open=true;
                cell.S_open=true;
                cell.W_open=false;
            }else if(character=='7'){
                cell.N_open=false;
                cell.E_open=false;
                cell.S_open=true;
                cell.W_open=true;
            }else if(character=='L'){
                cell.N_open=true;
                cell.E_open=true;
                cell.S_open=false;
                cell.W_open=false;
            }else if(character=='J'){
                cell.N_open=true;
                cell.E_open=false;
                cell.S_open=false;
                cell.W_open=true;
            }else if(character=='-'){
                cell.N_open=false;
                cell.E_open=true;
                cell.S_open=false;
                cell.W_open=true;
            }else if(character=='|'){
                cell.N_open=true;
                cell.E_open=false;
                cell.S_open=true;
                cell.W_open=false;
            }
        }
    }
    return grid;
}

vector<pair<int,int>> fillToCheck(vector<vector<Cell>>& grid){
    vector<pair<int,int>> toCheck;
    for(size_t i=0;i<grid.size();i++){
        for(size_t j=0;j<grid[0].size();j++){
            toCheck.push_back({i,j});
        }
    }
    return toCheck;
}

void initialApproach(vector<vector<Cell>>& grid){
    vector<pair<int,int>> toCheck = fillToCheck(grid);
    
    while(toCheck.size()){
        auto [I,J]=toCheck.back();
        toCheck.pop_back();
        auto& cell=grid[I][J];
        if(cell.done)continue;
        cell.isFinished();
        if(cell.done){
            tryInfluence(grid,I,J);
            tryPushNeighbours(toCheck,grid,I,J);
        }
    }
}

ll getAnsAndUpdateInput(vector<vector<Cell>>& grid,vector<string>& input){
    ll ans=0;

    for(size_t i=0;i<grid.size();i++){
        for(size_t j=0;j<grid[0].size();j++){
            char& c= input[i][j];
            Cell& cell = grid[i][j];
            c=cell.identifyChar();
            ll pt = printTime(c,i,j);
            ans+=pt;
        }
    }
    return ans;
}

struct DSU{
    std::map<pair<int,int>,pair<int,int>> parent;
    pair<int,int> find(pair<int,int> n){
        if(parent.contains(n)){
            if(parent[n]==n)return n;
            parent[n]=parent[parent[n]];
            return find(parent[n]);
        }else{
            parent[n]=n;
            return n;
        }
    }
    bool unite(pair<int,int> a,pair<int,int> b){
        auto pa=find(a);
        auto pb=find(b);
        if(pa==pb)return false;
        parent[pa]=pb;
        return true;
    }
};

void DSUApproach(vector<vector<Cell>>& grid){
    DSU dsu;
    for(size_t i=0;i<grid.size();i++){
        for(size_t j=0;j<grid[0].size();j++){
            Cell& cell=grid[i][j];
            if(cell.done){
                if(cell.N_open)dsu.unite({i,j},{i-1,j});
                if(cell.E_open)dsu.unite({i,j},{i,j+1});
                if(cell.S_open)dsu.unite({i,j},{i+1,j});
                if(cell.W_open)dsu.unite({i,j},{i,j-1});
            }
        }
    }
    for(size_t i=0;i<grid.size()-1;i++){
        for(size_t j=0;j<grid[0].size();j++){
            Cell& cellN=grid[i][j];
            Cell& cellS=grid[i+1][j];
            if(cellN.done==false and cellS.done==false and dsu.find({i,j})==dsu.find({i+1,j})){
                cellN.S_open=false;
                cellS.N_open=false;
            }
        }
    }
    for(size_t i=0;i<grid.size();i++){
        for(size_t j=0;j<grid[0].size()-1;j++){
            Cell& cellW=grid[i][j];
            Cell& cellE=grid[i][j+1];
            if(cellW.done==false and cellE.done==false and dsu.find({i,j})==dsu.find({i,j+1})){
                cellW.E_open=false;
                cellE.W_open=false;
            }
        }
    }
}

void printMaze(vector<string> maze){
    cout<<"\n\n";
    for(auto& line:maze){
        for(char c:line){
            switch (c)
            {
            case '7':
                std::cout << "\u2510";
                break;
            case 'L':
                std::cout << "\u2514";
                break;
            case 'F':
                std::cout << "\u250C";
                break;
            case 'J':
                std::cout << "\u2518";
                break;
            case '|':
                std::cout << "\u2502";
                break;
            case '-':
                std::cout << "\u2500";
                break;
            case '#':
                cout<<c;
                break;
            default:
                std::cout << "\uFFFD";
                break;
            }
        }
        cout<<"\n";
    }
}

int main(){
    vector<string> input = grabInput();

    vector<vector<Cell>> grid = initiateGrid(input);




    ll dotsPrevious=0;
    for(string& s:input){
        for(char c:s)if(c=='.')dotsPrevious++;
    }

    cout<<"\n\nDotst at the beggining: "<<dotsPrevious<<"\n";

    while(true){
        initialApproach(grid);
        DSUApproach(grid);

        getAnsAndUpdateInput(grid,input);
        ll currentDots=0;
        for(string& s:input){
            for(char c:s)if(c=='.')currentDots++;
        }
        if(dotsPrevious==currentDots){
            break;
        }else{
            cout<<"dots after a pass: "<<currentDots<<"\n";
            dotsPrevious=currentDots;
        }

    }

    ll ans=getAnsAndUpdateInput(grid,input);

    printMaze(input);


    std::cout<<"\n\n>>>> "<<ans<<" <<<\n\n";

    return 0;
}