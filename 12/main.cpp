#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <chrono>
#include <unordered_map>
#include <future>
#include <queue>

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

enum Dir{N,E,S,W};

Dir oppositeDirection(Dir n){
    if(n==N)return S;
    if(n==E)return W;
    if(n==S)return N;
    if(n==W)return E;
    throw;
}

struct DoorDistance{
    Dir dir;
    ll number;
    ll dist;
    auto operator<=>(const DoorDistance&) const = default;
};

struct Room{
    std::unordered_map<ll,vector<DoorDistance>> NDoors;
    std::unordered_map<ll,vector<DoorDistance>> EDoors;
    std::unordered_map<ll,vector<DoorDistance>> SDoors;
    std::unordered_map<ll,vector<DoorDistance>> WDoors;
};

vector<DoorDistance> baseReachable(const vector<string>& _map,size_t fromI,size_t fromJ){
    vector<DoorDistance> ans;
    std::set<pair<int,int>> visited;
    std::vector<tuple<size_t,size_t,ll>> IJDist;
    IJDist.push_back({fromI,fromJ,0});
    visited.insert({fromI,fromJ});

    for(size_t i=0;i<IJDist.size();i++){
        auto [I,J,Dis]=IJDist[i];
        if(I>0 and _map[I-1][J]=='.' and visited.contains({I-1,J})==false){
            if(I-1==0){
                ans.push_back({N,0,Dis+1});
            }else{
                visited.insert({I-1,J});
                IJDist.push_back({I-1,J,Dis+1});
            }
        }

        if(I+1<_map.size() and _map[I+1][J]=='.' and visited.contains({I+1,J})==false){
            if(I+1==_map.size()-1){
                ans.push_back({S,0,Dis+1});
            }else{
                visited.insert({I+1,J});
                IJDist.push_back({I+1,J,Dis+1});
            }
        }

        if(J>0 and _map[I][J-1]=='.' and visited.contains({I,J-1})==false){
            if(J-1==0){
                ans.push_back({W,0,Dis+1});
            }else{
                visited.insert({I,J-1});
                IJDist.push_back({I,J-1,Dis+1});
            }
        }

        if(J+1<_map[0].size() and _map[I][J+1]=='.' and visited.contains({I,J+1})==false){
            if(J+1==_map[0].size()-1){
                ans.push_back({E,0,Dis+1});
            }else{
                visited.insert({I,J+1});
                IJDist.push_back({I,J+1,Dis+1});
            }
        }

    }
    return ans;
}

std::unordered_map<char,Room> baseExpansions(std::unordered_map<char,vector<string>>& maps){
    std::unordered_map<char,Room> ans;
    for(auto& [name,_map]:maps){
        Room currentRoom;

        currentRoom.NDoors[0]=(baseReachable(_map,0,(_map[0].size()/2)));
        currentRoom.SDoors[0]=(baseReachable(_map,_map.size()-1,(_map[0].size()/2)));
        currentRoom.WDoors[0]=(baseReachable(_map,(_map.size()/2),0));
        currentRoom.EDoors[0]=(baseReachable(_map,(_map.size()/2),_map[0].size()-1));
        ans[name]=currentRoom;
    }
    return ans;
};

struct DoorId{
    Dir dir;
    ll doorNumber;
    size_t i;
    size_t j;
    auto operator<=>(const DoorId&) const = default;
};


