#ifndef DIAMOND_TTT_CLASSES_H
#define DIAMOND_TTT_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>
using namespace std;

/**
 * @brief Board class for the Diamond Tic-Tac-Toe variant.
 *
 * This board uses a diamond-shaped set of valid cells instead of a full square.
 * Players place symbols only in valid positions, and the goal is to form
 * winning lines inside the diamond shape. The class handles move updates,
 * checking win/draw states, and overall game status.
 */
class Diamond_Board : public Board<char> {
private:
    vector<vector<bool>> valid;   ///< Marks which cells belong to the diamond shape.

public:
    /**
     * @brief Initializes the diamond board and marks valid cells.
     */
    Diamond_Board();

    /**
     * @brief Updates the board with the player's move (only if position is valid).
     * @return True if the move was placed successfully.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the given player has achieved a winning pattern.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the game ended in a draw (no valid moves left).
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Evaluates whether the game is over for the player.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Losing is not used in this variant.
     */
    bool is_lose(Player<char>* player) override { return false; }
};

/**
 * @brief Normal player class for Diamond Tic-Tac-Toe.
 *
 * Inherits basic player info (name, symbol, type).
 */
class Diamond_Player : public Player<char> {
public:
    Diamond_Player(string n, char s, PlayerType t)
        : Player<char>(n, s, t) {}
};

/**
 * @brief AI Player for Diamond Tic-Tac-Toe.
 *
 * Uses minimax with alpha-beta pruning and a diamond-specific evaluation
 * that counts open lines and potential winning sequences.
 */
class Diamond_AI_Player : public Player<char> {
public:
    /**
     * @brief Creates an AI player with a fixed symbol.
     */
    Diamond_AI_Player(string n, char s);

    /**
     * @brief Computes the best move for the AI based on the current matrix.
     */
    Move<char>* get_best_move(const vector<vector<char>>& matrix);

private:
    /**
     * @brief Minimax algorithm used to choose optimal moves.
     */
    int minimax(vector<vector<char>>& mat, int depth, bool maximizing,
        char aiSym, char humanSym, int alpha, int beta);

    /**
     * @brief Evaluation function that scores the board for the AI.
     */
    int evaluate(const vector<vector<char>>& mat, char aiSym, char humanSym);

    /**
     * @brief Checks if a continuous line of length 'len' exists starting at (i,j).
     */
    bool check_n(const vector<vector<char>>& m, int i, int j,
        char s, int dx, int dy, int len) const;

    /**
     * @brief Counts how many open lines of a given length are available for a symbol.
     */
    int count_open_lines(const vector<vector<char>>& mat, char s, int len);
};

/**
 * @brief UI class handling user interaction for Diamond Tic-Tac-Toe.
 *
 * Responsible for creating players and reading moves.
 */
class Diamond_UI : public UI<char> {
public:
    Diamond_UI();

    /**
     * @brief Creates a player (human or AI).
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Reads a move from the player or generates one for the AI.
     */
    Move<char>* get_move(Player<char>* player) override;
};

#endif
