#ifndef ASSIGNMENT3_MISERETTT_CLASSES_H
#define ASSIGNMENT3_MISERETTT_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>
#include <limits>
using namespace std;

/**
 * @file MisereTTT_Classes.h
 * @brief Classes for Misère Tic-Tac-Toe game including board, UI, and AI player.
 *
 * This header defines the Misère variant of Tic-Tac-Toe where players lose if
 * they complete a 3-in-a-row. Contains:
 * - Misere_Board: Board logic and win/draw checks.
 * - Misere_UI: Handles player input and AI delegation.
 * - Misere_AI_Player: AI logic using minimax with alpha-beta pruning.
 */

 //---------------------------------------------
 //   MISERE TIC-TAC-TOE BOARD
 //---------------------------------------------

 /**
  * @class Misere_Board
  * @brief Represents the board for Misère Tic-Tac-Toe.
  *
  * In Misère Tic-Tac-Toe, completing a 3-in-a-row causes a loss. This class
  * inherits from the generic Board template and overrides win/loss/draw logic.
  */
class Misere_Board : public Board<char> {
private:
    char blank_symbol = '.';   /**< Symbol representing an empty cell */

public:
    /**
     * @brief Constructs an empty 3x3 Misère Tic-Tac-Toe board.
     */
    Misere_Board();

    /**
     * @brief Applies a move to the board.
     * @param move Pointer to a Move object representing the player's move.
     * @return true if the move was successfully applied, false otherwise.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the given player has "won" (opponent made 3-in-a-row).
     * @param player Pointer to the player.
     * @return true if the opponent lost (player wins), false otherwise.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the given player has "lost" (player made 3-in-a-row).
     * @param player Pointer to the player.
     * @return true if player lost, false otherwise.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the game is a draw (board full, no 3-in-a-row).
     * @param player Pointer to the player.
     * @return true if draw, false otherwise.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over (win, lose, or draw).
     * @param player Pointer to the player.
     * @return true if game is over, false otherwise.
     */
    bool game_is_over(Player<char>* player) override;

private:
    /**
     * @brief Checks if a specific symbol has a 3-in-a-row on the board.
     * @param sym Symbol to check ('X' or 'O').
     * @return true if 3-in-a-row exists, false otherwise.
     */
    bool check_three_in_row_for_symbol(char sym) const;

    /**
     * @brief Returns the opponent symbol for a given symbol.
     * @param sym Player symbol ('X' or 'O').
     * @return Opponent symbol.
     */
    char opponent_symbol(char sym) const { return (sym == 'X') ? 'O' : 'X'; }
};

//---------------------------------------------
//   MISERE UI
//---------------------------------------------

/**
 * @class Misere_UI
 * @brief Handles the user interface for Misère Tic-Tac-Toe.
 *
 * Supports both human and AI players.
 */
class Misere_UI : public UI<char> {
public:
    /**
     * @brief Constructs the UI for Misère Tic-Tac-Toe.
     */
    Misere_UI();

    /**
     * @brief Creates a player (human or AI) based on type.
     * @param name Player name.
     * @param symbol Player symbol ('X' or 'O').
     * @param type PlayerType (HUMAN or AI).
     * @return Pointer to the created Player object.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets a move from the player (human input or AI decision).
     * @param player Pointer to the player.
     * @return Pointer to a Move object.
     */
    Move<char>* get_move(Player<char>* player) override;
};

//---------------------------------------------
//   MISERE AI PLAYER
//---------------------------------------------

/**
 * @class Misere_AI_Player
 * @brief AI player for Misère Tic-Tac-Toe.
 *
 * Implements the Minimax algorithm with alpha-beta pruning to choose optimal moves.
 */
class Misere_AI_Player : public Player<char> {
public:
    /**
     * @brief Constructs an AI player with a name and symbol.
     * @param name Player name.
     * @param symbol Player symbol ('X' or 'O').
     */
    Misere_AI_Player(string name, char symbol);

    /**
     * @brief Determines the best move for the AI based on the current board.
     * @param boardMatrix Current board state as a 2D char vector.
     * @return Pointer to the best Move.
     */
    Move<char>* get_best_move(const vector<vector<char>>& boardMatrix);

private:
    /**
     * @brief Minimax algorithm with alpha-beta pruning.
     * @param mat Current board matrix.
     * @param isMaximizing True if AI's turn, false if human's turn.
     * @param aiSym AI symbol.
     * @param humanSym Human symbol.
     * @param depth Current search depth.
     * @param alpha Alpha value for pruning.
     * @param beta Beta value for pruning.
     * @return Score of the board for AI.
     */
    int minimax(vector<vector<char>>& mat, bool isMaximizing,
        char aiSym, char humanSym, int depth, int alpha, int beta);

    /**
     * @brief Evaluates the board from the AI's perspective.
     * @param mat Current board matrix.
     * @param aiSym AI symbol.
     * @param humanSym Human symbol.
     * @return +10 if human lost, -10 if AI lost, 0 otherwise.
     */
    int evaluate_matrix(const vector<vector<char>>& mat,
        char aiSym, char humanSym) const;

    /**
     * @brief Checks if a given symbol has 3-in-a-row on a matrix.
     * @param mat Board matrix.
     * @param s Symbol to check.
     * @return true if 3-in-row exists, false otherwise.
     */
    bool has_three(const vector<vector<char>>& mat, char s) const;
};

#endif //ASSIGNMENT3_MISERETTT_CLASSES_H
