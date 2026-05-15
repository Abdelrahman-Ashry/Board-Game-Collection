#include "PyramidTTT_Classes.h"
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <algorithm>
#include <climits>
#include <ctime>

using namespace std;

Pyramid_Board::Pyramid_Board() : Board(3, 5) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;

    // mark invalid positions with space (keeps display consistent with older code)
    board[0][0] = ' '; board[0][1] = ' '; board[0][3] = ' '; board[0][4] = ' ';
    board[1][0] = ' '; board[1][4] = ' ';
}

bool Pyramid_Board::is_valid_position(int x, int y) {
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (x == 0) return y == 2;
    if (x == 1) return y >= 1 && y <= 3;
    return true;
}

bool Pyramid_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char symbol = move->get_symbol();

    if (!is_valid_position(x, y)) {
        cout << "Invalid coordinates! This position is not part of the pyramid.\n";
        return false;
    }

    if (board[x][y] != blank_symbol && board[x][y] != ' ') {
        cout << "Cell already occupied! Choose an empty cell.\n";
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool Pyramid_Board::is_win(Player<char>* player) {
    char symbol = player->get_symbol();

    // Middle row (row 1): positions 1,2,3
    if (board[1][1] == symbol && board[1][2] == symbol && board[1][3] == symbol) return true;

    // Base row (row 2): three-in-a-row possibilities starting at 0..2
    for (int start = 0; start <= 2; ++start) {
        if (board[2][start] == symbol && board[2][start+1] == symbol && board[2][start+2] == symbol) return true;
    }

    // Vertical center (col 2): 0,1,2
    if (board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol) return true;

    // Diagonals from top
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) return true;
    if (board[0][2] == symbol && board[1][3] == symbol && board[2][4] == symbol) return true;

    // Diagonals partly in base
    if (board[1][1] == symbol && board[2][0] == symbol && board[2][1] == symbol) return true;
    if (board[1][3] == symbol && board[2][3] == symbol && board[2][4] == symbol) return true;

    return false;
}

bool Pyramid_Board::is_draw(Player<char>* player) {
    // total valid positions = 9
    return n_moves >= 9 && !is_win(player);
}

bool Pyramid_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

bool Pyramid_Board::is_lose(Player<char>* player) {
    return false;
}

void Pyramid_Board::display_board() {
    cout << "\nPyramid Board:\n";
    cout << "    0   1   2   3   4\n";
    cout << "  +---+---+---+---+---+\n";

    for (int i = 0; i < rows; ++i) {
        cout << i << " |";
        for (int j = 0; j < columns; ++j) {
            if ((i == 0 && j == 2) ||
                (i == 1 && j >= 1 && j <= 3) ||
                (i == 2)) {
                cout << " " << board[i][j] << " |";
            } else {
                cout << "   |";
            }
        }
        cout << "\n  +---+---+---+---+---+\n";
    }
    cout << endl;
}

// ---------------- UI / AI ----------------

Pyramid_UI::Pyramid_UI() : UI<char>("Welcome to Pyramid Tic-Tac-Toe!", 3) {
    std::srand((unsigned)std::time(nullptr));
}

Player<char>* Pyramid_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";
    return new Pyramid_Player(name, symbol, type);
}

// Helpers that operate on a matrix copy

bool Pyramid_UI::is_valid_pos_on_matrix(int x, int y, const vector<vector<char>>& mat) const {
    if (x < 0 || x >= (int)mat.size() || y < 0 || y >= (int)mat[0].size()) return false;
    if (x == 0) return y == 2;
    if (x == 1) return y >= 1 && y <= 3;
    return true;
}

bool Pyramid_UI::is_win_on_matrix(const vector<vector<char>>& mat, char sym) const {
    // Middle row 1
    if (mat[1][1] == sym && mat[1][2] == sym && mat[1][3] == sym) return true;

    // Base row 2: three-in-a-row
    for (int start = 0; start <= 2; ++start) {
        if (mat[2][start] == sym && mat[2][start+1] == sym && mat[2][start+2] == sym) return true;
    }

    // Vertical center
    if (mat[0][2] == sym && mat[1][2] == sym && mat[2][2] == sym) return true;

    // Diagonals from top
    if (mat[0][2] == sym && mat[1][1] == sym && mat[2][0] == sym) return true;
    if (mat[0][2] == sym && mat[1][3] == sym && mat[2][4] == sym) return true;

    // partial diagonals
    if (mat[1][1] == sym && mat[2][0] == sym && mat[2][1] == sym) return true;
    if (mat[1][3] == sym && mat[2][3] == sym && mat[2][4] == sym) return true;

    return false;
}

vector<pair<int,int>> Pyramid_UI::generate_moves_on_matrix(const vector<vector<char>>& mat) const {
    vector<pair<int,int>> moves;
    // Valid positions list
    vector<pair<int,int>> valid_positions = { {0,2}, {1,1}, {1,2}, {1,3},
                                             {2,0}, {2,1}, {2,2}, {2,3}, {2,4} };
    for (auto &p : valid_positions) {
        int x = p.first, y = p.second;
        if (is_valid_pos_on_matrix(x,y,mat) && (mat[x][y] == '.' )) {
            moves.emplace_back(x,y);
        }
    }
    return moves;
}

void Pyramid_UI::apply_move_on_matrix(vector<vector<char>>& mat, int x, int y, char sym) const {
    if (is_valid_pos_on_matrix(x,y,mat)) mat[x][y] = sym;
}

