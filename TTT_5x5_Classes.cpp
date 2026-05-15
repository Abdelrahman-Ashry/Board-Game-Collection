#include "TTT_5x5_Classes.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <algorithm>

using namespace std;

// -----------------------------
// Board Implementation
// -----------------------------
TTT_5x5_Board::TTT_5x5_Board() : Board<char>(5, 5) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
    srand((unsigned)time(nullptr));
}

bool TTT_5x5_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char symbol = toupper(move->get_symbol());

    if (x < 0 || x >= rows || y < 0 || y >= columns) {
        cout << "Invalid coordinates (must be 0-4)\n";
        return false;
    }

    if (board[x][y] != blank_symbol) {
        cout << "Cell already taken\n";
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}

void TTT_5x5_Board::set_players(const vector<Player<char>*>& players) {
    playersPtr = players;
}

int TTT_5x5_Board::count_three_in_row(char sym) const {
    sym = toupper(sym);
    int count = 0;

    // Horizontal
    for (int r = 0; r < 5; r++)
        for (int c = 0; c <= 2; c++)
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym)
                count++;

    // Vertical
    for (int c = 0; c < 5; c++)
        for (int r = 0; r <= 2; r++)
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym)
                count++;

    // Diagonal ↘
    for (int r = 0; r <= 2; r++)
        for (int c = 0; c <= 2; c++)
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
                count++;

    // Diagonal ↙
    for (int r = 0; r <= 2; r++)
        for (int c = 2; c < 5; c++)
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym)
                count++;

    return count;
}

bool TTT_5x5_Board::game_is_over(Player<char>* /*player*/) {
    // Game ends after 24 moves (one empty cell remains)
    return n_moves >= 24;
}

bool TTT_5x5_Board::is_win(Player<char>* player) {
    if (!game_is_over(player)) return false;
    if (playersPtr.size() < 2) return false;

    char mySym = player->get_symbol();
    char oppSym = (playersPtr[0] == player ? playersPtr[1]->get_symbol()
        : playersPtr[0]->get_symbol());

    return count_three_in_row(mySym) > count_three_in_row(oppSym);
}

bool TTT_5x5_Board::is_draw(Player<char>* /*player*/) {
    if (!game_is_over(nullptr)) return false;
    if (playersPtr.size() < 2) return false;

    char s1 = playersPtr[0]->get_symbol();
    char s2 = playersPtr[1]->get_symbol();

    return count_three_in_row(s1) == count_three_in_row(s2);
}


// -----------------------------
// UI & Players Implementation
// -----------------------------
TTT_5x5_UI::TTT_5x5_UI()
    : UI<char>("Welcome to 5x5 Tic-Tac-Toe (Game 3)", 3) {}

Player<char>* TTT_5x5_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "Human" : "Computer")
        << " Player: " << name << " (" << symbol << ")\n";
    if (type == PlayerType::COMPUTER) {
        return new TTT_5x5_AI_Player(name, symbol);
    }
    return new TTT_5x5_Player(name, symbol, type);
}

Move<char>* TTT_5x5_UI::get_move(Player<char>* player) {
    int x = -1, y = -1;
    char symbol = player->get_symbol();

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << "'s move (" << symbol << "). Enter x y (0-4): ";
        cin >> x >> y;

        if (cin.fail() || x < 0 || x > 4 || y < 0 || y > 4) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Try again.\n";
            return get_move(player);
        }
        return new Move<char>(x, y, symbol);
    }
    else { // COMPUTER
        cout << "\nComputer " << player->get_name() << "'s turn (" << symbol << ")\n";
        auto mat = player->get_board_ptr()->get_board_matrix();
        TTT_5x5_AI_Player* ai = dynamic_cast<TTT_5x5_AI_Player*>(player);

        Move<char>* mv = ai->get_best_move(mat);
        if (!mv) {
            // fallback random
            vector<pair<int, int>> emptyCells;
            for (int r = 0; r < 5; r++)
                for (int c = 0; c < 5; c++)
                    if (mat[r][c] == '.') emptyCells.push_back({ r,c });

            if (emptyCells.empty()) return new Move<char>(0,0,symbol);
            auto pick = emptyCells[rand() % emptyCells.size()];
            mv = new Move<char>(pick.first, pick.second, symbol);
        }

        cout << "Computer chose (" << mv->get_x() << ", " << mv->get_y() << ")\n";
        return mv;
    }
}


// -----------------------------
// AI Implementation
// -----------------------------
TTT_5x5_AI_Player::TTT_5x5_AI_Player(string n, char s)
    : TTT_5x5_Player(n, s, PlayerType::AI)
{
}

