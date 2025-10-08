#include <bits/stdc++.h>
using namespace std;

const char HUMAN = 'O';
const char AI = 'X';
const char EMPTY = ' ';

void printBoard(const vector<char>&b){
    cout<<"\n";
    for(int i=0;i<9;i++){
        cout<<b[i];
        if((i+1)%3==0) cout<<"\n";
        else cout<<" | ";
    }
    cout<<"\n";
}

bool isMovesLeft(const vector<char>&b){
    return any_of(b.begin(),b.end(),[](char c){return c==EMPTY;});
}

int evaluate(const vector<char>&b){
    // rows
    for(int i=0;i<3;i++)
        if(b[i*3]==b[i*3+1] && b[i*3+1]==b[i*3+2]){
            if(b[i*3]==AI) return +10;
            if(b[i*3]==HUMAN) return -10;
        }
    // cols
    for(int j=0;j<3;j++)
        if(b[j]==b[j+3] && b[j+3]==b[j+6]){
            if(b[j]==AI) return +10;
            if(b[j]==HUMAN) return -10;
        }
    // diagonals
    if(b[0]==b[4] && b[4]==b[8]){
        if(b[0]==AI) return +10;
        if(b[0]==HUMAN) return -10;
    }
    if(b[2]==b[4] && b[4]==b[6]){
        if(b[2]==AI) return +10;
        if(b[2]==HUMAN) return -10;
    }
    return 0;
}

int minimax(vector<char>&b,int depth,bool isMax){
    int score=evaluate(b);
    if(score==10||score==-10) return score-depth;
    if(!isMovesLeft(b)) return 0;
    if(isMax){
        int best=-1000;
        for(int i=0;i<9;i++)
            if(b[i]==EMPTY){
                b[i]=AI;
                best=max(best,minimax(b,depth+1,false));
                b[i]=EMPTY;
            }
        return best;
    }else{
        int best=1000;
        for(int i=0;i<9;i++)
            if(b[i]==EMPTY){
                b[i]=HUMAN;
                best=min(best,minimax(b,depth+1,true));
                b[i]=EMPTY;
            }
        return best;
    }
}

int findBestMove(vector<char>&b){
    int bestVal=-1000,bestMove=-1;
    for(int i=0;i<9;i++)
        if(b[i]==EMPTY){
            b[i]=AI;
            int moveVal=minimax(b,0,false);
            b[i]=EMPTY;
            if(moveVal>bestVal){ bestVal=moveVal; bestMove=i; }
        }
    return bestMove;
}

bool isGameOver(const vector<char>&b){
    return evaluate(b)!=0 || !isMovesLeft(b);
}

int main(){
    vector<char> board(9,EMPTY);
    cout<<"You are O, AI is X\n";
    printBoard(board);
    while(true){
        int move;
        cout<<"Enter your move (1-9): ";
        cin>>move; move--;
        if(move<0||move>=9||board[move]!=EMPTY){ cout<<"Invalid\n"; continue; }
        board[move]=HUMAN;
        printBoard(board);
        if(isGameOver(board)){ break; }
        int aiMove=findBestMove(board);
        board[aiMove]=AI;
        cout<<"AI plays "<<aiMove+1<<"\n";
        printBoard(board);
        if(isGameOver(board)) break;
    }
    int result=evaluate(board);
    if(result==10) cout<<"AI wins!\n";
    else if(result==-10) cout<<"You win!\n";
    else cout<<"Draw!\n";
}
