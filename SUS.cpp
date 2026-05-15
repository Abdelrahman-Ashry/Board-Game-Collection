#include "SUS.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <algorithm>
#include <cmath>
using namespace std;

// ============================
// SUS_Board Implementation
// ============================

SUS_Board::SUS_Board() : Board<char>(3, 3) {
    for (auto& r : board)
        for (auto& c : r)
            c = blank_symbol;
}

int SUS_Board::count_SUS_including_cell(int x, int y) const {
    int cnt = 0;

    // horizontal
    for (int s = y - 2; s <= y; s++) {
        if (s >= 0 && s + 2 < 3)
            if (board[x][s] == 'S' && board[x][s + 1] == 'U' && board[x][s + 2] == 'S')
                cnt++;
    }

    // vertical
    for (int s = x - 2; s <= x; s++) {
        if (s >= 0 && s + 2 < 3)
            if (board[s][y] == 'S' && board[s + 1][y] == 'U' && board[s + 2][y] == 'S')
                cnt++;
    }

    // diagonal ↘
    for (int d = -2; d <= 0; d++) {
        int sx = x + d, sy = y + d;
        if (sx >= 0 && sx + 2 < 3 && sy >= 0 && sy + 2 < 3)
            if (board[sx][sy] == 'S' && board[sx + 1][sy + 1] == 'U' && board[sx + 2][sy + 2] == 'S')
                cnt++;
    }

    // diagonal ↙
    for (int d = -2; d <= 0; d++) {
        int sx = x + d, sy = y - d;
        if (sx >= 0 && sx + 2 < 3 && sy - 2 >= 0 && sy < 3)
            if (board[sx][sy] == 'S' && board[sx + 1][sy - 1] == 'U' && board[sx + 2][sy - 2] == 'S')
                cnt++;
    }

    return cnt;
}

bool SUS_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char v = move->get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3) return false;
    if (board[x][y] != '.') return false;

    int pid = (n_moves % 2 == 0 ? 0 : 1);

    board[x][y] = v;

    int add = count_SUS_including_cell(x, y);

    if (pid == 0) {
        score1 += add;
        if (add > 0) cout << "\nPlayer 1 scored! +" << add << " | Total Score: " << score1 << "\n";
    } else {
        score2 += add;
        if (add > 0) cout << "\nPlayer 2 scored! +" << add << " | Total Score: " << score2 << "\n";
    }

    n_moves++;
    return true;
}

bool SUS_Board::is_win(Player<char>* player) {
    if (n_moves < 9) return false;
    return (player->get_symbol() == 'X' ? score1 > score2 : score2 > score1);
}

bool SUS_Board::is_lose(Player<char>* player) {
    if (n_moves < 9) return false;
    return (player->get_symbol() == 'X' ? score2 > score1 : score1 > score2);
}

bool SUS_Board::is_draw(Player<char>* player) {
    return (n_moves == 9 && score1 == score2);
}

bool SUS_Board::game_is_over(Player<char>* player) {
    return (n_moves == 9);
}

// ============================
// SUS_Player Implementation
// ============================

SUS_Player::SUS_Player(string name, char symbol, PlayerType type, char fixed)
    : Player<char>(name, symbol, type), fixed_letter(fixed) {}

char SUS_Player::get_fixed_letter() const {
    return fixed_letter;
}

// ============================
// SUS_AI_Player Implementation
// ============================

SUS_AI_Player::SUS_AI_Player(string name, char symbol, char fixed)
    : SUS_Player(name, symbol, PlayerType::AI, fixed) {}

// ========== HELPER FUNCTIONS ==========

