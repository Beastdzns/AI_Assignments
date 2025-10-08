#include <bits/stdc++.h>
using namespace std;

using Domain = vector<string>;
struct CSP {
    vector<string> vars;
    unordered_map<string, Domain> domains;
    unordered_map<string, vector<string>> neighbors;
    function<bool(const string&,const string&,const string&)> constraint;
};

bool backtrack(CSP &csp, unordered_map<string,string> &assign){
    if(assign.size()==csp.vars.size()) return true;
    string var;
    for(auto &v:csp.vars) if(!assign.count(v)){ var=v; break; }
    for(auto &val:csp.domains[var]){
        bool ok=true;
        for(auto &nb:csp.neighbors[var])
            if(assign.count(nb) && !csp.constraint(var,val,assign[nb])) ok=false;
        if(!ok) continue;
        assign[var]=val;
        if(backtrack(csp,assign)) return true;
        assign.erase(var);
    }
    return false;
}

int main(){
    CSP csp;
    csp.vars={"WA","NT","SA","Q","NSW","V","T"};
    Domain colors={"red","green","blue"};
    for(auto &v:csp.vars) csp.domains[v]=colors;
    csp.neighbors={
        {"WA",{"NT","SA"}},
        {"NT",{"WA","SA","Q"}},
        {"SA",{"WA","NT","Q","NSW","V"}},
        {"Q",{"NT","SA","NSW"}},
        {"NSW",{"Q","SA","V"}},
        {"V",{"SA","NSW"}},
        {"T",{}}
    };
    csp.constraint=[](auto&,auto &v1,auto &v2){return v1!=v2;};
    unordered_map<string,string> assign;
    if(backtrack(csp,assign)){
        cout<<"Solution:\n";
        for(auto &v:csp.vars) cout<<v<<" = "<<assign[v]<<"\n";
    } else cout<<"No solution\n";
}
