#ifndef INFINITY_TTT_H
#define INFINITY_TTT_H

#include "BoardGame_Classes.h"
#include <vector>
#include <string>
#include <queue>
using namespace std;

/* ============================================================
 *                       PLAYER CLASS
 * ============================================================
 * @brief Player class for the Infinite Tic-Tac-Toe variant.
 *
 * Player simply stores name, symbol, and type (human/AI).
 * No extra behaviour is needed here.
 */
class Infinity_TTT_Player : public Player<char> {
public:
    Infinity_TTT_Player(string name, char symbol, PlayerType type)
        : Player<char>(name, symbol, type) {}
};

/* ============================================================
 *                       BOARD CLASS
 * ============================================================
 * @brief Board class for the Infinite Tic-Tac-Toe game.
 *
 * The board supports "infinite" play where each player can only
 * have a limited number of active moves on the board. When this
 * limit is exceeded, the oldest move is removed automatically.
 *
 * Win condition: the player forms 3-in-a-row after moves shift.
 */
class Infinity_TTT_Board : public Board<char> {
private:
    /// Symbol representing an empty cell
    char blank_symbol = '.';

    /**
     * @brief Queues used to track move history of each player.
     *
     * When a player's move count exceeds the limit,
     * the oldest move is popped from the queue
     * and removed from the board.
     */
    queue<pair<int, int>> moves_history_X;
    queue<pair<int, int>> moves_history_O;

public:

    /// @brief Initializes a large (effectively infinite) board.
    Infinity_TTT_Board();

    /**
     * @brief Applies a move on the board.
     *
     * - Places the player's symbol.
     * - Records the move in the correct queue.
     * - Removes the oldest move if the limit is exceeded.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has formed 3-in-a-row.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Losing is not defined. Always false.
     */
    bool is_lose(Player<char>* player) override { return false; }

    /**
     * @brief Draw condition: the variant usually has no draw,
     * but we check if no win is possible.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Game ends only when a win occurs.
     */
    bool game_is_over(Player<char>* player) override;
};

/* ============================================================
 *                         UI CLASS
 * ============================================================
 * @brief UI handler for Infinite Tic-Tac-Toe.
 *
 * Responsible for:
 * - Creating players (human / AI)
 * - Asking the player for their move
 * - Handling AI logic (if implemented)
 */
class Infinity_TTT_UI : public UI<char> {
public:
    Infinity_TTT_UI();

    /**
     * @brief Creates a player with symbol and type.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets a move either from user input or AI.
     */
    Move<char>* get_move(Player<char>* player) override;
};

#endif