vector<DoorDistance> expandedReachable(const DoorId& startingDoor,const vector<string>& _map,std::unordered_map<char,Room>& oldMaps,ll oldSideSize,ll newSideMult){
    vector<DoorDistance> ans;

    std::set<DoorId> visited;
    std::priority_queue<pair<ll,DoorId>,vector<pair<ll,DoorId>>,std::greater<pair<ll,DoorId>>> pq;
    pq.push({0,startingDoor});
    while(pq.size()){
        const auto [distance,currentId]=pq.top();
        pq.pop();
        if(visited.contains(currentId))continue;
        visited.insert(currentId);
        char positionType=_map[currentId.i][currentId.j];

        if(currentId.dir==N){
            for(const auto& doorDistance:oldMaps[positionType].NDoors[currentId.doorNumber]){
                DoorId inserting{doorDistance.dir,doorDistance.number,currentId.i,currentId.j};
                pq.push({doorDistance.dist+distance,inserting});
            }
            if(currentId.i>0){
                DoorId inserting{oppositeDirection(N),currentId.doorNumber,currentId.i-1,currentId.j};
                if(visited.contains(inserting)==false)pq.push({distance+1,inserting});
            }
        }

        if(currentId.dir==S){
            for(const auto& doorDistance:oldMaps[positionType].SDoors[currentId.doorNumber]){
                DoorId inserting{doorDistance.dir,doorDistance.number,currentId.i,currentId.j};
                if(visited.contains(inserting)==false)pq.push({doorDistance.dist+distance,inserting});
            }
            if(currentId.i+1<newSideMult){
                DoorId inserting{oppositeDirection(S),currentId.doorNumber,currentId.i+1,currentId.j};
                if(visited.contains(inserting)==false)pq.push({distance+1,inserting});
            }
        }

        if(currentId.dir==W){
            for(const auto& doorDistance:oldMaps[positionType].WDoors[currentId.doorNumber]){
                DoorId inserting{doorDistance.dir,doorDistance.number,currentId.i,currentId.j};
                if(visited.contains(inserting)==false)pq.push({doorDistance.dist+distance,inserting});
            }
            if(currentId.j>0){
                DoorId inserting{oppositeDirection(W),currentId.doorNumber,currentId.i,currentId.j-1};
                if(visited.contains(inserting)==false)pq.push({distance+1,inserting});
            }
        }

        if(currentId.dir==E){
            for(const auto& doorDistance:oldMaps[positionType].EDoors[currentId.doorNumber]){
                DoorId inserting{doorDistance.dir,doorDistance.number,currentId.i,currentId.j};
                if(visited.contains(inserting)==false)pq.push({doorDistance.dist+distance,inserting});
            }
            if(currentId.j+1<newSideMult){
                DoorId inserting{oppositeDirection(E),currentId.doorNumber,currentId.i,currentId.j+1};
                if(visited.contains(inserting)==false)pq.push({distance+1,inserting});
            }
        }

        if(currentId==startingDoor)continue;
        if(
            (currentId.dir==N and currentId.i==0) or
            (currentId.dir==S and currentId.i==newSideMult-1) or
            (currentId.dir==W and currentId.j==0) or
            (currentId.dir==E and currentId.j==newSideMult-1)
        ){
            //the use of offset here is a bit hacky
            ll offset;
            if(currentId.i==0 or  currentId.j==0){
                offset=max(currentId.i,currentId.j)*oldSideSize;
            }else{
                offset=min(currentId.i,currentId.j)*oldSideSize;
            }
            ans.push_back({currentId.dir, offset + currentId.doorNumber ,distance});
        }
    }
    return ans;
}

