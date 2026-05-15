#ifndef SUS_CLASSES_H
#define SUS_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>
using namespace std;

/**
 * @class SUS_Board
 * @brief Represents the board for the SUS game. Tracks player scores and board updates.
 *
 * The board stores characters ('S', 'U', or blank) and assigns points whenever a "S-U-S"
 * pattern is completed.
 */
class SUS_Board : public Board<char> {
private:
    /** Symbol used for empty cells on the board. */
    char blank_symbol = '.';

    /** Score for player 1. */
    int score1 = 0;

    /** Score for player 2. */
    int score2 = 0;

public:
    /**
     * @brief Constructs an empty SUS board.
     */
    SUS_Board();

    /**
     * @brief Applies a move to the board.
     * @param move Pointer to the player's move.
     * @return true if the move is valid and applied, false otherwise.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Counts how many SUS sequences include the given cell.
     * @param x Row index of the cell.
     * @param y Column index of the cell.
     * @return Number of SUS sequences including that cell.
     */
    int count_SUS_including_cell(int x, int y) const;

    /**
     * @brief Checks if the given player has won.
     * @param player Player to check.
     * @return true if player win condition is met.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the given player has lost.
     * @param player Player to check.
     * @return true if player lose condition is met.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the game ended in a draw.
     * @param player Player querying the draw condition.
     * @return true if draw.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Determines if the game is over.
     * @param player Player requesting game status.
     * @return true if board full or win/lose state was reached.
     */
    bool game_is_over(Player<char>* player) override;

    /** @return Score of player 1. */
    int get_score1() const { return score1; }

    /** @return Score of player 2. */
    int get_score2() const { return score2; }
};

/**
 * @class SUS_Player
 * @brief Represents a player in the SUS game, holding symbol and fixed letter ('S' or 'U').
 */
class SUS_Player : public Player<char> {
private:
    /** The fixed letter assigned to the player ('S' or 'U'). */
    char fixed_letter;

public:
    /**
     * @brief Constructs a SUS player.
     * @param name Player name.
     * @param symbol Symbol placed on board (usually same as fixed letter).
     * @param type Human or computer.
     * @param fixed The fixed letter this player must play ('S' or 'U').
     */
    SUS_Player(string name, char symbol, PlayerType type, char fixed);

    /**
     * @brief Gets player fixed letter.
     * @return 'S' or 'U'.
     */
    char get_fixed_letter() const;

    /**
     * @brief Gets the opponent's letter ('S' → 'U', 'U' → 'S').
     * @return Opponent letter.
     */
    char get_opponent_letter() const { return (fixed_letter == 'S' ? 'U' : 'S'); }
};

/**
 * @class SUS_AI_Player
 * @brief AI Player with specialized strategies for playing as 'S' or 'U'.
 */
class SUS_AI_Player : public SUS_Player {
public:
    /**
     * @brief Constructs the AI player.
     * @param name Name of AI.
     * @param symbol Symbol to place.
     * @param fixed Fixed letter ('S' or 'U').
     */
    SUS_AI_Player(string name, char symbol, char fixed);

    /**
     * @brief Computes the best move for the AI based on board state and scores.
     * @param boardMatrix Current board matrix.
     * @param score1 Player 1 score.
     * @param score2 Player 2 score.
     * @param isPlayer1Turn Whether it's player 1's turn.
     * @return Pointer to best move.
     */
    Move<char>* get_best_move(const vector<vector<char>>& boardMatrix,
        int score1, int score2, bool isPlayer1Turn);

private:
    // =================== STRATEGY FOR 'S' ===================

    /**
     * @brief Gets best move when playing as 'S'.
     */
    Move<char>* get_best_move_as_S(const vector<vector<char>>& mat,
        int s1, int s2, bool isP1turn);

    /**
     * @brief Finds aggressive move for 'S', prioritizing immediate SUS creation.
     */
    bool find_aggressive_S_move(const vector<vector<char>>& mat,
        int& rx, int& ry) const;

    /**
     * @brief Attempts to create an SUS pattern.
     */
    bool create_SUS_pattern(const vector<vector<char>>& mat,
        int& rx, int& ry) const;

    /**
     * @brief Evaluates score gain potential for placing 'S' at a cell.
     */
    int evaluate_S_position(const vector<vector<char>>& mat, int x, int y) const;

    // =================== STRATEGY FOR 'U' ===================

    /**
     * @brief Gets best move when playing as 'U'.
     */
    Move<char>* get_best_move_as_U(const vector<vector<char>>& mat,
        int s1, int s2, bool isP1turn);

    /**
     * @brief Finds defensive move for 'U' to block 'S'.
     */
    bool find_defensive_U_move(const vector<vector<char>>& mat,
        int& rx, int& ry, char oppS) const;

    /**
     * @brief Looks for a scoring opportunity as 'U'.
     */
    bool find_scoring_U_move(const vector<vector<char>>& mat,
        int& rx, int& ry) const;

    /**
     * @brief Finds a safe move avoiding giving SUS to opponent.
     */
    bool find_safe_U_move(const vector<vector<char>>& mat,
        int& rx, int& ry, char oppS) const;

    // ================= COMMON FUNCTIONS ==================

    /**
     * @brief Evaluates board from perspective of 'S'.
     */
    int evaluate_board_S_perspective(const vector<vector<char>>& mat,
        int current_s1, int current_s2) const;

    /**
     * @brief Evaluates board from perspective of 'U'.
     */
    int evaluate_board_U_perspective(const vector<vector<char>>& mat,
        int current_s1, int current_s2) const;

    /**
     * @brief Minimax search for 'S' using alpha-beta pruning.
     */
    int minimax_S(vector<vector<char>>& mat, int depth,
        int s1, int s2, bool isMaximizing,
        int alpha, int beta);

    /**
     * @brief Minimax search for 'U' using alpha-beta pruning.
     */
    int minimax_U(vector<vector<char>>& mat, int depth,
        int s1, int s2, bool isMaximizing,
        int alpha, int beta);

    /**
     * @brief Simulates SUS score created if a letter is placed at given cell.
     */
    int simulate_SUS_for_move(const vector<vector<char>>& mat,
        int x, int y, char c) const;

    /**
     * @brief Counts all potential SUS sequences for given player character.
     */
    int count_potential_SUS(const vector<vector<char>>& mat,
        char playerChar) const;

    /**
     * @brief Checks if a cell is adjacent to any 'S'.
     */
    bool is_cell_adjacent_to_S(const vector<vector<char>>& mat,
        int x, int y) const;

    /**
     * @brief Determines whether placing a letter creates an opportunity for opponent to score.
     */
    bool will_create_SUS_opportunity(const vector<vector<char>>& mat,
        int x, int y, char c) const;
};

/**
 * @class SUS_UI
 * @brief Handles user interaction for the SUS game.
 */
class SUS_UI : public UI<char> {
public:
    /**
     * @brief Constructs the SUS UI manager.
     */
    SUS_UI();

    /**
     * @brief Creates a new player through the UI.
     * @param name Name of player.
     * @param symbol Symbol to assign.
     * @param type Human or AI.
     * @return Pointer to created player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Reads a move from the user or AI.
     * @param player Player whose turn it is.
     * @return Pointer to created move.
     */
    Move<char>* get_move(Player<char>* player) override;
};

#endif
