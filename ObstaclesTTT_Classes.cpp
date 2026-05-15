#include "ObstaclesTTT_Classes.h"
#include "BoardGame_Classes.h"
#include <iostream>
#include <limits>

using namespace std;

Obstacles_Board::Obstacles_Board() : Board(6,6) {
    for (auto& row : board)
        for (auto& c : row)
            c = blank_symbol;
}

bool Obstacles_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char s = move->get_symbol();

    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] != '.') return false;

    board[x][y] = s;
    n_moves++;
    return true;
}

void Obstacles_Board::add_obstacles() {
    int added = 0;
    while (added < 2) {
        int x = rand() % 6;
        int y = rand() % 6;
        if (board[x][y] == '.') {
            board[x][y] = '#';
            added++;
        }
    }
}

bool Obstacles_Board::is_win(Player<char>* p) {
    char s = p->get_symbol();

    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == s &&
                board[i][j+1] == s &&
                board[i][j+2] == s &&
                board[i][j+3] == s)
                return true;

    for (int j = 0; j < 6; j++)
        for (int i = 0; i < 3; i++)
            if (board[i][j] == s &&
                board[i+1][j] == s &&
                board[i+2][j] == s &&
                board[i+3][j] == s)
                return true;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == s &&
                board[i+1][j+1] == s &&
                board[i+2][j+2] == s &&
                board[i+3][j+3] == s)
                return true;

    for (int i = 0; i < 3; i++)
        for (int j = 3; j < 6; j++)
            if (board[i][j] == s &&
                board[i+1][j-1] == s &&
                board[i+2][j-2] == s &&
                board[i+3][j-3] == s)
                return true;

    return false;
}

bool Obstacles_Board::is_draw(Player<char>* player) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == blank_symbol)
                return false;
        }
    }
    return true;
}

bool Obstacles_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

Obstacles_UI::Obstacles_UI() : UI<char>("Obstacles Tic-Tac-Toe", 2) {}

Player<char>* Obstacles_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Obstacles_Player(name, symbol, type);
}

Move<char>* Obstacles_UI::get_move(Player<char>* p) {
    int x, y;
    Board<char>* b = p->get_board_ptr();

    if (p->get_type() == PlayerType::HUMAN) {
        while (true) {
            cout << p->get_name() << " enter x y (0 to 5): ";

            if (!(cin >> x >> y)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (x < 0 || x >= b->get_rows() || y < 0 || y >= b->get_columns()) {
                cout << "Invalid coordinates from (0 to 5)!\n";
                continue;
            }

            if (b->get_board_matrix()[x][y] != '.') {
                cout << "Cell is already taken! Try another.\n";
                continue;
            }

            return new Move<char>(x, y, p->get_symbol());
        }
    }
    else {
        cout << "\nComputer " << p->get_name() << "'s turn (" << p->get_symbol()  << ")\n";
        vector<vector<char>> mat = b->get_board_matrix();
        do {
            x = rand() % 6;
            y = rand() % 6;
        } while (mat[x][y] != '.');

        return new Move<char>(x, y, p->get_symbol());
        cout << "Computer chooses (" << x << ", " << y << ")\n";

    }

}