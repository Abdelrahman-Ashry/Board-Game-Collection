#ifndef MEMORY_TTT_CLASSES_H
#define MEMORY_TTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @brief Board class for the Memory Tic-Tac-Toe game.
 *
 * This board contains two layers:
 *   - real_board: the true hidden symbols.
 *   - board (inherited): what the players currently see.
 *
 * Players flip positions trying to match symbols.
 * A win occurs when a player matches more pairs than the opponent.
 */
class Memory_Board : public Board<char> {
private:
    /// @brief The actual hidden symbols on the board.
    vector<vector<char>> real_board;

public:
    /**
     * @brief Initializes the memory board and randomly places symbols.
     */
    Memory_Board();

    /**
     * @brief Reveals or interacts with a chosen cell depending on game rules.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has achieved a winning condition.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Game ends in a draw if all cells are revealed with equal scores.
     */
    bool is_draw(Player<char>* player) override;

     /**
    * @brief Determines whether the player has lost the Memory TicTacToe game.
    *
    * In this game variant, a player cannot "lose" through traditional means,
    * so this function always returns false.
    *
    * @param player Pointer to the player being checked.
    * @return false Always returns false since losing is not defined here.
    */
    bool is_lose(Player<char>* player) override { return false; }

    /**
     * @brief Memory game ends when all pairs are discovered.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Returns the hidden board with unrevealed symbols concealed.
     */
    vector<vector<char>> get_hidden_board();

    /**
     * @brief Returns the full real board including all hidden symbols.
     */
    vector<vector<char>> get_real_board() { return real_board; }


};


/**
 * @brief Basic player class for Memory Tic-Tac-Toe.
 */
class Memory_Player : public Player<char> {
public:
    Memory_Player(string n, char s, PlayerType t)
        : Player<char>(n, s, t) {}
};


/**
 * @brief UI controller handling input/output for the Memory game.
 */
class Memory_UI : public UI<char> {
public:
    Memory_UI();

    /**
     * @brief Creates a new human or AI player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Reads or generates a move for the Memory board.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Displays the masked version of the board (hidden symbols).
     */
    void display_hidden(Memory_Board* b);
};

#endif
