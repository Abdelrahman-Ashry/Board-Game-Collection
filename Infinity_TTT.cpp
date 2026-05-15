#include "Infinity_TTT.h"
#include <iostream>
#include <limits>
#include <cctype>

using namespace std;


Infinity_TTT_Board::Infinity_TTT_Board() : Board(3, 3) {
    for (auto& row : board)
        for (auto& c : row)
            c = blank_symbol;
}

bool Infinity_TTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();
    // Out of bounds
    if (x < 0 || x >= rows || y < 0 || y >= columns)
        return false;

    // Occupied cell
    if (board[x][y] != blank_symbol)
        return false;

    // Place mark
    board[x][y] = mark;
    n_moves++;

    // Save move in history
    queue<pair<int, int>>& q = (mark == 'X' ? moves_history_X : moves_history_O);
    q.push({ x, y });

    // Remove oldest move if > 3
    if (q.size() > 3) {
        auto old_move = q.front();
        q.pop();
        board[old_move.first][old_move.second] = blank_symbol;
    }

    return true;
}

bool Infinity_TTT_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();

    // Row win
    for (int r = 0; r < 3; r++)
        if (board[r][0] == s && board[r][1] == s && board[r][2] == s)
            return true;

    // Column win
    for (int c = 0; c < 3; c++)
        if (board[0][c] == s && board[1][c] == s && board[2][c] == s)
            return true;

    // Diagonal win
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;

    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    return false;
}

bool Infinity_TTT_Board::is_draw(Player<char>* player) {
    return false;
}

bool Infinity_TTT_Board::game_is_over(Player<char>* player) {
    return is_win(player);
}

/* ================= UI IMPLEMENTATION ================= */

Infinity_TTT_UI::Infinity_TTT_UI()
    : UI<char>("Welcome to Infinity Tic-Tac-Toe", 3) {}

Player<char>* Infinity_TTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating "
        << (type == PlayerType::HUMAN ? "Human" : "Computer")
        << " Player: " << name << " (" << symbol << ")" << endl;

    return new Infinity_TTT_Player(name, symbol, type);
}

Move<char>* Infinity_TTT_UI::get_move(Player<char>* player) {
    int x, y;
    char symbol = player->get_symbol();
    Board<char>* b = player->get_board_ptr();

    if (player->get_type() == PlayerType::HUMAN) {

        while (true) {
            cout << player->get_name() << " (" << symbol << ") enter move (x y): ";

            if (!(cin >> x >> y)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Please enter numbers only.\n";
                continue;
            }

            if (x < 0 || x >= b->get_rows() || y < 0 || y >= b->get_columns()) {
                cout << "Coordinates are out of the board! Try again.\n";
                continue;
            }

            if (b->get_board_matrix()[x][y] != '.') {
                cout << "Cell already taken! Choose another.\n";
                continue;
            }

            break;
        }
    }
    else {
        cout << "\nComputer " << player->get_name() << "'s turn (" << symbol << ")\n";

        auto mat = b->get_board_matrix();
        int R = mat.size();
        int C = mat[0].size();

        do {
            x = rand() % R;
            y = rand() % C;
        } while (mat[x][y] != '.');

        cout << "Computer chose (" << x << ", " << y << ")\n";
    }

    return new Move<char>(x, y, symbol);
}
