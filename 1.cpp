#include <bits/stdc++.h>
using namespace std;

struct PuzzleState {
    array<int,9> tiles;
    int blank;
    string serialize() const {
        string s;
        for(int x: tiles) s += char('0'+x);
        return s;
    }
    bool operator==(const PuzzleState &o) const { return tiles == o.tiles; }
};

vector<pair<int,int>> dirs = {{-1,0},{1,0},{0,-1},{0,1}};
vector<string> dirName = {"Up","Down","Left","Right"};

bool valid(int r,int c){ return r>=0 && r<3 && c>=0 && c<3; }

vector<pair<PuzzleState,string>> expand(const PuzzleState &s){
    vector<pair<PuzzleState,string>> res;
    int br = s.blank/3, bc = s.blank%3;
    for(int i=0;i<4;i++){
        int nr=br+dirs[i].first, nc=bc+dirs[i].second;
        if(!valid(nr,nc)) continue;
        PuzzleState ns=s;
        int np=nr*3+nc;
        swap(ns.tiles[np], ns.tiles[s.blank]);
        ns.blank=np;
        res.push_back({ns, dirName[i]});
    }
    return res;
}

bool isGoal(const PuzzleState &a, const PuzzleState &b){ return a.tiles==b.tiles; }

void printState(const PuzzleState &s){
    for(int i=0;i<9;i++){
        if(i%3==0) cout<<"\n";
        cout<<s.tiles[i]<<" ";
    }
    cout<<"\n";
}

void bfs(const PuzzleState &start, const PuzzleState &goal){
    queue<pair<PuzzleState,vector<string>>> q;
    unordered_set<string> vis;
    q.push({start,{}});
    vis.insert(start.serialize());
    while(!q.empty()){
        auto [cur,path] = q.front(); q.pop();
        if(isGoal(cur,goal)){
            cout<<"Goal found in "<<path.size()<<" moves:\n";
            for(string m:path) cout<<m<<" ";
            cout<<"\nFinal state:"; printState(cur);
            return;
        }
        for(auto &ch: expand(cur)){
            if(!vis.count(ch.first.serialize())){
                vis.insert(ch.first.serialize());
                auto np = path;
                np.push_back(ch.second);
                q.push({ch.first,np});
            }
        }
    }
    cout<<"No solution found.\n";
}

void dfs(const PuzzleState &start, const PuzzleState &goal, int limit){
    stack<pair<PuzzleState,vector<string>>> st;
    unordered_set<string> vis;
    st.push({start,{}});
    while(!st.empty()){
        auto [cur,path] = st.top(); st.pop();
        if(vis.count(cur.serialize())) continue;
        vis.insert(cur.serialize());
        if(isGoal(cur,goal)){
            cout<<"Goal found in "<<path.size()<<" moves:\n";
            for(string m:path) cout<<m<<" ";
            cout<<"\nFinal state:"; printState(cur);
            return;
        }
        if(path.size()>=limit) continue;
        auto children = expand(cur);
        for(int i=(int)children.size()-1;i>=0;--i){
            auto np=path;
            np.push_back(children[i].second);
            st.push({children[i].first,np});
        }
    }
    cout<<"No solution (depth limit).\n";
}

int main(){
    PuzzleState start{{1,2,3,4,0,6,7,5,8},4}, goal{{1,2,3,4,5,6,7,8,0},8};
    cout<<"Start:"; printState(start);
    cout<<"Goal:"; printState(goal);
    cout<<"\n1) BFS\n2) DFS\nChoice: ";
    int ch; cin>>ch;
    if(ch==1) bfs(start,goal);
    else {
        int lim; cout<<"Depth limit: "; cin>>lim;
        dfs(start,goal,lim);
    }
}
