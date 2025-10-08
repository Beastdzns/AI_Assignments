#include <bits/stdc++.h>
using namespace std;

bool safe(vector<int>&board,int row,int col){
    for(int i=0;i<row;i++){
        if(board[i]==col || abs(board[i]-col)==abs(i-row))
            return false;
    }
    return true;
}

bool solve(vector<int>&board,int row){
    if(row==8) return true;
    for(int col=0;col<8;col++){
        if(safe(board,row,col)){
            board[row]=col;
            if(solve(board,row+1)) return true;
        }
    }
    return false;
}

int main(){
    vector<int> board(8,-1);
    if(solve(board,0)){
        cout<<"One solution to 8-Queens:\n";
        for(int i=0;i<8;i++){
            for(int j=0;j<8;j++)
                cout<<(board[i]==j?"Q ":". ");
            cout<<"\n";
        }
    }else cout<<"No solution\n";
}
