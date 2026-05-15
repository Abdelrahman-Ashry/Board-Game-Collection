#include "NumericalTTT_Classes.h"
#include "BoardGame_Classes.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <cctype>

using namespace std;

// ============================
// Board Implementation
// ============================

Numerical_Board::Numerical_Board() : Board(3, 3) {

    for (auto& row : board) {
        for (auto& cell : row) {
            cell = blank_symbol;
        }
    }
}

bool Numerical_Board::update_board(Move<int>* move) {

    int x = move->get_x();
    int y = move->get_y();
    int num = move->get_symbol();

    if (x < 0 || x >= rows || y < 0 || y >= columns) {
        return false;
    }

    if (board[x][y] != blank_symbol) {
        return false;
    }

    board[x][y] = num;
    n_moves++;
    return true;
}

bool Numerical_Board::is_win(Player<int>* player) {

    // We check all rows/columns/diagonals

    for (int i = 0; i < 3; i++) {

        if (board[i][0] + board[i][1] + board[i][2] == 15 &&
            board[i][0] && board[i][1] && board[i][2]) {
            return true;
        }

        if (board[0][i] + board[1][i] + board[2][i] == 15 &&
            board[0][i] && board[1][i] && board[2][i]) {
            return true;
        }
    }

    if (board[0][0] + board[1][1] + board[2][2] == 15 &&
        board[0][0] && board[1][1] && board[2][2]) {
        return true;
    }

    if (board[0][2] + board[1][1] + board[2][0] == 15 &&
        board[0][2] && board[1][1] && board[2][0]) {
        return true;
    }

    return false;
}

bool Numerical_Board::is_draw(Player<int>* player) {
    return n_moves == 9 && !is_win(player);
}

bool Numerical_Board::game_is_over(Player<int>* player) {
    return is_win(player) || is_draw(player);
}

//===============================================================

Numerical_Player::Numerical_Player(string n, PlayerType t, bool isOdd)
    : Player<int>(n, 0, t)
    {
        if (isOdd)
            available_numbers = { 1, 3, 5, 7, 9 };
        else
            available_numbers = { 2, 4, 6, 8 };
    }
bool Numerical_Player::has_number(int n) const {
    for (int num : available_numbers) {
        if (num == n) {
            return true;
        }
    }
    return false;
}
void Numerical_Player::use_number(int n) {
    for (auto it = available_numbers.begin(); it != available_numbers.end(); ++it) {
        if (*it == n) {
            available_numbers.erase(it);
            break;
        }
    }
}

// ============================
// UI Implementation
// ============================

Numerical_UI::Numerical_UI() : UI<int>("Welcome to Numerical Tic-Tac-Toe!", 3) {}

Player<int>* Numerical_UI::create_player(string& name, int symbol, PlayerType type) {
    bool isOdd;

    if (symbol == 'X')
        isOdd = true;
    else
        isOdd = false;

    string numberType = isOdd ? "ODD" : "EVEN";

    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (uses " << numberType << " numbers: ";

    if (isOdd)
        cout << "1, 3, 5, 7, 9";
    else
        cout << "2, 4, 6, 8";
    cout << ")\n";

    return new Numerical_Player(name, type, isOdd);
}


Move<int>* Numerical_UI::get_move(Player<int>* player) {
    int x, y, number;
    Numerical_Player* num_player = dynamic_cast<Numerical_Player*>(player);

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\n" << player->get_name() << "'s turn!\n";
        cout << "Your available numbers: ";
        for (int num : num_player->get_available_numbers())
            cout << num << " ";
        cout << "\n";

        while (true) {
            cout << "Enter coordinates (x y) from 0 to 2: ";
            if (!(cin >> x >> y)) {
                cout << "Invalid input! Please enter numbers only.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            if (x < 0 || x > 2 || y < 0 || y > 2) {
                cout << "Coordinates out of range! Choose between 0 and 2.\n";
                continue;
            }
            break;
        }

        while (true) {
            cout << "Enter number to place: ";
            if (!(cin >> number)) {
                cout << "Invalid input! Please enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }


            if (!num_player->has_number(number)) {
                cout << "You already used this number OR it is not allowed for you! Choose another.\n";
                continue;
            }

            break;
        }


        vector<vector<int>> board_now = player->get_board_ptr()->get_board_matrix();

        while (board_now[x][y] != 0) {
            cout << "Cell already taken! Choose another cell.\n";

            while (true) {
                cout << "Enter coordinates (x y) from 0 to 2: ";
                if (!(cin >> x >> y)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    continue;
                }
                if (x >= 0 && x <= 2 && y >= 0 && y <= 2)
                    break;
            }

            board_now = player->get_board_ptr()->get_board_matrix();
        }
    }
    else {
        cout << "\nComputer " << player->get_name() << "'s turn (" << number << ")\n";
        vector<vector<int>> board_now = player->get_board_ptr()->get_board_matrix();
        do {
            x = rand() % 3;
            y = rand() % 3;
        } while (board_now[x][y] != 0);

        vector<int> available = num_player->get_available_numbers();
        number = available[rand() % available.size()];
        cout << "Computer chooses (" << x << ", " << y << ")\n";

    }

    num_player->use_number(number);
    return new Move<int>(x, y, number);
}
