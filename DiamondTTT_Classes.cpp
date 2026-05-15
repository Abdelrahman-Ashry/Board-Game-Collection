#include "DiamondTTT_Classes.h"
#include <iostream>
#include <limits>
#include <algorithm>
using namespace std;

//============================================================
//                   BOARD IMPLEMENTATION
//============================================================

Diamond_Board::Diamond_Board() : Board(7, 7) {

    valid = {
        {0,0,0,1,0,0,0},
        {0,0,1,1,1,0,0},
        {0,1,1,1,1,1,0},
        {1,1,1,1,1,1,1},
        {0,1,1,1,1,1,0},
        {0,0,1,1,1,0,0},
        {0,0,0,1,0,0,0}
    };

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
            board[i][j] = valid[i][j] ? '.' : ' ';
}

bool Diamond_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char s = move->get_symbol();

    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (!valid[x][y]) return false;
    if (board[x][y] != '.') return false;

    board[x][y] = s;
    n_moves++;
    return true;
}

bool Diamond_Board::is_win(Player<char>* p) {
    char s = p->get_symbol();

    auto check = [&](int x, int y, int dx, int dy, int len) {
        for (int k = 0; k < len; k++) {
            int nx = x + k * dx;
            int ny = y + k * dy;
            if (nx < 0 || nx >= rows || ny < 0 || ny >= columns) return false;
            if (!valid[nx][ny]) return false;
            if (board[nx][ny] != s) return false;
        }
        return true;
    };

    bool found3 = false, found4 = false;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++) {
            if (valid[i][j]) {
                if (check(i,j,0,1,3) || check(i,j,1,0,3) ||
                    check(i,j,1,1,3) || check(i,j,1,-1,3))
                    found3 = true;

                if (check(i,j,0,1,4) || check(i,j,1,0,4) ||
                    check(i,j,1,1,4) || check(i,j,1,-1,4))
                    found4 = true;
            }
        }

    return found3 && found4;
}

bool Diamond_Board::is_draw(Player<char>* player) {
    if (is_win(player)) return false;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
            if (valid[i][j] && board[i][j] == '.')
                return false;

    return true;
}

bool Diamond_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

//============================================================
//                   AI IMPLEMENTATION
//============================================================

Diamond_AI_Player::Diamond_AI_Player(string n, char s)
    : Player<char>(n, s, PlayerType::AI) {}

bool Diamond_AI_Player::check_n(const vector<vector<char>>& m,
                                int i, int j, char s,
                                int dx, int dy, int len) const {

    for (int k = 0; k < len; k++) {
        int x = i + dx * k;
        int y = j + dy * k;
        if (x < 0 || x >= 7 || y < 0 || y >= 7) return false;
        if (m[x][y] == ' ') return false;
        if (m[x][y] != s && m[x][y] != '.') return false;
    }
    return true;
}

int Diamond_AI_Player::count_open_lines(const vector<vector<char>>& mat, char s, int len) {
    int cnt = 0;
    vector<pair<int,int>> dirs{{1,0},{0,1},{1,1},{1,-1}};
    for(int i=0;i<7;i++)
        for(int j=0;j<7;j++)
            for (size_t d = 0; d < dirs.size(); ++d) {
                int dx = dirs[d].first;
                int dy = dirs[d].second;
                if (check_n(mat, i, j, s, dx, dy, len))
                    cnt++;
            }
    return cnt;
}

int Diamond_AI_Player::evaluate(const vector<vector<char>>& mat,
                                char ai, char human)
{
    int score = 0;
    score += 3000*count_open_lines(mat, ai, 3) + 7000*count_open_lines(mat, ai, 4);
    score -= 3000*count_open_lines(mat, human, 3) + 7000*count_open_lines(mat, human, 4);
    return score;
}

