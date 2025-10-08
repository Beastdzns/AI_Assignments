#include <bits/stdc++.h>
using namespace std;

struct KB {
    vector<pair<string,string>> parent;
    void add(string a,string b){ parent.push_back({a,b}); }
    bool isParent(string a,string b){ for(auto&p:parent) if(p.first==a&&p.second==b) return true; return false;}
    bool isSibling(string a,string b){
        if(a==b) return false;
        for(auto&p1:parent) for(auto&p2:parent)
            if(p1.second==a && p2.second==b && p1.first==p2.first) return true;
        return false;
    }
    bool isGrandparent(string a,string b){
        for(auto&p:parent)
            if(p.first==a && any_of(parent.begin(),parent.end(),
               [&](auto &x){return x.first==p.second && x.second==b;})) return true;
        return false;
    }
    bool isAncestor(string a,string b){
        queue<string>q; q.push(a);
        unordered_set<string>vis;
        while(!q.empty()){
            string x=q.front();q.pop();
            if(x==b) return true;
            for(auto&p:parent)
                if(p.first==x && !vis.count(p.second)){ vis.insert(p.second); q.push(p.second); }
        }
        return false;
    }
};

int main(){
    KB kb;
    cout<<"Enter facts parent(A,B). Empty line to stop.\n";
    string line;
    while(true){
        getline(cin,line);
        if(line.empty()) break;
        size_t a1=line.find('('), a2=line.find(','), a3=line.find(')');
        if(a1==string::npos||a2==string::npos||a3==string::npos) continue;
        string A=line.substr(a1+1,a2-a1-1), B=line.substr(a2+1,a3-a2-1);
        kb.add(A,B);
        cout<<"Added parent("<<A<<","<<B<<")\n";
    }
    cout<<"Queries: parent A B | sibling A B | grandparent A B | ancestor A B | child A B | exit\n";
    while(true){
        cout<<"> ";
        string cmd,a,b; cin>>cmd; if(cmd=="exit") break; cin>>a>>b;
        if(cmd=="parent") cout<<(kb.isParent(a,b)?"Yes":"No")<<"\n";
        else if(cmd=="child") cout<<(kb.isParent(b,a)?"Yes":"No")<<"\n";
        else if(cmd=="sibling") cout<<(kb.isSibling(a,b)?"Yes":"No")<<"\n";
        else if(cmd=="grandparent") cout<<(kb.isGrandparent(a,b)?"Yes":"No")<<"\n";
        else if(cmd=="ancestor") cout<<(kb.isAncestor(a,b)?"Yes":"No")<<"\n";
    }
}
