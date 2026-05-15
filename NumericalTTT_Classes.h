#ifndef NUMERICALTTT_CLASSES_H
#define NUMERICALTTT_CLASSES_H

#include "BoardGame_Classes.h"
#include <set>
using namespace std;

/**
 * @brief Board class for the Numerical Tic-Tac-Toe variant.
 *
 * Numerical TTT uses numbers instead of symbols.
 * Player 1 uses odd numbers, Player 2 uses even numbers.
 * Each number can be used once only. A player wins if any row,
 * column, or diagonal sums to 15.
 */
class Numerical_Board : public Board<int> {
private:
    int blank_symbol = 0;   ///< Empty cell represented by 0.

public:
    /**
     * @brief Creates an empty 3×3 numerical board.
     */
    Numerical_Board();

    /**
     * @brief Applies a move if valid and number is not previously used.
     */
    bool update_board(Move<int>* move) override;

    /**
     * @brief Checks if the player has a line summing to 15.
     */
    bool is_win(Player<int>* player) override;

    /**
     * @brief Numerical game has no lose condition other than opponent win.
     */
    bool is_lose(Player<int>* player) override { return false; }

    /**
     * @brief Draw happens when board is full and nobody hits 15.
     */
    bool is_draw(Player<int>* player) override;

    /**
     * @brief Determines if the game is finished (win or draw).
     */
    bool game_is_over(Player<int>* player) override;
};

/**
 * @brief Player class for Numerical Tic-Tac-Toe.
 *
 * Each player has a set of available numbers (odd or even).
 */
class Numerical_Player : public Player<int> {
private:
    vector<int> available_numbers;   ///< List of numbers the player can still use.

public:
    /**
     * @brief Creates a player and initializes available numbers (odd/even).
     */
    Numerical_Player(string n, PlayerType t, bool isOdd);

    /**
     * @brief Returns reference to player's list of available numbers.
     */
    vector<int>& get_available_numbers() { return available_numbers; }

    /**
     * @brief Checks whether a number is still unused.
     */
    bool has_number(int n) const;

    /**
     * @brief Removes number from available list after being used.
     */
    void use_number(int n);
};

/**
 * @brief UI class for Numerical Tic-Tac-Toe (human/AI input).
 */
class Numerical_UI : public UI<int> {
public:
    Numerical_UI();

    /**
     * @brief Creates a numerical player (human or AI).
     */
    Player<int>* create_player(string& name, int symbol, PlayerType type) override;

    /**
     * @brief Gets a move from user or AI based on available numbers.
     */
    Move<int>* get_move(Player<int>* player) override;
};

#endif // NUMERICALTTT_CLASSES_H