// count 3-in-row on arbitrary matrix
int TTT_5x5_AI_Player::count_three_in_row_on_mat(const vector<vector<char>>& mat, char sym) const {
    char S = toupper(sym);
    int cnt = 0;
    // horizontal
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c <= 2; ++c)
            if (mat[r][c] == S && mat[r][c+1] == S && mat[r][c+2] == S) cnt++;
    // vertical
    for (int c = 0; c < 5; ++c)
        for (int r = 0; r <= 2; ++r)
            if (mat[r][c] == S && mat[r+1][c] == S && mat[r+2][c] == S) cnt++;
    // diag ↘
    for (int r = 0; r <= 2; ++r)
        for (int c = 0; c <= 2; ++c)
            if (mat[r][c] == S && mat[r+1][c+1] == S && mat[r+2][c+2] == S) cnt++;
    // diag ↙
    for (int r = 0; r <= 2; ++r)
        for (int c = 2; c < 5; ++c)
            if (mat[r][c] == S && mat[r+1][c-1] == S && mat[r+2][c-2] == S) cnt++;
    return cnt;
}

// quick tactical: if placing 'sym' at any empty cell creates immediate +1 (or more) 3-in-row, return it.
// also works for blocking: call with opponent sym to see if opponent can score there.
bool TTT_5x5_AI_Player::find_immediate_win_or_block(const vector<vector<char>>& mat, int& rx, int& ry, char sym) const {
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (mat[r][c] != '.') continue;
            vector<vector<char>> tmp = mat;
            tmp[r][c] = toupper(sym);
            int newLines = count_three_in_row_on_mat(tmp, sym) - count_three_in_row_on_mat(mat, sym);
            if (newLines > 0) {
                rx = r; ry = c;
                return true;
            }
        }
    }
    return false;
}

// Evaluation function: primary factor = difference in completed 3-in-row lines.
// Secondary: count of potential 2-in-row patterns (open two) to give some foresight.
// This evaluation is aligned with final objective (most 3-in-row after 24 moves).
int TTT_5x5_AI_Player::evaluate_board(const vector<vector<char>>& mat, char aiSym, char humanSym) const {
    int aiLines = count_three_in_row_on_mat(mat, aiSym);
    int huLines = count_three_in_row_on_mat(mat, humanSym);

    int score = (aiLines - huLines) * 1000; // strong weight for completed lines

    // heuristic for 2-in-a-row "open-two" opportunities - smaller weight
    auto count_open_twos = [&](char S) {
        S = toupper(S);
        int tw = 0;
        // horizontal windows of length 3: count when exactly 2 S and 1 empty
        for (int r=0;r<5;r++){
            for (int c=0;c<=2;c++){
                int sCount=0, eCount=0;
                for (int k=0;k<3;k++){
                    char ch = mat[r][c+k];
                    if (ch==S) sCount++;
                    else if (ch=='.') eCount++;
                }
                if (sCount==2 && eCount==1) tw++;
            }
        }
        // vertical
        for (int c=0;c<5;c++){
            for (int r=0;r<=2;r++){
                int sCount=0,eCount=0;
                for (int k=0;k<3;k++){
                    char ch = mat[r+k][c];
                    if (ch==S) sCount++;
                    else if (ch=='.') eCount++;
                }
                if (sCount==2 && eCount==1) tw++;
            }
        }
        // diag ↘
        for (int r=0;r<=2;r++){
            for (int c=0;c<=2;c++){
                int sCount=0,eCount=0;
                for (int k=0;k<3;k++){
                    char ch = mat[r+k][c+k];
                    if (ch==S) sCount++;
                    else if (ch=='.') eCount++;
                }
                if (sCount==2 && eCount==1) tw++;
            }
        }
        // diag ↙
        for (int r=0;r<=2;r++){
            for (int c=2;c<5;c++){
                int sCount=0,eCount=0;
                for (int k=0;k<3;k++){
                    char ch = mat[r+k][c-k];
                    if (ch==S) sCount++;
                    else if (ch=='.') eCount++;
                }
                if (sCount==2 && eCount==1) tw++;
            }
        }
        return tw;
    };

    int ai_twos = count_open_twos(aiSym);
    int hu_twos = count_open_twos(humanSym);

    score += (ai_twos - hu_twos) * 50;

    return score;
}

