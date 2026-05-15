#include "Ultimate_TTT.h"
#include<iostream>

using namespace std;

SmallBoard::SmallBoard() : Board<char>(3, 3) {
    winner = ' ';
	n_moves = 0;
    for (auto& row : board)
        for (auto& cell : row)
            cell = '.';
}

bool SmallBoard::update_board(Move<char>* move) {
    int r = move->get_x();
    int c = move->get_y();
    char symbol = move->get_symbol();

    // Check bounds and if cell is empty
    if (r < 0 || r >= 3 || c < 0 || c >= 3 || board[r][c] != '.') {
        return false;
    }

    // Update the board
    board[r][c] = symbol;
    n_moves++;

    // Check for win
    for (int i = 0; i < 3; i++) {

        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            winner = symbol;
            return true;
        }
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) {
            winner = symbol;
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        winner = symbol;
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        winner = symbol;
        return true;
    }

    // Check for draw (board full, no winner)
    if (n_moves == 9) {
        winner = 'D';  // D for draw
    }

    return true;
}


bool SmallBoard::is_win(Player<char>* player) {
    if (!player) {
        return winner == 'X' || winner == 'O';
    }
    return winner == player->get_symbol();
}

bool SmallBoard::is_lose(Player<char>* player) {
    if (!player) return false;

    // In Tic-Tac-Toe, if the opponent wins, you lose
    char opponent = (player->get_symbol() == 'X') ? 'O' : 'X';
    return winner == opponent;
}

bool SmallBoard::is_draw(Player<char>* player) {
    return winner == 'D';
}

bool SmallBoard::game_is_over(Player<char>* player) {
    return winner != ' ';
}


UltimateTTT_Board::UltimateTTT_Board() : Board<char>(9, 9) {
    ultimateWinner = ' ';
    n_moves = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            boards[i][j] = new SmallBoard();
        }
    }

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = '.';
        }
    }
}

UltimateTTT_Board::~UltimateTTT_Board() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            delete boards[i][j];
        }
    }
}

bool UltimateTTT_Board::update_board(Move<char>* move) {
    int br = move->get_x() / 3;
    int bc = move->get_y() / 3;
    int sr = move->get_x() % 3;
    int sc = move->get_y() % 3;

    char symbol = move->get_symbol();

    if (boards[br][bc]->game_is_over(nullptr)) {
        return false;
    }

    Move<char>* smallMove = new Move<char>(sr, sc, symbol);

    if (!boards[br][bc]->update_board(smallMove)) {
        delete smallMove;
        return false;
    }

    board[move->get_x()][move->get_y()] = symbol;

    char smallWinner = boards[br][bc]->getWinner();
    if (smallWinner != ' ' && smallWinner != 'D') {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[br * 3 + i][bc * 3 + j] = smallWinner;
            }
        }
    }

    n_moves++;
    delete smallMove;
    return true;
}

bool UltimateTTT_Board::is_win(Player<char>* player) {
    if (!player) return false;

    char symbol = player->get_symbol();

    // Check each small board to see if it's won by this player
    char mini[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (boards[i][j]->is_win(player)) {
                mini[i][j] = symbol;
            }
            else if (boards[i][j]->is_draw(nullptr)) {
                mini[i][j] = 'D';
            }
            else {
                mini[i][j] = '.';
            }
        }
    }

    // Check for win on the meta-board (using standard Tic-Tac-Toe rules)
    for (int i = 0; i < 3; i++) {
        if (mini[i][0] == symbol && mini[i][1] == symbol && mini[i][2] == symbol) {
            ultimateWinner = symbol;
            return true;
        }
        if (mini[0][i] == symbol && mini[1][i] == symbol && mini[2][i] == symbol) {
            ultimateWinner = symbol;
            return true;
        }
    }

    if (mini[0][0] == symbol && mini[1][1] == symbol && mini[2][2] == symbol) {
        ultimateWinner = symbol;
        return true;
    }
    if (mini[0][2] == symbol && mini[1][1] == symbol && mini[2][0] == symbol) {
        ultimateWinner = symbol;
        return true;
    }

    return false;
}

bool UltimateTTT_Board::is_lose(Player<char>* player) {
    if (!player) return false;

    char opponent = (player->get_symbol() == 'X') ? 'O' : 'X';

    // We need a dummy player for the opponent
    string opponentName = (opponent == 'X') ? "Player X" : "Player O";
    UltimateTTT_Player opponentPlayer(opponentName, opponent, PlayerType::HUMAN);

    return is_win(&opponentPlayer);
}

bool UltimateTTT_Board::is_draw(Player<char>* player) {
    // Check if all small boards are finished
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (!boards[i][j]->game_is_over(nullptr)) {
                return false;
            }
        }
    }

    // If no one has won, it's a draw
    return !is_win(player) && !is_lose(player);
}

bool UltimateTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_lose(player) || is_draw(player);
}

UltimateTTT_Player::UltimateTTT_Player(string name, char symbol, PlayerType type)
    : Player<char>(name, symbol, type) {}


UltimateTTT_UI::UltimateTTT_UI()
    : UI<char>("=== Ultimate Tic-Tac-Toe Game ===", 3) {}  

Player<char>** UltimateTTT_UI::setup_players() {
    return UI<char>::setup_players();
}

Player<char>* UltimateTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    return new UltimateTTT_Player(name, symbol, type);
}

Move<char>* UltimateTTT_UI::get_move(Player<char>* player) {
    int br, bc, sr, sc;

    cout << "\n" << player->get_name() << "'s turn (" << player->get_symbol() << ")\n";

    Board<char>* board = player->get_board_ptr();

    if (player->get_type() == PlayerType::HUMAN) {

        while (true) {
            cout << "Enter big board row and column (0-2 0-2): ";
            cin >> br >> bc;

            if (br < 0 || br > 2 || bc < 0 || bc > 2) {
                cout << "Invalid big board coordinates! Try again.\n";
                continue;
            }

            cout << "Enter small board row and column (0-2 0-2): ";
            cin >> sr >> sc;

            if (sr < 0 || sr > 2 || sc < 0 || sc > 2) {
                cout << "Invalid small board coordinates! Try again.\n";
                continue;
            }

            int finalX = br * 3 + sr;
            int finalY = bc * 3 + sc;

            // Check if OUTSIDE entire 9×9 board
            if (finalX < 0 || finalX >= 9 || finalY < 0 || finalY >= 9) {
                cout << "Invalid move! Out of board.\n";
                continue;
            }

            // Check if the cell is taken
            if (board->get_board_matrix()[finalX][finalY] != '.') {
                cout << "This cell is already taken! Choose another one.\n";
                continue;
            }

            // ✔ Valid move
            return new Move<char>(finalX, finalY, player->get_symbol());
        }
    }
    else {
        cout << "Computer is thinking...\n";

        // Random legal move
        for (int attempts = 0; attempts < 100; attempts++) {
            br = rand() % 3;
            bc = rand() % 3;
            sr = rand() % 3;
            sc = rand() % 3;

            int finalX = br * 3 + sr;
            int finalY = bc * 3 + sc;

            if (board->get_board_matrix()[finalX][finalY] == '.') {
                return new Move<char>(finalX, finalY, player->get_symbol());
            }
        }

        return new Move<char>(4, 4, player->get_symbol());
    }
}



