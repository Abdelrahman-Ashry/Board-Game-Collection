#include "Four_In_A_Row.h"
#include <iostream>
#include <limits>
#include <climits>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

//=============================================================
//   BOARD IMPLEMENTATION
//=============================================================

FourInARow_Board::FourInARow_Board() : Board<char>(6, 7) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = '.';
}

bool FourInARow_Board::update_board(Move<char>* move) {
    int col = move->get_y();

    if (col < 0 || col >= columns)
        return false;

    for (int row = rows - 1; row >= 0; row--) {
        if (board[row][col] == '.') {
            board[row][col] = move->get_symbol();
            n_moves++;
            return true;
        }
    }
    return false;
}

bool FourInARow_Board::is_win(Player<char>* player) {
    char sym = player->get_symbol();

    // Horizontal
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < columns - 3; c++)
            if (board[r][c] == sym && board[r][c + 1] == sym &&
                board[r][c + 2] == sym && board[r][c + 3] == sym)
                return true;

    // Vertical
    for (int r = 0; r < rows - 3; r++)
        for (int c = 0; c < columns; c++)
            if (board[r][c] == sym && board[r + 1][c] == sym &&
                board[r + 2][c] == sym && board[r + 3][c] == sym)
                return true;

    // Diagonal
    for (int r = 3; r < rows; r++)
        for (int c = 0; c < columns - 3; c++)
            if (board[r][c] == sym && board[r - 1][c + 1] == sym &&
                board[r - 2][c + 2] == sym && board[r - 3][c + 3] == sym)
                return true;

    // Diagonal
    for (int r = 0; r < rows - 3; r++)
        for (int c = 0; c < columns - 3; c++)
            if (board[r][c] == sym && board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym)
                return true;

    return false;
}

bool FourInARow_Board::is_lose(Player<char>* player)
{
    return false;
}

bool FourInARow_Board::is_draw(Player<char>* player) {
    return n_moves == rows * columns;
}

bool FourInARow_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

//=============================================================
//   PLAYER IMPLEMENTATION
//=============================================================

FourInARow_Player::FourInARow_Player(string name, char symbol, PlayerType type)
    : Player(name, symbol, type) {
}

//=============================================================
//   UI + SMART AI IMPLEMENTATION
//=============================================================

FourInARow_UI::FourInARow_UI()
    : UI<char>("\nWelcome to Four-In-A-Row!", 2) {
    // seed random for fallback
    std::srand((unsigned)std::time(nullptr));
}

Player<char>* FourInARow_UI::create_player(string& name, char symbol, PlayerType type) {
    return new FourInARow_Player(name, symbol, type);
}

// simulate drop: returns row index placed or -1 if column full
int FourInARow_UI::simulate_drop(vector<vector<char>> &mat, int col, char sym) {
    int rows = (int)mat.size();
    if (col < 0 || col >= (int)mat[0].size()) return -1;
    if (mat[0][col] != '.') return -1;
    for (int r = rows - 1; r >= 0; --r) {
        if (mat[r][col] == '.') {
            mat[r][col] = sym;
            return r;
        }
    }
    return -1;
}

// check win on a given matrix for symbol
bool FourInARow_UI::is_win_on_matrix(const vector<vector<char>> &mat, char sym) {
    int rows = (int)mat.size();
    int cols = (int)mat[0].size();

    // horizontal
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c <= cols - 4; ++c)
            if (mat[r][c] == sym && mat[r][c+1] == sym && mat[r][c+2] == sym && mat[r][c+3] == sym)
                return true;

    // vertical
    for (int r = 0; r <= rows - 4; ++r)
        for (int c = 0; c < cols; ++c)
            if (mat[r][c] == sym && mat[r+1][c] == sym && mat[r+2][c] == sym && mat[r+3][c] == sym)
                return true;

    // diag /
    for (int r = 3; r < rows; ++r)
        for (int c = 0; c <= cols - 4; ++c)
            if (mat[r][c] == sym && mat[r-1][c+1] == sym && mat[r-2][c+2] == sym && mat[r-3][c+3] == sym)
                return true;

    // diag
    for (int r = 0; r <= rows - 4; ++r)
        for (int c = 0; c <= cols - 4; ++c)
            if (mat[r][c] == sym && mat[r+1][c+1] == sym && mat[r+2][c+2] == sym && mat[r+3][c+3] == sym)
                return true;

    return false;
}

// Heuristic evaluation: positive = good for mySym
int FourInARow_UI::evaluate_board(const vector<vector<char>> &mat, char mySym) {
    char oppSym = (mySym == 'X' ? 'O' : 'X');
    int rows = (int)mat.size();
    int cols = (int)mat[0].size();

    auto score_window = [&](int countMy, int countOpp, int empties)->int{
        if (countMy == 4) return 100000;
        if (countOpp == 4) return -100000;
        if (countMy == 3 && empties == 1) return 100;
        if (countOpp == 3 && empties == 1) return -200; // block opponent higher priority
        if (countMy == 2 && empties == 2) return 10;
        if (countOpp == 2 && empties == 2) return -10;
        return 0;
    };

    int score = 0;

    // horizontal windows
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            int cntMy = 0, cntOpp = 0, empt = 0;
            for (int k = 0; k < 4; ++k) {
                if (mat[r][c+k] == mySym) ++cntMy;
                else if (mat[r][c+k] == oppSym) ++cntOpp;
                else ++empt;
            }
            score += score_window(cntMy, cntOpp, empt);
        }
    }

    // vertical windows
    for (int c = 0; c < cols; ++c) {
        for (int r = 0; r <= rows - 4; ++r) {
            int cntMy = 0, cntOpp = 0, empt = 0;
            for (int k = 0; k < 4; ++k) {
                if (mat[r+k][c] == mySym) ++cntMy;
                else if (mat[r+k][c] == oppSym) ++cntOpp;
                else ++empt;
            }
            score += score_window(cntMy, cntOpp, empt);
        }
    }

    // diag \ windows
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            int cntMy = 0, cntOpp = 0, empt = 0;
            for (int k = 0; k < 4; ++k) {
                if (mat[r+k][c+k] == mySym) ++cntMy;
                else if (mat[r+k][c+k] == oppSym) ++cntOpp;
                else ++empt;
            }
            score += score_window(cntMy, cntOpp, empt);
        }
    }

    // diag / windows
    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            int cntMy = 0, cntOpp = 0, empt = 0;
            for (int k = 0; k < 4; ++k) {
                if (mat[r-k][c+k] == mySym) ++cntMy;
                else if (mat[r-k][c+k] == oppSym) ++cntOpp;
                else ++empt;
            }
            score += score_window(cntMy, cntOpp, empt);
        }
    }

    return score;
}