std::unordered_map<char,Room> expand(std::unordered_map<char,Room>& oldMaps,std::unordered_map<char,vector<string>>& expansionMaps,ll oldSideSize,ll newSideMult){
    std::unordered_map<char,Room> ans;
    for(auto& [name,expansionMap]:expansionMaps){
        Room currentRoom;

        //from North doors
        for(size_t j=0;j<expansionMap.size();j++){
            const size_t i=0;
            char startingRoomName=expansionMap[i][j];
            Room startingRoom=oldMaps[startingRoomName];
            for(auto& [doorNumber,leedsTo]:startingRoom.NDoors){

                DoorId startingDoor{N,doorNumber,i,j};
                ll globalNumber=j*oldSideSize+doorNumber;
                auto temp=(expandedReachable(startingDoor,expansionMaps[name],oldMaps,oldSideSize,newSideMult));
                if(temp.size())currentRoom.NDoors[globalNumber]=temp;
            }
        }

        //from South doors
        for(size_t j=0;j<expansionMap.size();j++){
            const size_t i=newSideMult-1;
            char startingRoomName=expansionMap[i][j];
            Room startingRoom=oldMaps[startingRoomName];
            for(auto& [doorNumber,leedsTo]:startingRoom.SDoors){
                DoorId startingDoor{S,doorNumber,i,j};
                ll globalNumber=j*oldSideSize+doorNumber;
                auto temp=(expandedReachable(startingDoor,expansionMaps[name],oldMaps,oldSideSize,newSideMult));
                if(temp.size())currentRoom.SDoors[globalNumber]=temp;
            }
        }


        //from West doors
        for(size_t i=0;i<expansionMap.size();i++){
            const size_t j=0;
            char startingRoomName=expansionMap[i][j];
            Room startingRoom=oldMaps[startingRoomName];
            for(auto& [doorNumber,leedsTo]:startingRoom.WDoors){
                DoorId startingDoor{W,doorNumber,i,j};
                ll globalNumber=i*oldSideSize+doorNumber;
                auto temp=(expandedReachable(startingDoor,expansionMaps[name],oldMaps,oldSideSize,newSideMult));
                if(temp.size())currentRoom.WDoors[globalNumber]=temp;
            }
        }

        //from East doors
        for(size_t i=0;i<expansionMap.size();i++){
            const size_t j=newSideMult-1;
            char startingRoomName=expansionMap[i][j];
            Room startingRoom=oldMaps[startingRoomName];
            for(auto& [doorNumber,leedsTo]:startingRoom.EDoors){
                DoorId startingDoor{E,doorNumber,i,j};
                ll globalNumber=i*oldSideSize+doorNumber;
                auto temp=(expandedReachable(startingDoor,expansionMaps[name],oldMaps,oldSideSize,newSideMult));
                if(temp.size())currentRoom.EDoors[globalNumber]=temp;
            }
        }
        
        
        ans[name]=currentRoom;
    }
    return ans;
}

int main(){

    auto start = std::chrono::high_resolution_clock::now();
    vector<string> input = grabInput();


    string keys;
    vector<vector<string>> maps;
    for(string& line:input){
        if(line.size()==0){
            if(maps.size()==0 or maps.back().size()!=0){
                maps.push_back({});
            }
        }else{
            if(line.back()==':'){
                line.pop_back();
                line.pop_back();
                keys+=line.back();
            }else{
                maps.back().push_back(line);
            }
        }
    }


    std::unordered_map<char,vector<string>> expansionMaps;
    std::unordered_map<char,vector<string>> baseMaps;

    for(size_t i=0;i<keys.size();i++){
        expansionMaps[keys[i]]=maps[i*2];
        baseMaps[keys[i]]=maps[i*2+1];
    }

    
    
    std::vector<std::unordered_map<char,Room>> expansionRoom(10);
    

    expansionRoom[0]=baseExpansions(baseMaps);
    ll oldSideSize=1;
    
    ll newSideMult=expansionMaps['T'].size();
    for(size_t i=1;i<expansionRoom.size();i++){
        expansionRoom[i]=expand(expansionRoom[i-1],expansionMaps,oldSideSize,newSideMult);
        oldSideSize*=newSideMult;
    }

    Room finalRoom=expansionRoom.back()['T'];

    ll ans=LONG_LONG_MAX;

    for(auto [startingDoor,doorSet]:finalRoom.WDoors){
        for(DoorDistance& doorDistance:doorSet){
            if(doorDistance.dir==E){
                ans=min(ans,doorDistance.dist);
            }
        }
    }


    auto end = std::chrono::high_resolution_clock::now();
    std::cout<<"\nAnswer: " <<ans<< " Code took: "<<std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() <<" milliseconds to run\n";
    return 0;
}