int SUS_AI_Player::simulate_SUS_for_move(const vector<vector<char>>& mat, int x, int y, char c) const {
    vector<vector<char>> temp = mat;
    temp[x][y] = c;

    int cnt = 0;

    // horizontal
    for (int s = y - 2; s <= y; s++)
        if (s >= 0 && s + 2 < 3)
            if (temp[x][s] == 'S' && temp[x][s + 1] == 'U' && temp[x][s + 2] == 'S')
                cnt++;

    // vertical
    for (int s = x - 2; s <= x; s++)
        if (s >= 0 && s + 2 < 3)
            if (temp[s][y] == 'S' && temp[s+1][y] == 'U' && temp[s+2][y] == 'S')
                cnt++;

    // diagonal ↘
    for (int d = -2; d <= 0; d++) {
        int sx = x + d, sy = y + d;
        if (sx >= 0 && sx + 2 < 3 &&
            sy >= 0 && sy + 2 < 3 &&
            temp[sx][sy] == 'S' &&
            temp[sx+1][sy+1] == 'U' &&
            temp[sx+2][sy+2] == 'S') cnt++;
    }

    // diagonal ↙
    for (int d = -2; d <= 0; d++) {
        int sx = x + d, sy = y - d;
        if (sx >= 0 && sx + 2 < 3 &&
            sy - 2 >= 0 && sy < 3 &&
            temp[sx][sy] == 'S' &&
            temp[sx+1][sy-1] == 'U' &&
            temp[sx+2][sy-2] == 'S') cnt++;
    }

    return cnt;
}

int SUS_AI_Player::count_potential_SUS(const vector<vector<char>>& mat, char playerChar) const {
    int potential = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                potential += simulate_SUS_for_move(mat, i, j, playerChar);
            }
        }
    }

    return potential;
}

bool SUS_AI_Player::is_cell_adjacent_to_S(const vector<vector<char>>& mat, int x, int y) const {
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < 3 && ny >= 0 && ny < 3) {
                if (mat[nx][ny] == 'S') {
                    return true;
                }
            }
        }
    }
    return false;
}

bool SUS_AI_Player::will_create_SUS_opportunity(const vector<vector<char>>& mat,
                                               int x, int y, char c) const {
    vector<vector<char>> temp = mat;
    temp[x][y] = c;

    // Check if this move creates a pattern like S . S or . S S or S S .
    if (c == 'S') {
        // Check horizontal opportunities
        if (y > 0 && y < 2) {
            if (temp[x][0] == 'S' && temp[x][2] == '.') return true;
            if (temp[x][0] == '.' && temp[x][2] == 'S') return true;
        }

        // Check vertical opportunities
        if (x > 0 && x < 2) {
            if (temp[0][y] == 'S' && temp[2][y] == '.') return true;
            if (temp[0][y] == '.' && temp[2][y] == 'S') return true;
        }

        // Check diagonal opportunities
        if (x == y) { // Main diagonal
            if (temp[0][0] == 'S' && temp[2][2] == '.') return true;
            if (temp[0][0] == '.' && temp[2][2] == 'S') return true;
        }
        if (x + y == 2) { // Anti-diagonal
            if (temp[0][2] == 'S' && temp[2][0] == '.') return true;
            if (temp[0][2] == '.' && temp[2][0] == 'S') return true;
        }
    }

    return false;
}

// ========== STRATEGY FOR PLAYING AS 'S' ==========

int SUS_AI_Player::evaluate_S_position(const vector<vector<char>>& mat, int x, int y) const {
    int score = 0;

    if (x == 1 && y == 1) score += 10;

    if ((x == 0 && y == 0) || (x == 0 && y == 2) ||
        (x == 2 && y == 0) || (x == 2 && y == 2)) {
        score += 5;
    }

    if ((x == 0 && y == 1) || (x == 1 && y == 0) ||
        (x == 1 && y == 2) || (x == 2 && y == 1)) {
        score += 2;
    }

    vector<vector<char>> temp = mat;
    temp[x][y] = 'S';
    score += simulate_SUS_for_move(temp, x, y, 'S') * 15;

    score += count_potential_SUS(temp, 'U') * 3;

    return score;
}

