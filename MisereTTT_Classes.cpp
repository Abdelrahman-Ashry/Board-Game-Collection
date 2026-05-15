#include "MisereTTT_Classes.h"
#include <iostream>
#include <cctype>
#include <limits>
#include <algorithm>
using namespace std;

// ============================
// Board Implementation
// ============================

Misere_Board::Misere_Board() : Board(3, 3)
{
    for (auto& row : board)
        for (auto& c : row)
            c = blank_symbol;
}

bool Misere_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char sym = move->get_symbol();

    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] != blank_symbol) return false;

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool Misere_Board::check_three_in_row_for_symbol(char sym) const {
    // rows
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) return true;
    }
    // columns
    for (int j = 0; j < 3; ++j) {
        if (board[0][j] == sym && board[1][j] == sym && board[2][j] == sym) return true;
    }
    // diagonals
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) return true;
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) return true;

    return false;
}

bool Misere_Board::is_lose(Player<char>* player) {
    char sym = player->get_symbol();
    return check_three_in_row_for_symbol(sym);
}

// For GameManager compatibility: after current player's move, if opponent has a 3-in-row
// then current player "wins" (because opponent must have done that on their previous move).
// But normally in gameplay the losing moment is when a player makes 3-in-row and loses immediately.
// Implementing is_win as "opponent has 3" keeps consistent with checks in GameManager.
bool Misere_Board::is_win(Player<char>* player) {
    char opp = opponent_symbol(player->get_symbol());
    return check_three_in_row_for_symbol(opp);
}

bool Misere_Board::is_draw(Player<char>* player) {
    // Draw if board full and nobody lost
    if (n_moves < rows * columns) return false;
    // ensure neither symbol has 3-in-row
    return !(check_three_in_row_for_symbol('X') || check_three_in_row_for_symbol('O'));
}

bool Misere_Board::game_is_over(Player<char>* player)
{
    return is_lose(player) || is_draw(player);
}

//===============================================================

// ----------------------------------------------------
// UI IMPLEMENTATION
// ----------------------------------------------------

Misere_UI::Misere_UI() : UI<char>("Welcome to Misere Tic-Tac-Toe (avoid 3-in any rows-colons-diagonals)!", 3) {}

// Create player: if COMPUTER chosen -> return AI player, otherwise human
Player<char>* Misere_UI::create_player(string& name, char symbol, PlayerType type)
{
    if (type == PlayerType::HUMAN) {
        cout << "Creating human player: " << name << " (" << symbol << ")\n";
        return new Player<char>(name, symbol, type);
    }

    // For COMPUTER (or AI) create our smart AI player
    cout << "Creating computer (AI) player: " << name << " (" << symbol << ")\n";
    return new Misere_AI_Player(name, symbol);
}

// get_move: humans input; computers use AI
Move<char>* Misere_UI::get_move(Player<char>* player) {
    int x = 0, y = 0;
    char sym = player->get_symbol();

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\n" << player->get_name() << "'s turn (" << sym << ")\n";

        while (true) {
            cout << "Enter coordinates x y (0 to 2): ";
            if (!(cin >> x >> y)) {
                cout << "Invalid input. Enter two integers.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (x < 0 || x > 2 || y < 0 || y > 2) {
                cout << "Coordinates must be between 0 and 2.\n";
                continue;
            }

            // check if cell is already taken
            if (player->get_board_ptr()->get_board_matrix()[x][y] != '.') {
                cout << "This cell is already taken! Choose another.\n";
                continue;
            }

            break;
        }
        return new Move<char>(x, y, sym);
    }

    else {
        // Computer (AI) move using minimax
        cout << "\nComputer " << player->get_name() << "'s turn (" << sym << ")\n";

        // dynamic_cast to our AI class
        Misere_AI_Player* aiP = dynamic_cast<Misere_AI_Player*>(player);
        if (!aiP) {
            // fallback to random (should not happen if create_player used above)
            vector<pair<int,int>> empties;
            auto mat = player->get_board_ptr()->get_board_matrix();
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    if (mat[i][j] == '.')
                        empties.emplace_back(i,j);
            if (empties.empty()) {
                x = 0; y = 0;
            } else {
                int idx = rand() % empties.size();
                x = empties[idx].first;
                y = empties[idx].second;
            }
            cout << "Computer (fallback random) chooses (" << x << ", " << y << ")\n";
            return new Move<char>(x, y, sym);
        }

        // Get current board matrix
        auto mat = player->get_board_ptr()->get_board_matrix();
        Move<char>* mv = aiP->get_best_move(mat);

        // Safety: if AI failed to find move (shouldn't), fallback to random
        if (!mv) {
            vector<pair<int,int>> empties;
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    if (mat[i][j] == '.')
                        empties.emplace_back(i,j);
            if (empties.empty()) {
                x = 0; y = 0;
            } else {
                int idx = rand() % empties.size();
                x = empties[idx].first;
                y = empties[idx].second;
            }
            cout << "Computer (fallback random) chooses (" << x << ", " << y << ")\n";
            return new Move<char>(x, y, sym);
        }

        cout << "Computer chooses (" << mv->get_x() << ", " << mv->get_y() << ")\n";
        return mv;
    }
}