int Diamond_AI_Player::minimax(vector<vector<char>>& mat,
                               int depth, bool maxing,
                               char ai, char human,
                               int alpha, int beta) {

    if(depth==0) return evaluate(mat, ai, human);

    int best = maxing ? -1e9 : 1e9;

    for(int i=0;i<7;i++){
        for(int j=0;j<7;j++){
            if(mat[i][j]!='.') continue;

            mat[i][j] = maxing ? ai : human;
            int val = minimax(mat, depth-1, !maxing, ai, human, alpha, beta);
            mat[i][j] = '.';

            if(maxing){
                best = max(best, val);
                alpha = max(alpha,best);
            } else {
                best = min(best,val);
                beta = min(beta,best);
            }
            if(beta<=alpha) return best;
        }
    }
    return best;
}

Move<char>* Diamond_AI_Player::get_best_move(const vector<vector<char>>& mat) {
    vector<vector<char>> board = mat;
    char ai = symbol;
    char human = (ai=='X')?'O':'X';

    int bx=-1, by=-1;

    // Immediate win
    for(int i=0;i<7;i++)
        for(int j=0;j<7;j++)
            if(board[i][j]=='.'){
                board[i][j]=ai;
                if(evaluate(board, ai, human)>=100000) return new Move<char>(i,j,ai);
                board[i][j]='.';
            }

    // Immediate block
    for(int i=0;i<7;i++)
        for(int j=0;j<7;j++)
            if(board[i][j]=='.'){
                board[i][j]=human;
                if(evaluate(board, human, ai)>=100000){ board[i][j]='.'; return new Move<char>(i,j,ai);}
                board[i][j]='.';
            }

    // Minimax search (depth dynamic)
    int empty_cells=0;
    for(auto &r:board) for(auto c:r) if(c=='.') empty_cells++;
    int depth = (empty_cells<15)?7:5;

    int bestScore = -1e9;
    for(int i=0;i<7;i++)
        for(int j=0;j<7;j++)
            if(board[i][j]=='.'){
                board[i][j]=ai;
                int score = minimax(board, depth-1, false, ai, human, -1e9, 1e9);
                board[i][j]='.';
                if(score>bestScore){ bestScore=score; bx=i; by=j;}
            }

    if(bx==-1||by==-1){
        for(int i=0;i<7;i++)
            for(int j=0;j<7;j++)
                if(mat[i][j]=='.') return new Move<char>(i,j,ai);
        return new Move<char>(3,3,ai);
    }

    return new Move<char>(bx,by,ai);
}

//============================================================
//                   UI IMPLEMENTATION
//============================================================

Diamond_UI::Diamond_UI() : UI<char>("Diamond Tic-Tac-Toe", 2) {}

Player<char>* Diamond_UI::create_player(string& name, char symbol, PlayerType type) {
    if(type==PlayerType::HUMAN) return new Diamond_Player(name, symbol, type);
    return new Diamond_AI_Player(name, symbol);
}

Move<char>* Diamond_UI::get_move(Player<char>* p){
    Board<char>* b = p->get_board_ptr();
    int x,y;
    if(p->get_type()==PlayerType::HUMAN){
        while(true){
            cout << p->get_name() << " enter x y (0-6): ";
            if(!(cin>>x>>y)){cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); continue;}
            auto mat = b->get_board_matrix();
            if(x<0||x>=7||y<0||y>=7){cout<<"Out of range.\n"; continue;}
            if(mat[x][y]==' '){cout<<"Cannot play outside the diamond.\n"; continue;}
            if(mat[x][y]!='.'){cout<<"Cell already taken.\n"; continue;}
            break;
        }
        return new Move<char>(x,y,p->get_symbol());
    }

    // AI move
    cout << "\nComputer " << p->get_name() << "'s turn (" << p->get_symbol() << ")\n";
    Diamond_AI_Player* ai = dynamic_cast<Diamond_AI_Player*>(p);
    auto mat = b->get_board_matrix();
    Move<char>* mv = ai->get_best_move(mat);
    cout << "AI chooses (" << mv->get_x() << ", " << mv->get_y() << ")\n";
    return mv;
}