bool SUS_AI_Player::find_aggressive_S_move(const vector<vector<char>>& mat,
                                          int& rx, int& ry) const {
    vector<pair<int, int>> scoring_moves;
    vector<pair<int, int>> opportunity_moves;
    vector<pair<int, int>> strategic_moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                int immediate_score = simulate_SUS_for_move(mat, i, j, 'S');

                if (immediate_score > 0) {
                    scoring_moves.push_back({i, j});
                }
                else if (will_create_SUS_opportunity(mat, i, j, 'S')) {
                    opportunity_moves.push_back({i, j});
                }
                else {
                    strategic_moves.push_back({i, j});
                }
            }
        }
    }

    if (!scoring_moves.empty()) {
        auto move = scoring_moves[rand() % scoring_moves.size()];
        rx = move.first;
        ry = move.second;
        return true;
    }

    if (!opportunity_moves.empty()) {
        int best_score = -1;
        int best_x = -1, best_y = -1;

        for (auto& move : opportunity_moves) {
            int score = evaluate_S_position(mat, move.first, move.second);
            if (score > best_score) {
                best_score = score;
                best_x = move.first;
                best_y = move.second;
            }
        }

        if (best_x != -1) {
            rx = best_x;
            ry = best_y;
            return true;
        }
    }

    if (!strategic_moves.empty()) {
        for (auto& move : strategic_moves) {
            if (move.first == 1 && move.second == 1) {
                rx = move.first;
                ry = move.second;
                return true;
            }
        }

        for (auto& move : strategic_moves) {
            if ((move.first == 0 && move.second == 0) ||
                (move.first == 0 && move.second == 2) ||
                (move.first == 2 && move.second == 0) ||
                (move.first == 2 && move.second == 2)) {
                rx = move.first;
                ry = move.second;
                return true;
            }
        }

        auto move = strategic_moves[rand() % strategic_moves.size()];
        rx = move.first;
        ry = move.second;
        return true;
    }

    return false;
}

bool SUS_AI_Player::create_SUS_pattern(const vector<vector<char>>& mat,
                                      int& rx, int& ry) const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                // Check horizontal patterns
                if (j == 1) {
                    if (mat[i][0] == 'S' && mat[i][2] == '.') {
                        rx = i; ry = 2; return true;
                    }
                    if (mat[i][0] == '.' && mat[i][2] == 'S') {
                        rx = i; ry = 0; return true;
                    }
                }

                // Check vertical patterns
                if (i == 1) {
                    if (mat[0][j] == 'S' && mat[2][j] == '.') {
                        rx = 2; ry = j; return true;
                    }
                    if (mat[0][j] == '.' && mat[2][j] == 'S') {
                        rx = 0; ry = j; return true;
                    }
                }
            }
        }
    }

    return false;
}

int SUS_AI_Player::evaluate_board_S_perspective(const vector<vector<char>>& mat,
                                               int current_s1, int current_s2) const {
    int score = current_s1 - current_s2;

    score += count_potential_SUS(mat, 'S') * 8;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == 'S') {
                score += evaluate_S_position(mat, i, j);
            }
        }
    }

    score += count_potential_SUS(mat, 'U') * 2;

    return score;
}

int SUS_AI_Player::minimax_S(vector<vector<char>>& mat, int depth,
                            int s1, int s2, bool isMaximizing,
                            int alpha, int beta) {
    int empties = 0;
    for (auto& r : mat)
        for (char c : r)
            if (c == '.') empties++;

    if (empties == 0 || depth == 0) {
        return evaluate_board_S_perspective(mat, s1, s2);
    }

    if (isMaximizing) {
        int best = -999999;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (mat[i][j] == '.') {
                    mat[i][j] = 'S';
                    int add = simulate_SUS_for_move(mat, i, j, 'S');
                    int v = minimax_S(mat, depth - 1, s1 + add, s2, false, alpha, beta);
                    mat[i][j] = '.';

                    if (v > best) best = v;
                    if (best > alpha) alpha = best;
                    if (beta <= alpha) break;
                }
            }
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = 999999;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (mat[i][j] == '.') {
                    mat[i][j] = 'U';
                    int add = simulate_SUS_for_move(mat, i, j, 'U');
                    int v = minimax_S(mat, depth - 1, s1, s2 + add, true, alpha, beta);
                    mat[i][j] = '.';

                    if (v < best) best = v;
                    if (best < beta) beta = best;
                    if (beta <= alpha) break;
                }
            }
            if (beta <= alpha) break;
        }
        return best;
    }
}

