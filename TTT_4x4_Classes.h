#ifndef FOURx4_CLASSES_H
#define FOURx4_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>
using namespace std;

/**
 * @brief Board class for the 4x4 sliding-tokens Tic-Tac-Toe variant.
 *
 * Players move their existing tokens instead of placing new ones.
 * Win condition is forming a 3-in-a-row line after making a legal move.
 */
class Fourx4_Board : public Board<char> {
private:
    /** Character used for empty cells. */
    char blank_symbol = '.';

public:
    /** @brief Creates an empty 4x4 board. */
    Fourx4_Board();

    /** @brief Applies a move (move a token from cell A to cell B). */
    bool update_board(Move<char>* move) override;

    /** @brief Checks if the current player has formed a 3-in-a-row. */
    bool is_win(Player<char>* player) override;

    /** @brief Draw happens if no player can create a 3-in-a-row. */
    bool is_draw(Player<char>* player) override;

    /**
   * @brief Required override; losing is simply the opponent's win.
   * @return always false (no special lose condition).
   */
    bool is_lose(Player<char>* player) override { return false; }

    /** @brief Returns true if the match is finished. */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Validates a token-movement request.
     * @param from_x starting row
     * @param from_y starting column
     * @param to_x   destination row
     * @param to_y   destination column
     * @param symbol player's token symbol
     * @return true if the movement is allowed
     */
    bool is_valid_move(int from_x, int from_y, int to_x, int to_y, char symbol);

    /**
     * @brief Gets all coordinates containing the player's tokens.
     * @param symbol player's character
     * @return vector of (x,y) positions
     */
    vector<pair<int, int>> get_player_tokens(char symbol);

    /**
     * @brief Moves a token on the board after validation.
     * @return true if movement was executed correctly
     */
    bool execute_move(int from_x, int from_y, int to_x, int to_y, char symbol);

    // ================================
    // Helpers for AI state simulation
    // ================================

    /** @brief Returns a full copy of the current board matrix. */
    vector<vector<char>> get_board_copy();

    /** @brief Restores board matrix from an external copy. */
    void set_board_copy(const vector<vector<char>>& b);

    /** @brief Gets the simulated number of moves. */
    int get_n_moves_copy();

    /** @brief Sets the simulated number of moves. */
    void set_n_moves_copy(int nm);


};

// ===================== PLAYER =====================

/**
 * @brief Basic player class for the 4x4 moving-tokens game.
 */
class Fourx4_Player : public Player<char> {
public:
    Fourx4_Player(string n, char s, PlayerType t) : Player<char>(n, s, t) {}
};

// ======================= UI =======================

/**
 * @brief UI handler for the 4x4 game (human input + AI requests).
 */
class Fourx4_UI : public UI<char> {
public:
    Fourx4_UI();

    /** @brief Creates a player (human or AI). */
    Player<char>* create_player(string& name, char symbol, PlayerType type);

    /** @brief Reads a move from the player or AI logic. */
    Move<char>* get_move(Player<char>* player);
};

#endif // FOURx4_CLASSES_H
