#include <bits/stdc++.h>
using namespace std;

struct Rule{
    vector<string> premises;
    string conclusion;
};

bool backwardChaining(const string&goal, const set<string>&facts, const vector<Rule>&rules, set<string>&proved){
    if(facts.count(goal)) return true;
    if(proved.count(goal)) return false;
    proved.insert(goal);
    for(auto &r:rules){
        if(r.conclusion==goal){
            bool all=true;
            for(auto &p:r.premises){
                if(!backwardChaining(p,facts,rules,proved)){ all=false; break; }
            }
            if(all) return true;
        }
    }
    return false;
}

int main(){
    vector<Rule> rules = {
        {{"A","B"},"C"},
        {{"C"},"D"},
        {{"D"},"E"}
    };
    set<string> facts = {"A","B"};
    cout<<"Enter goal: ";
    string goal; cin>>goal;
    set<string> proved;
    if(backwardChaining(goal,facts,rules,proved))
        cout<<"Goal "<<goal<<" can be inferred.\n";
    else
        cout<<"Goal "<<goal<<" cannot be inferred.\n";
}