// Minimax with alpha-beta on matrix copies
int FourInARow_UI::minimax(vector<vector<char>> &mat, int depth, int alpha, int beta, bool maximizingPlayer, char mySym, char oppSym) {
    // Terminal checks
    if (is_win_on_matrix(mat, mySym)) return 100000;
    if (is_win_on_matrix(mat, oppSym)) return -100000;

    // Available moves?
    vector<int> validCols;
    int cols = (int)mat[0].size();
    for (int c = 0; c < cols; ++c) if (mat[0][c] == '.') validCols.push_back(c);

    if (validCols.empty()) return 0; // draw

    if (depth == 0) return evaluate_board(mat, mySym);

    if (maximizingPlayer) {
        int maxEval = INT_MIN;
        for (int c : validCols) {
            vector<vector<char>> child = mat;
            simulate_drop(child, c, mySym);
            int eval = minimax(child, depth - 1, alpha, beta, false, mySym, oppSym);
            maxEval = max(maxEval, eval);
            alpha = max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int minEval = INT_MAX;
        for (int c : validCols) {
            vector<vector<char>> child = mat;
            simulate_drop(child, c, oppSym);
            int eval = minimax(child, depth - 1, alpha, beta, true, mySym, oppSym);
            minEval = min(minEval, eval);
            beta = min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

// AI entry point: tries win, block, then minimax-based best column, then fallback preferred, then random
int FourInARow_UI::AI_choose_column(Board<char>* b, char mySym) {
    auto mat = b->get_board_matrix();
    int rows = b->get_rows();
    int cols = b->get_columns();
    char oppSym = (mySym == 'X' ? 'O' : 'X');

    // list valid columns
    vector<int> validCols;
    for (int c = 0; c < cols; ++c) if (mat[0][c] == '.') validCols.push_back(c);

    // 1) immediate win
    for (int c : validCols) {
        auto temp = mat;
        simulate_drop(temp, c, mySym);
        if (is_win_on_matrix(temp, mySym)) return c;
    }

    // 2) immediate block
    for (int c : validCols) {
        auto temp = mat;
        simulate_drop(temp, c, oppSym);
        if (is_win_on_matrix(temp, oppSym)) return c;
    }

    // 3) minimax search to choose best column
    int bestScore = INT_MIN;
    int bestCol = -1;
    int searchDepth = 6; // tweakable: 6 is a balance between strength and speed
    for (int c : validCols) {
        auto child = mat;
        simulate_drop(child, c, mySym);
        int score = minimax(child, searchDepth - 1, INT_MIN, INT_MAX, false, mySym, oppSym);
        if (score > bestScore) {
            bestScore = score;
            bestCol = c;
        }
    }
    if (bestCol != -1) return bestCol;

    // 4) fallback preferred columns order (center-first)
    int pref[7] = {3,2,4,1,5,0,6};
    for (int i = 0; i < 7; ++i) {
        int c = pref[i];
        if (c >= 0 && c < cols && mat[0][c] == '.') return c;
    }

    // 5) complete fallback random
    if (!validCols.empty()) return validCols[rand() % validCols.size()];

    return 0;
}

//=============================================================
//   UI IMPLEMENTATION
//=============================================================

Move<char>* FourInARow_UI::get_move(Player<char>* player) {
    int col;
    char symbol = player->get_symbol();
    Board<char>* b = player->get_board_ptr();

    if (player->get_type() == PlayerType::HUMAN) {
        while (true) {
            cout << player->get_name() << " (" << symbol << ") enter column (0-6): ";

            if (!(cin >> col)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter a NUMBER.\n";
                continue;
            }

            if (col < 0 || col >= b->get_columns()) {
                cout << "Column out of range! Try again.\n";
                continue;
            }

            auto mat = b->get_board_matrix();

            if (mat[0][col] != '.') {
                cout << "Column is full! Choose another.\n";
                continue;
            }

            break;
        }
    }
    else {
        cout << "\nComputer " << player->get_name() << "'s turn (" << symbol << ")\n";

        col = AI_choose_column(b, symbol);
        cout << "Computer chose column (" << col << ")\n";
    }

    int row_to_place = -1;
    auto mat = b->get_board_matrix();
    for (int r = b->get_rows() - 1; r >= 0; r--) {
        if (mat[r][col] == '.') {
            row_to_place = r;
            break;
        }
    }

    return new Move<char>(row_to_place, col, symbol);
}
