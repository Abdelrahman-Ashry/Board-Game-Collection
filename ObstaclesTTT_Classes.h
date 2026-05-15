#ifndef ASSI_3_OBSTACLESTTT_CLASSES_H
#define ASSI_3_OBSTACLESTTT_CLASSES_H

#include "BoardGame_Classes.h"

/**
 * @brief Board class for Tic-Tac-Toe with random obstacles.
 *
 * This board behaves like a normal 3×3 Tic-Tac-Toe,
 * except that some cells are turned into obstacles that
 * neither player can use.
 *
 * A player wins by forming a normal 3-in-a-row.
 * A draw happens when no empty (non-obstacle) cells remain.
 */
class Obstacles_Board : public Board<char> {
private:
    char blank_symbol = '.';

public:
    /**
     * @brief Initializes an empty board and generates obstacles.
     */
    Obstacles_Board();

    /**
     * @brief Applies a move only if the cell is not an obstacle and is empty.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks whether the given player has achieved 3-in-a-row.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Losing is not defined differently here, always returns false.
     */
    bool is_lose(Player<char>* player) override { return false; }

    /**
     * @brief Checks for draw: board full & no winning lines.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Determines if the game has ended (win or draw).
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Randomly adds obstacles to the board at the start of the game.
     */
    void add_obstacles();
};

/**
 * @brief Simple player class for the Obstacles Tic-Tac-Toe variant.
 */
class Obstacles_Player : public Player<char> {
public:
    Obstacles_Player(string n, char s, PlayerType t)
        : Player<char>(n, s, t) {}
};

/**
 * @brief UI class for handling input/output for the obstacles game.
 */
class Obstacles_UI : public UI<char> {
public:
    Obstacles_UI();

    /**
     * @brief Creates a human or AI player depending on requested type.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets a move from human player or AI logic.
     */
    Move<char>* get_move(Player<char>* player) override;
};

#endif
