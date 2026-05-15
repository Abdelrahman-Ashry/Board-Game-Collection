#pragma once
#ifndef TTT_5x5_CLASSES_H
#define TTT_5x5_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>
using namespace std;

/**
 * @brief Board class for the 5x5 Tic-Tac-Toe game.
 *
 * The game ends when 24 moves are played.
 * Winner is the player with the highest number of 3-in-a-row lines.
 */
class TTT_5x5_Board : public Board<char> {
private:
    char blank_symbol = '.';
    vector<Player<char>*> playersPtr;   ///< Used to compare final scores at game end.

public:
    TTT_5x5_Board();

    /** @brief Applies the move to the board. */
    bool update_board(Move<char>* move) override;

    /** @brief Returns true if this player has the highest 3-in-a-row count. */
    bool is_win(Player<char>* player) override;

    /** @brief No losing state in this variant. */
    bool is_lose(Player<char>* player) override { return false; }

    /** @brief Draw occurs when both players have equal scores at the end. */
    bool is_draw(Player<char>* player) override;

    /** @brief Game ends when only one cell remains empty. */
    bool game_is_over(Player<char>* player) override;

    /** @brief Counts the number of 3-in-a-row sequences for a given symbol. */
    int count_three_in_row(char sym) const;

    /** @brief Stores pointers to the two players for end-game comparison. */
    void set_players(const vector<Player<char>*>& players);
};

/**
 * @brief Simple player class for 5x5 Tic-Tac-Toe.
 */
class TTT_5x5_Player : public Player<char> {
public:
    TTT_5x5_Player(string n, char s, PlayerType t) : Player<char>(n, s, t) {}
};

/**
 * @brief AI player for 5x5 Tic-Tac-Toe.
 *
 * Uses:
 * - Tactical quick checks (instant win/block)
 * - Depth-limited minimax with alpha-beta pruning
 * - Heuristic scoring based on 3-in-a-row potential
 */
class TTT_5x5_AI_Player : public TTT_5x5_Player {
public:
    TTT_5x5_AI_Player(string n, char s);

    /** @brief Chooses best move given the board matrix. */
    Move<char>* get_best_move(const vector<vector<char>>& matrix);

private:
    /** @brief Minimax search with alpha-beta pruning. */
    int minimax(vector<vector<char>>& mat, int depth, bool maximizing,
        char aiSym, char humanSym, int alpha, int beta);

    /** @brief Evaluates the heuristic value of a board state. */
    int evaluate_board(const vector<vector<char>>& mat, char aiSym, char humanSym) const;

    /** @brief Counts 3-in-a-row sequences for a symbol on an arbitrary matrix. */
    int count_three_in_row_on_mat(const vector<vector<char>>& mat, char sym) const;

    /** @brief Checks for an immediate win or block move. */
    bool find_immediate_win_or_block(const vector<vector<char>>& mat, int& rx, int& ry, char sym) const;

    int baseDepth = 4;   ///< Default search depth (adjusted dynamically in cpp).
};

/**
 * @brief UI handler for the 5x5 game.
 */
class TTT_5x5_UI : public UI<char> {
public:
    TTT_5x5_UI();

    /** @brief Creates a player (human or AI). */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /** @brief Gets a move from the player. */
    Move<char>* get_move(Player<char>* player) override;
};

#endif // TTT_5x5_CLASSES_H
