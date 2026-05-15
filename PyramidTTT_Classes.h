#ifndef PYRAMID_CLASSES_H
#define PYRAMID_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>
#include <iostream>
using namespace std;

/**
 * @brief Board class for the Pyramid Tic-Tac-Toe variant.
 *
 * Board uses a pyramid-shaped layout instead of a full grid.
 * The game ends when no valid moves remain, and a player wins
 * by forming a standard 3-in-a-row inside the pyramid.
 */
class Pyramid_Board : public Board<char> {
private:
    char blank_symbol = '.';

public:
    /**
     * @brief Creates an empty pyramid board.
     */
    Pyramid_Board();

    /**
     * @brief Applies a move on the pyramid if the position is valid.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has a 3-in-a-row in the pyramid.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief In this version, losing means the opponent formed a line.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Draw happens when board is full with no winning line.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Determines if game is finished (win/lose/draw).
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Checks if a given coordinate is inside the pyramid shape.
     */
    bool is_valid_position(int x, int y);

    /**
     * @brief Prints the pyramid board visually (custom formatting).
     */
    void display_board();
};

/**
 * @brief Simple player class for Pyramid Tic-Tac-Toe.
 */
class Pyramid_Player : public Player<char> {
public:
    Pyramid_Player(string n, char s, PlayerType t)
        : Player<char>(n, s, t) {}
};

/**
 * @brief UI class handling input, output, and AI for the pyramid game.
 */
class Pyramid_UI : public UI<char> {
public:
    Pyramid_UI();

    /**
     * @brief Creates player or AI depending on chosen type.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets a move either from a human player or the AI logic.
     */
    Move<char>* get_move(Player<char>* player) override;

private:
    // === Helper methods for AI evaluation on a copied board matrix ===

    /**
     * @brief Checks if position is inside the pyramid on a matrix version.
     */
    bool is_valid_pos_on_matrix(int x, int y, const vector<vector<char>>& mat) const;

    /**
     * @brief Checks if a symbol wins on a copied board.
     */
    bool is_win_on_matrix(const vector<vector<char>>& mat, char sym) const;

    /**
     * @brief Generates all valid available moves inside pyramid shape.
     */
    vector<pair<int, int>> generate_moves_on_matrix(const vector<vector<char>>& mat) const;

    /**
     * @brief Applies a simulated move on a matrix.
     */
    void apply_move_on_matrix(vector<vector<char>>& mat, int x, int y, char sym) const;

    /**
     * @brief Minimax search used to pick the best AI move.
     */
    int minimax_on_matrix(vector<vector<char>>& mat, char mySym, char oppSym,
        bool maximizing, int alpha, int beta);
};

#endif // PYRAMID_CLASSES_H