Move<char>* SUS_AI_Player::get_best_move_as_S(const vector<vector<char>>& mat0,
                                             int s1, int s2, bool isP1turn) {
    vector<vector<char>> mat = mat0;

    int rx, ry;
    if (find_aggressive_S_move(mat, rx, ry)) {
        return new Move<char>(rx, ry, 'S');
    }

    if (create_SUS_pattern(mat, rx, ry)) {
        return new Move<char>(rx, ry, 'S');
    }

    int empties = 0;
    for (auto& r : mat)
        for (char c : r)
            if (c == '.') empties++;

    int depth = min(empties, 5);
    int best_score = -999999;
    int best_x = -1, best_y = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                mat[i][j] = 'S';
                int add = simulate_SUS_for_move(mat, i, j, 'S');

                int new_s1 = s1 + (isP1turn ? add : 0);
                int new_s2 = s2 + (!isP1turn ? add : 0);

                int score = minimax_S(mat, depth - 1, new_s1, new_s2, false, -999999, 999999);

                mat[i][j] = '.';

                if (score > best_score) {
                    best_score = score;
                    best_x = i;
                    best_y = j;
                }
            }
        }
    }

    if (best_x != -1) {
        return new Move<char>(best_x, best_y, 'S');
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                return new Move<char>(i, j, 'S');
            }
        }
    }

    return nullptr;
}

// ========== STRATEGY FOR PLAYING AS 'U' ==========

bool SUS_AI_Player::find_defensive_U_move(const vector<vector<char>>& mat,
                                         int& rx, int& ry, char oppS) const {
    vector<pair<int, int>> blocking_moves;
    vector<pair<int, int>> safe_moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                int opp_score = simulate_SUS_for_move(mat, i, j, oppS);

                if (opp_score > 0) {
                    blocking_moves.push_back({i, j});
                }
                else if (!is_cell_adjacent_to_S(mat, i, j)) {
                    safe_moves.push_back({i, j});
                }
            }
        }
    }

    if (!blocking_moves.empty()) {
        auto move = blocking_moves[rand() % blocking_moves.size()];
        rx = move.first;
        ry = move.second;
        return true;
    }

    if (!safe_moves.empty()) {
        for (auto& move : safe_moves) {
            if (move.first == 1 && move.second == 1) {
                rx = move.first;
                ry = move.second;
                return true;
            }
        }

        auto move = safe_moves[rand() % safe_moves.size()];
        rx = move.first;
        ry = move.second;
        return true;
    }

    return false;
}

bool SUS_AI_Player::find_scoring_U_move(const vector<vector<char>>& mat,
                                       int& rx, int& ry) const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                int score = simulate_SUS_for_move(mat, i, j, 'U');
                if (score > 0) {
                    rx = i;
                    ry = j;
                    return true;
                }
            }
        }
    }

    return false;
}

bool SUS_AI_Player::find_safe_U_move(const vector<vector<char>>& mat,
                                    int& rx, int& ry, char oppS) const {
    vector<pair<int, int>> corner_moves;
    vector<pair<int, int>> edge_moves;
    vector<pair<int, int>> center_moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                bool adjacent_to_S = is_cell_adjacent_to_S(mat, i, j);

                if (!adjacent_to_S) {
                    if ((i == 0 && j == 0) || (i == 0 && j == 2) ||
                        (i == 2 && j == 0) || (i == 2 && j == 2)) {
                        corner_moves.push_back({i, j});
                    }
                    else if (i == 1 && j == 1) {
                        center_moves.push_back({i, j});
                    }
                    else {
                        edge_moves.push_back({i, j});
                    }
                }
            }
        }
    }

    if (!corner_moves.empty()) {
        auto move = corner_moves[rand() % corner_moves.size()];
        rx = move.first;
        ry = move.second;
        return true;
    }

    if (!center_moves.empty()) {
        rx = 1;
        ry = 1;
        return true;
    }

    if (!edge_moves.empty()) {
        auto move = edge_moves[rand() % edge_moves.size()];
        rx = move.first;
        ry = move.second;
        return true;
    }

    return false;
}