// Full-depth Minimax with alpha-beta (returns score from perspective of mySym)
int Pyramid_UI::minimax_on_matrix(vector<vector<char>>& mat, char mySym, char oppSym, bool maximizing, int alpha, int beta) {
    // Terminal checks
    if (is_win_on_matrix(mat, mySym)) return 1000;
    if (is_win_on_matrix(mat, oppSym)) return -1000;

    auto moves = generate_moves_on_matrix(mat);
    if (moves.empty()) return 0; // draw

    if (maximizing) {
        int best = INT_MIN;
        for (auto &m : moves) {
            vector<vector<char>> child = mat;
            apply_move_on_matrix(child, m.first, m.second, mySym);
            int val = minimax_on_matrix(child, mySym, oppSym, false, alpha, beta);
            best = max(best, val);
            alpha = max(alpha, val);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = INT_MAX;
        for (auto &m : moves) {
            vector<vector<char>> child = mat;
            apply_move_on_matrix(child, m.first, m.second, oppSym);
            int val = minimax_on_matrix(child, mySym, oppSym, true, alpha, beta);
            best = min(best, val);
            beta = min(beta, val);
            if (beta <= alpha) break;
        }
        return best;
    }
}

Move<char>* Pyramid_UI::get_move(Player<char>* player) {
    int x = -1, y = -1;
    char symbol = player->get_symbol();

    // show board
    Pyramid_Board* pyramid_board = dynamic_cast<Pyramid_Board*>(player->get_board_ptr());
    if (pyramid_board) pyramid_board->display_board();

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\n" << player->get_name() << "'s turn!\n";

        // get current board matrix
        auto current_board = player->get_board_ptr()->get_board_matrix();

        // print available positions (same style as previous code)
        cout << "Available positions:\n";
        if (current_board[0][2] == '.') cout << "Row 0: (0,2) - Top\n";

        vector<pair<int,int>> row1 = {{1,1},{1,2},{1,3}};
        bool any1=false;
        cout << "Row 1: ";
        for (auto &p: row1) {
            if (current_board[p.first][p.second] == '.') {
                cout << "("<<p.first<<","<<p.second<<") ";
                any1=true;
            }
        }
        if (!any1) cout << "none";
        cout << " - Middle\n";

        vector<pair<int,int>> row2 = {{2,0},{2,1},{2,2},{2,3},{2,4}};
        bool any2=false;
        cout << "Row 2: ";
        for (auto &p: row2) {
            if (current_board[p.first][p.second] == '.') {
                cout << "("<<p.first<<","<<p.second<<") ";
                any2=true;
            }
        }
        if (!any2) cout << "none";
        cout << " - Base\n";

        // input loop
        while (true) {
            cout << "Enter coordinates (x y): ";
            if (!(cin >> x >> y)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                cout << "Invalid input. Enter two numbers.\n";
                continue;
            }
            if (!pyramid_board->is_valid_position(x,y)) {
                cout << "Not a valid pyramid position. Try again.\n";
                continue;
            }
            if (current_board[x][y] != '.') {
                cout << "Position occupied. Try again.\n";
                continue;
            }
            break;
        }

        cout << "Move registered: " << symbol << " at (" << x << "," << y << ")\n";
        return new Move<char>(x,y,symbol);
    } else {
        cout << "\nComputer " << player->get_name() << "'s turn (" << symbol << ")\n";

        // prepare matrix
        vector<vector<char>> mat = player->get_board_ptr()->get_board_matrix();
        char mySym = symbol;
        char oppSym = (symbol == 'X' ? 'O' : 'X');

        // 1) immediate win if possible
        auto moves = generate_moves_on_matrix(mat);
        for (auto &m: moves) {
            auto temp = mat;
            apply_move_on_matrix(temp, m.first, m.second, mySym);
            if (is_win_on_matrix(temp, mySym)) {
                x = m.first; y = m.second;
                cout << "Computer plays winning move (" << x << "," << y << ")\n";
                return new Move<char>(x,y,mySym);
            }
        }

        // 2) block opponent immediate win
        for (auto &m: moves) {
            auto temp = mat;
            apply_move_on_matrix(temp, m.first, m.second, oppSym);
            if (is_win_on_matrix(temp, oppSym)) {
                x = m.first; y = m.second;
                cout << "Computer blocks opponent at (" << x << "," << y << ")\n";
                return new Move<char>(x,y,mySym);
            }
        }

        // 3) minimax full-depth (game small enough)
        int bestScore = INT_MIN;
        pair<int,int> bestMove = {-1,-1};
        for (auto &m: moves) {
            auto child = mat;
            apply_move_on_matrix(child, m.first, m.second, mySym);
            int score = minimax_on_matrix(child, mySym, oppSym, false, INT_MIN, INT_MAX);
            if (score > bestScore) {
                bestScore = score;
                bestMove = m;
            }
        }

        if (bestMove.first != -1) {
            x = bestMove.first; y = bestMove.second;
            cout << "Computer chooses (" << x << "," << y << ") score=" << bestScore << "\n";
            return new Move<char>(x,y,mySym);
        }

        // 4) fallback random (should not usually happen)
        vector<pair<int,int>> valid_positions = { {0,2}, {1,1}, {1,2}, {1,3},
                                                 {2,0}, {2,1}, {2,2}, {2,3}, {2,4} };
        for (int attempts = 0; attempts < (int)valid_positions.size(); ++attempts) {
            int idx = rand() % valid_positions.size();
            auto p = valid_positions[idx];
            if (mat[p.first][p.second] == '.') {
                cout << "Computer fallback chooses (" << p.first << "," << p.second << ")\n";
                return new Move<char>(p.first, p.second, mySym);
            }
        }

        // last resort: first available
        for (auto &p: valid_positions) {
            if (mat[p.first][p.second] == '.') return new Move<char>(p.first, p.second, mySym);
        }

        // no moves (shouldn't happen)
        return new Move<char>(-1,-1,mySym);
    }
}
