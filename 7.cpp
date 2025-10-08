#include <bits/stdc++.h>
using namespace std;

// Simple propositional forward chaining (Horn clauses)
struct Rule {
    vector<string> premises;
    string conclusion;
};

int main(){
    vector<Rule> rules = {
        {{"A","B"}, "C"},
        {{"C"}, "D"},
        {{"D"}, "E"}
    };
    set<string> facts = {"A","B"};
    cout<<"Initial facts: "; for(auto&f:facts) cout<<f<<" "; cout<<"\n";
    bool added=true;
    while(added){
        added=false;
        for(auto &r:rules){
            bool all=true;
            for(auto &p:r.premises)
                if(!facts.count(p)) all=false;
            if(all && !facts.count(r.conclusion)){
                facts.insert(r.conclusion);
                cout<<"Derived: "<<r.conclusion<<"\n";
                added=true;
            }
        }
    }
    cout<<"Final facts: "; for(auto&f:facts) cout<<f<<" "; cout<<"\n";
}