int SUS_AI_Player::evaluate_board_U_perspective(const vector<vector<char>>& mat,
                                               int current_s1, int current_s2) const {
    int score = current_s2 - current_s1;

    int danger = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == 'U' && is_cell_adjacent_to_S(mat, i, j)) {
                danger += 10;
            }
        }
    }
    score -= danger;

    score += count_potential_SUS(mat, 'U') * 5;

    return score;
}

int SUS_AI_Player::minimax_U(vector<vector<char>>& mat, int depth,
                            int s1, int s2, bool isMaximizing,
                            int alpha, int beta) {
    int empties = 0;
    for (auto& r : mat)
        for (char c : r)
            if (c == '.') empties++;

    if (empties == 0 || depth == 0) {
        return evaluate_board_U_perspective(mat, s1, s2);
    }

    if (isMaximizing) {
        int best = -999999;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (mat[i][j] == '.') {
                    if (is_cell_adjacent_to_S(mat, i, j)) {
                        continue;
                    }

                    mat[i][j] = 'U';
                    int add = simulate_SUS_for_move(mat, i, j, 'U');
                    int v = minimax_U(mat, depth - 1, s1, s2 + add, false, alpha, beta);
                    mat[i][j] = '.';

                    if (v > best) best = v;
                    if (best > alpha) alpha = best;
                    if (beta <= alpha) break;
                }
            }
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = 999999;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (mat[i][j] == '.') {
                    mat[i][j] = 'S';
                    int add = simulate_SUS_for_move(mat, i, j, 'S');
                    int v = minimax_U(mat, depth - 1, s1 + add, s2, true, alpha, beta);
                    mat[i][j] = '.';

                    if (v < best) best = v;
                    if (best < beta) beta = best;
                    if (beta <= alpha) break;
                }
            }
            if (beta <= alpha) break;
        }
        return best;
    }
}

Move<char>* SUS_AI_Player::get_best_move_as_U(const vector<vector<char>>& mat0,
                                             int s1, int s2, bool isP1turn) {
    vector<vector<char>> mat = mat0;

    int rx, ry;
    if (find_scoring_U_move(mat, rx, ry)) {
        return new Move<char>(rx, ry, 'U');
    }

    if (find_defensive_U_move(mat, rx, ry, 'S')) {
        return new Move<char>(rx, ry, 'U');
    }

    if (find_safe_U_move(mat, rx, ry, 'S')) {
        return new Move<char>(rx, ry, 'U');
    }

    int empties = 0;
    for (auto& r : mat)
        for (char c : r)
            if (c == '.') empties++;

    int depth = min(empties, 5);
    int best_score = -999999;
    int best_x = -1, best_y = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                if (is_cell_adjacent_to_S(mat, i, j)) {
                    continue;
                }

                mat[i][j] = 'U';
                int add = simulate_SUS_for_move(mat, i, j, 'U');

                int new_s1 = s1 + (isP1turn ? add : 0);
                int new_s2 = s2 + (!isP1turn ? add : 0);

                int score = minimax_U(mat, depth - 1, new_s1, new_s2, false, -999999, 999999);

                mat[i][j] = '.';

                if (score > best_score) {
                    best_score = score;
                    best_x = i;
                    best_y = j;
                }
            }
        }
    }

    if (best_x != -1) {
        return new Move<char>(best_x, best_y, 'U');
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.' && !is_cell_adjacent_to_S(mat, i, j)) {
                return new Move<char>(i, j, 'U');
            }
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                return new Move<char>(i, j, 'U');
            }
        }
    }

    return nullptr;
}

