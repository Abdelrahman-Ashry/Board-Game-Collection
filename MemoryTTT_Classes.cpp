#include "MemoryTTT_Classes.h"
#include <iostream>
#include <limits>
using namespace std;

Memory_Board::Memory_Board() : Board(3, 3) {
    real_board = vector<vector<char>>(3, vector<char>(3, '.'));
    for (auto& r : board)
        for (auto& c : r)
            c = ' ';
}

bool Memory_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char s = move->get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3) return false;
    if (real_board[x][y] != '.') return false;

    real_board[x][y] = s;
    board[x][y] = '?';
    n_moves++;
    return true;
}

bool Memory_Board::is_win(Player<char>* p) {
    char s = p->get_symbol();
    for (int i = 0; i < 3; i++)
        if (real_board[i][0] == s && real_board[i][1] == s && real_board[i][2] == s)
            return true;

    for (int j = 0; j < 3; j++)
        if (real_board[0][j] == s && real_board[1][j] == s && real_board[2][j] == s)
            return true;

    if (real_board[0][0] == s && real_board[1][1] == s && real_board[2][2] == s)
        return true;

    if (real_board[0][2] == s && real_board[1][1] == s && real_board[2][0] == s)
        return true;

    return false;
}

bool Memory_Board::is_draw(Player<char>* p) {
    if (is_win(p)) return false;
    return n_moves == 9;
}

bool Memory_Board::game_is_over(Player<char>* p) {
    return is_win(p) || is_draw(p);
}

vector<vector<char>> Memory_Board::get_hidden_board() {
    return board;
}

Memory_UI::Memory_UI()
    : UI<char>("Memory Tic-Tac-Toe", 2) {}

Player<char>* Memory_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Memory_Player(name, symbol, type);
}

Move<char>* Memory_UI::get_move(Player<char>* p) {
    int x, y;
    Memory_Board* mb = dynamic_cast<Memory_Board*>(p->get_board_ptr());

    if (p->get_type() == PlayerType::HUMAN) {
        while (true) {
            cout << p->get_name() << " enter x y (0 to 2): ";

            if (!(cin >> x >> y)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter numbers only.\n";
                continue;
            }

            if (x < 0 || x >= 3 || y < 0 || y >= 3) {
                cout << "Out of range! Choose between 0 and 2.\n";
                continue;
            }

            if (mb->get_real_board()[x][y] != '.') {
                cout << "Cell already taken! Try again.\n";
                continue;
            }

            break;
        }
    } else {
        cout << "\nComputer " << p->get_name() << "'s turn (" << p->get_symbol() << ")\n";

        do {
            x = rand() % 3;
            y = rand() % 3;
        } while (mb->get_real_board()[x][y] != '.');

        cout << "Computer chooses (" << x << ", " << y << ")\n";
    }


    return new Move<char>(x, y, p->get_symbol());
}


void Memory_UI::display_hidden(Memory_Board* b) {
    display_board_matrix(b->get_hidden_board());
}
