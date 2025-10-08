#include <bits/stdc++.h>
using namespace std;

struct Pos{int r,c;};
struct Node{
    int f,g; Pos p;
    bool operator>(const Node&o)const{return f>o.f;}
};
int manhattan(Pos a,Pos b){return abs(a.r-b.r)+abs(a.c-b.c);}

vector<Pos> astar(const vector<vector<int>>&grid,Pos s,Pos g){
    int R=grid.size(),C=grid[0].size();
    const int INF=1e9;
    vector<vector<int>> cost(R,vector<int>(C,INF));
    vector<vector<Pos>> par(R,vector<Pos>(C,{-1,-1}));
    priority_queue<Node,vector<Node>,greater<Node>> pq;
    cost[s.r][s.c]=0;
    pq.push({manhattan(s,g),0,s});
    vector<pair<int,int>> dir={{1,0},{-1,0},{0,1},{0,-1}};
    while(!pq.empty()){
        auto cur=pq.top();pq.pop();
        if(cur.p.r==g.r && cur.p.c==g.c){
            vector<Pos> path;
            for(Pos t=g;t.r!=-1;t=par[t.r][t.c]) path.push_back(t);
            reverse(path.begin(),path.end());
            return path;
        }
        if(cur.g!=cost[cur.p.r][cur.p.c]) continue;
        for(auto [dr,dc]:dir){
            int nr=cur.p.r+dr,nc=cur.p.c+dc;
            if(nr<0||nc<0||nr>=R||nc>=C||grid[nr][nc]==1) continue;
            int ng=cur.g+1;
            if(ng<cost[nr][nc]){
                cost[nr][nc]=ng;
                par[nr][nc]=cur.p;
                pq.push({ng+manhattan({nr,nc},g),ng,{nr,nc}});
            }
        }
    }
    return {};
}

int main(){
    vector<string> map={
        "000000000000",
        "011111000000",
        "000001000000",
        "000001000000",
        "000001000000",
        "000001111000",
        "000000000000",
        "001111100000",
        "000000000000",
        "000000000000"
    };
    int R=map.size(),C=map[0].size();
    vector<vector<int>> grid(R,vector<int>(C));
    for(int r=0;r<R;r++) for(int c=0;c<C;c++) grid[r][c]=map[r][c]-'0';
    Pos s{0,0},g{9,11};
    auto path=astar(grid,s,g);
    if(path.empty()) cout<<"No path\n";
    else{
        cout<<"Path length: "<<path.size()-1<<"\n";
        for(auto &p:path) if(map[p.r][p.c]=='0') map[p.r][p.c]='*';
        for(auto &r:map) cout<<r<<"\n";
    }
}