// ========== MAIN FUNCTION ==========

Move<char>* SUS_AI_Player::get_best_move(const vector<vector<char>>& boardMatrix,
                                         int score1, int score2, bool isPlayer1Turn) {
    char myLetter = get_fixed_letter();

    if (myLetter == 'S') {
        return get_best_move_as_S(boardMatrix, score1, score2, isPlayer1Turn);
    }
    else {  // myLetter == 'U'
        return get_best_move_as_U(boardMatrix, score1, score2, isPlayer1Turn);
    }
}

// ============================
// SUS_UI Implementation
// ============================

SUS_UI::SUS_UI() : UI<char>("Welcome to SUS Game!", 3) {}

Player<char>* SUS_UI::create_player(string& name, char symbol, PlayerType type) {
    static char p1_letter = 0;

    if (symbol == 'X') {
        char fixed;
        cout << "Player 1, choose your letter (S/U): ";
        cin >> fixed;
        fixed = toupper(fixed);

        while (fixed != 'S' && fixed != 'U') {
            cout << "Invalid letter! Only S or U allowed.\n";
            cout << "Player 1, choose your letter (S/U): ";
            cin >> fixed;
            fixed = toupper(fixed);
        }

        p1_letter = fixed;
        if (type == PlayerType::HUMAN)
            return new SUS_Player(name, symbol, type, fixed);
        else
            return new SUS_AI_Player(name, symbol, fixed);
    }

    char fixed = (p1_letter == 'S' ? 'U' : 'S');
    cout << "Player 2 will use: " << fixed << "\n";
    if (type == PlayerType::HUMAN)
        return new SUS_Player(name, symbol, type, fixed);
    else
        return new SUS_AI_Player(name, symbol, fixed);
}

Move<char>* SUS_UI::get_move(Player<char>* player) {
    int x, y;
    SUS_Player* sp = dynamic_cast<SUS_Player*>(player);
    if (!sp) return nullptr;

    char c = sp->get_fixed_letter();

    cout << "\n" << player->get_name() << "'s turn (" << c << ")\n";

    if (player->get_type() == PlayerType::HUMAN) {
        while (true) {
            cout << "Enter x y (0-2): ";
            if (!(cin >> x >> y)) {
                cout << "Invalid input! Numbers only.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (x < 0 || x > 2 || y < 0 || y > 2) {
                cout << "Coordinates out of board! Choose between 0 and 2.\n";
                continue;
            }

            if (player->get_board_ptr()->get_board_matrix()[x][y] != '.') {
                cout << "Cell already taken! Choose another.\n";
                continue;
            }

            break;
        }

        return new Move<char>(x, y, c);
    }

    else {
        cout << "\nComputer " << player->get_name() << "'s turn (" << c << ")\n";
        auto mat = player->get_board_ptr()->get_board_matrix();
        int s1 = ((SUS_Board*)player->get_board_ptr())->get_score1();
        int s2 = ((SUS_Board*)player->get_board_ptr())->get_score2();
        SUS_AI_Player* ai = dynamic_cast<SUS_AI_Player*>(player);

        if (!ai) {
            vector<pair<int,int>> empty;
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    if (mat[i][j] == '.') empty.push_back({i,j});
            if (!empty.empty()) {
                auto p = empty[rand() % empty.size()];
                return new Move<char>(p.first, p.second, c);
            }
            return new Move<char>(0,0,c);
        }

        bool isP1 = (player->get_symbol() == 'X');
        Move<char>* mv = ai->get_best_move(mat, s1, s2, isP1);

        if (!mv) {
            vector<pair<int,int>> empty;
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    if (mat[i][j] == '.') empty.push_back({i,j});
            if (!empty.empty()) {
                auto p = empty[rand() % empty.size()];
                return new Move<char>(p.first, p.second, c);
            }
            return new Move<char>(0,0,c);
        }

        cout << "Computer plays " << c << " at ("
             << mv->get_x() << "," << mv->get_y() << ")\n";
        return mv;
    }
}