// =================================================
// Misere_AI_Player implementation
// =================================================

Misere_AI_Player::Misere_AI_Player(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

// Public: find best move given current board matrix
Move<char>* Misere_AI_Player::get_best_move(const vector<vector<char>>& boardMatrix) {
    char ai = this->symbol;
    char human = (ai == 'X' ? 'O' : 'X');

    int bestScore = -100000;
    int bestX = -1, bestY = -1;

    // work on a local copy
    vector<vector<char>> mat = boardMatrix;

    // Try all empty cells
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (mat[i][j] == '.') {
                mat[i][j] = ai;
                int score = minimax(mat, false, ai, human, 0, -100000, 100000);
                mat[i][j] = '.';
                if (score > bestScore) {
                    bestScore = score;
                    bestX = i;
                    bestY = j;
                }
            }
        }
    }

    if (bestX == -1) return nullptr; // no move found
    return new Move<char>(bestX, bestY, ai);
}

// Check if a player has a 3-in-row in the given matrix
bool Misere_AI_Player::has_three(const vector<vector<char>>& mat, char s) const {
    // rows
    for (int i = 0; i < 3; ++i)
        if (mat[i][0] == s && mat[i][1] == s && mat[i][2] == s) return true;
    // cols
    for (int j = 0; j < 3; ++j)
        if (mat[0][j] == s && mat[1][j] == s && mat[2][j] == s) return true;
    // diags
    if (mat[0][0] == s && mat[1][1] == s && mat[2][2] == s) return true;
    if (mat[0][2] == s && mat[1][1] == s && mat[2][0] == s) return true;
    return false;
}

// Evaluation function for Misère:
// - if AI made 3 -> very bad (-10)
// - if human made 3 -> very good (+10)
// - else 0
int Misere_AI_Player::evaluate_matrix(const vector<vector<char>>& mat, char aiSym, char humanSym) const {
    if (has_three(mat, aiSym)) return -10;
    if (has_three(mat, humanSym)) return +10;
    return 0;
}

// Minimax with alpha-beta pruning working on matrix copy.
// isMaximizing == true => AI's turn to place (we assume maximizing aims to get +10)
int Misere_AI_Player::minimax(vector<vector<char>>& mat, bool isMaximizing, char aiSym, char humanSym, int depth, int alpha, int beta) {
    int eval = evaluate_matrix(mat, aiSym, humanSym);
    if (eval == 10 || eval == -10) return eval;

    // check moves left
    bool movesLeft = false;
    for (int i = 0; i < 3 && !movesLeft; ++i)
        for (int j = 0; j < 3; ++j)
            if (mat[i][j] == '.') { movesLeft = true; break; }

    if (!movesLeft) return 0; // draw

    if (isMaximizing) {
        int best = -100000;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (mat[i][j] == '.') {
                    mat[i][j] = aiSym;
                    int val = minimax(mat, false, aiSym, humanSym, depth + 1, alpha, beta);
                    mat[i][j] = '.';
                    best = max(best, val);
                    alpha = max(alpha, best);
                    if (beta <= alpha) return best; // prune
                }
            }
        }
        return best;
    } else {
        int best = 100000;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (mat[i][j] == '.') {
                    mat[i][j] = humanSym;
                    int val = minimax(mat, true, aiSym, humanSym, depth + 1, alpha, beta);
                    mat[i][j] = '.';
                    best = min(best, val);
                    beta = min(beta, best);
                    if (beta <= alpha) return best; // prune
                }
            }
        }
        return best;
    }
}
