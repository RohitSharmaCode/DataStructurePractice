#include<bits/stdc++.h>
using namespace std;
void compress(vector<int>& row){
    vector<int> temp;
    for(int x : row){
        if(x) temp.push_back(x);
    }
    vector<int> merged;
    for(int i = temp.size() - 1; i >= 0; i--){
        if(i > 0 && temp[i] == temp[i - 1]){
            merged.push_back(temp[i] * 2);
            i--;
        }
        else{
            merged.push_back(temp[i]);
        }
    }
    row.assign(4, 0);
    int j = 3;
    for(int x : merged){
        row[j--] = x;
    }
}
void transpose(vector<vector<int>> &board){
    for(int i = 0; i < 4; i++){
    for(int j = i + 1; j < 4; j++){
        swap(board[i][j], board[j][i]);
    }
}
}
vector<vector<int>> simulate2048(vector<vector<int>>& board, string moves){
    for(int i = 0; i<moves.size(); i++){
        char move = toupper(moves[i]);
        if(move == 'R'){
            for(auto &row : board){
                compress(row);
            }
        } else if(move == 'L'){
            for(auto &row : board){
                reverse(row.begin(), row.end());
                compress(row);
                reverse(row.begin(), row.end());
            }
        } else if(move == 'U'){
            transpose(board);
            for(auto &row : board){
                reverse(row.begin(), row.end());
                compress(row);
                reverse(row.begin(), row.end());
            }
            transpose(board);
        } else {
            transpose(board);
            for(auto &row : board){
                compress(row);
            }
            transpose(board);
        }
    }
    return board;
}
int main() {
    vector<vector<int>> board(4, vector<int>(4));

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            cin >> board[i][j];
        }
    }

    int n;
    cin >> n;

    string moves;
    for(int i = 0; i < n; i++) {
        char ch;
        cin >> ch;
        moves.push_back(ch);
    }

    board = simulate2048(board, moves);

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            cout << board[i][j];
            if(j < 3) cout << " ";
        }
        cout << '\n';
    }

    return 0;
}
