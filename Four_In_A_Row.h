#ifndef FOURINAROW_H
#define FOURINAROW_H

#include "BoardGame_Classes.h"
#include <iostream>
#include <vector>
using namespace std;

//-------------------------------------------------------------
//   Four In A Row BOARD
//-------------------------------------------------------------

/**
 * @class FourInARow_Board
 * @brief Board implementation for the Four-in-a-Row game.
 *
 * Handles updating the board, checking win/lose/draw states,
 * and knowing when the game ends.
 */
class FourInARow_Board : public Board<char> {
public:
    /** @brief Creates an empty 6×7 Four-in-a-Row board. */
    FourInARow_Board();

    /**
     * @brief Drops a piece into a column.
     * @param move Player move containing the chosen column.
     * @return True if the move is valid.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the given player has four connected pieces.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the player has lost.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the board is full with no winner.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Determines whether the game is over.
     */
    bool game_is_over(Player<char>* player) override;
};

/**
 * @class FourInARow_Player
 * @brief Represents a human or AI player in the game.
 */
class FourInARow_Player : public Player<char> {
public:
    /**
     * @brief Creates a player with a name, symbol, and type.
     */
    FourInARow_Player(string name, char symbol, PlayerType type);
};

/**
 * @class FourInARow_UI
 * @brief Handles user input and AI moves for Four-in-a-Row.
 */
class FourInARow_UI : public UI<char> {
public:
    /** @brief Initializes the UI. */
    FourInARow_UI();

    /**
     * @brief Asks the user (or AI) to play a move.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Creates a player and returns a pointer to it.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

private:
    /**
     * @brief Lets the AI choose the best column to play.
     * @param b Current board pointer.
     * @param mySym AI's symbol.
     * @return Best column index.
     */
    int AI_choose_column(Board<char>* b, char mySym);

    /**
     * @brief Simulates dropping a symbol into the matrix version of the board.
     * @return The row where the piece lands, or -1 if column is full.
     */
    int simulate_drop(vector<vector<char>>& mat, int col, char sym);

    /**
     * @brief Checks if a player wins on a copied matrix.
     */
    bool is_win_on_matrix(const vector<vector<char>>& mat, char sym);

    /**
     * @brief Scores the board for minimax evaluation.
     */
    int evaluate_board(const vector<vector<char>>& mat, char mySym);

    /**
     * @brief Minimax search with alpha-beta pruning.
     */
    int minimax(vector<vector<char>>& mat, int depth, int alpha, int beta,
        bool maximizingPlayer, char mySym, char oppSym);
};

#endif