// minimax with alpha-beta pruning. maximizing==true means it's AI's turn
int TTT_5x5_AI_Player::minimax(vector<vector<char>>& mat, int depth, bool maximizing,
                               char aiSym, char humanSym, int alpha, int beta) {

    // compute empties
    int empties = 0;
    for (int r=0;r<5;r++) for (int c=0;c<5;c++) if (mat[r][c]=='.') empties++;

    // terminal or depth limit -> evaluate with heuristic aligned to final objective
    if (empties == 0 || depth == 0) {
        return evaluate_board(mat, aiSym, humanSym);
    }

    if (maximizing) {
        int best = -100000000;
        // move ordering: try moves that immediately create lines first
        vector<pair<int,int>> moves;
        for (int r=0;r<5;r++) for (int c=0;c<5;c++) if (mat[r][c]=='.') moves.emplace_back(r,c);

        // prefer immediate wins (more added lines)
        sort(moves.begin(), moves.end(), [&](const pair<int,int>& a, const pair<int,int>& b){
            vector<vector<char>> ta = mat; ta[a.first][a.second] = toupper(aiSym);
            vector<vector<char>> tb = mat; tb[b.first][b.second] = toupper(aiSym);
            int da = count_three_in_row_on_mat(ta, aiSym) - count_three_in_row_on_mat(mat, aiSym);
            int db = count_three_in_row_on_mat(tb, aiSym) - count_three_in_row_on_mat(mat, aiSym);
            return da > db;
        });

        for (auto &m : moves) {
            mat[m.first][m.second] = toupper(aiSym);
            int val = minimax(mat, depth-1, false, aiSym, humanSym, alpha, beta);
            mat[m.first][m.second] = '.';
            best = max(best, val);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = 100000000;
        vector<pair<int,int>> moves;
        for (int r=0;r<5;r++) for (int c=0;c<5;c++) if (mat[r][c]=='.') moves.emplace_back(r,c);

        // prefer opponent moves that give them immediate lines (to address them earlier)
        sort(moves.begin(), moves.end(), [&](const pair<int,int>& a, const pair<int,int>& b){
            vector<vector<char>> ta = mat; ta[a.first][a.second] = toupper(humanSym);
            vector<vector<char>> tb = mat; tb[b.first][b.second] = toupper(humanSym);
            int da = count_three_in_row_on_mat(ta, humanSym) - count_three_in_row_on_mat(mat, humanSym);
            int db = count_three_in_row_on_mat(tb, humanSym) - count_three_in_row_on_mat(mat, humanSym);
            return da > db;
        });

        for (auto &m : moves) {
            mat[m.first][m.second] = toupper(humanSym);
            int val = minimax(mat, depth-1, true, aiSym, humanSym, alpha, beta);
            mat[m.first][m.second] = '.';
            best = min(best, val);
            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

Move<char>* TTT_5x5_AI_Player::get_best_move(const vector<vector<char>>& matrix) {
    vector<vector<char>> mat = matrix;
    char aiSym = this->get_symbol();
    // determine opponent symbol (assume only two players)
    char humanSym = (aiSym == 'X' ? 'O' : 'X');

    // 1) Immediate tactical checks: can AI create line immediately?
    int rx=-1, ry=-1;
    if (find_immediate_win_or_block(mat, rx, ry, aiSym)) {
        return new Move<char>(rx, ry, aiSym);
    }
    // 2) Block opponent immediate scoring (prevent them increasing lines)
    if (find_immediate_win_or_block(mat, rx, ry, humanSym)) {
        return new Move<char>(rx, ry, aiSym);
    }

    // remaining empties
    int empties = 0;
    for (int r=0;r<5;r++) for (int c=0;c<5;c++) if (mat[r][c]=='.') empties++;

    // choose depth adaptively: deeper search when few empties remain
    int depth = baseDepth;
    if (empties <= 6) depth = empties; // search to end when small
    if (empties <= 3) depth = empties;

    int bestScore = -100000000;
    int bx=-1, by=-1;

    // iterate possible moves (move ordering: prefer center and near center)
    vector<pair<int,int>> moves;
    for (int r=0;r<5;r++) for (int c=0;c<5;c++) if (mat[r][c]=='.') moves.emplace_back(r,c);

    // heuristic ordering: center first, then near center
    sort(moves.begin(), moves.end(), [](const pair<int,int>& a, const pair<int,int>& b){
        const int cx = 2, cy = 2;
        int da = abs(a.first-cx) + abs(a.second-cy);
        int db = abs(b.first-cx) + abs(b.second-cy);
        return da < db;
    });

    for (auto &m : moves) {
        mat[m.first][m.second] = toupper(aiSym);
        int val = minimax(mat, depth-1, false, aiSym, humanSym, -100000000, 100000000);
        mat[m.first][m.second] = '.';
        if (val > bestScore) {
            bestScore = val;
            bx = m.first; by = m.second;
        }
    }

    if (bx == -1) {
        // fallback: choose random empty
        vector<pair<int,int>> emptiesVec;
        for (int r=0;r<5;r++) for (int c=0;c<5;c++) if (matrix[r][c]=='.') emptiesVec.push_back({r,c});
        if (!emptiesVec.empty()) {
            auto p = emptiesVec[rand() % emptiesVec.size()];
            return new Move<char>(p.first, p.second, aiSym);
        }
        return nullptr;
    }

    return new Move<char>(bx, by, aiSym);
}
