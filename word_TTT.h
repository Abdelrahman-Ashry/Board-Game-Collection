#ifndef WORD_TTT_H
#define WORD_TTT_H

#include "BoardGame_Classes.h"
#include <string>
#include <vector>
#include <set>
#include <memory>

using namespace std;

/**
 * @file Word_TTT_Classes.h
 * @brief Classes for Word Tic-Tac-Toe game including board, UI, and AI player.
 *
 * This game variant requires forming valid words in rows, columns, or diagonals
 * to win. Contains:
 * - word_TTT_Player: Human or basic player.
 * - word_TTT_AI_Player: AI player that evaluates moves using a dictionary.
 * - word_TTT_Board: Board logic with dictionary-based word validation.
 * - word_TTT_UI: Handles input/output for the game.
 */

 //==============================================
 //                PLAYER
 //==============================================

 /**
  * @class word_TTT_Player
  * @brief Simple player for Word Tic-Tac-Toe.
  *
  * Inherits from Player<char> and represents a human or simple player.
  */
class word_TTT_Player : public Player<char> {
public:
    /**
     * @brief Constructs a Word Tic-Tac-Toe player.
     * @param name Player name.
     * @param symbol Player symbol ('X', 'O', or a letter).
     * @param type PlayerType (HUMAN or COMPUTER).
     */
    word_TTT_Player(string name, char symbol, PlayerType type)
        : Player<char>(name, symbol, type) {}
};

//==============================================
//                AI PLAYER
//==============================================

/**
 * @class word_TTT_AI_Player
 * @brief Computer player for Word Tic-Tac-Toe that uses dictionary evaluation.
 */
class word_TTT_AI_Player : public Player<char> {
private:
    const set<string>* dictionary;   /**< Pointer to the dictionary for word checking */

public:
    /**
     * @brief Constructs an AI player with a dictionary.
     * @param name Player name.
     * @param symbol Player symbol.
     * @param dict Pointer to dictionary of valid words.
     */
    word_TTT_AI_Player(string name, char symbol, const set<string>* dict)
        : Player<char>(name, symbol, PlayerType::COMPUTER),
        dictionary(dict) {
    }

    /**
     * @brief Computes the best move for the AI using word evaluation.
     * @param board Pointer to the current game board.
     * @return Pointer to the chosen Move.
     */
    Move<char>* get_best_move(Board<char>* board);

private:
    /**
     * @brief Checks if placing a letter creates an immediate winning word.
     * @param mat Board matrix.
     * @param x Row index.
     * @param y Column index.
     * @param ch Letter to place.
     * @return true if move creates a winning word.
     */
    bool is_winning_move(const vector<vector<char>>& mat, int x, int y, char ch) const;

    /**
     * @brief Checks if placing a letter blocks opponent's potential word.
     * @param mat Board matrix.
     * @param x Row index.
     * @param y Column index.
     * @param aiChar AI's letter symbol.
     * @return true if move blocks opponent.
     */
    bool is_blocking_move(const vector<vector<char>>& mat, int x, int y, char aiChar) const;

    /**
     * @brief Returns positions that are critical for forming or blocking words.
     * @param mat Board matrix.
     * @return Vector of (row, col) positions.
     */
    vector<pair<int, int>> get_critical_positions(const vector<vector<char>>& mat) const;

    /**
     * @brief Evaluates strength of placing a letter at a position.
     * @param mat Board matrix.
     * @param x Row index.
     * @param y Column index.
     * @param ch Letter to place.
     * @return Score for position (higher = better).
     */
    int evaluate_position(const vector<vector<char>>& mat, int x, int y, char ch) const;

    /**
     * @brief Checks if a 3-cell line can form a valid word.
     * @param mat Board matrix.
     * @param x1,y1,x2,y2,x3,y3 Coordinates of three cells.
     * @return true if a valid word is possible.
     */
    bool is_potential_word_line(const vector<vector<char>>& mat,
        int x1, int y1, int x2, int y2, int x3, int y3) const;

    /**
     * @brief Chooses best letter to place depending on offense/defense.
     * @param mat Board matrix.
     * @param x Row index.
     * @param y Column index.
     * @param aiChar AI's letter.
     * @param offensive True to prioritize forming words, false to block.
     * @return Letter to place.
     */
    char get_smart_letter_for_position(const vector<vector<char>>& mat,
        int x, int y, char aiChar, bool offensive) const;
};

//==============================================
//                  BOARD
//==============================================

/**
 * @class word_TTT_Board
 * @brief Board class for Word Tic-Tac-Toe with dictionary checking.
 */
class word_TTT_Board : public Board<char> {
private:
    set<string> dictionary;  /**< Dictionary for valid word checking */

    /**
     * @brief Loads a dictionary file.
     * @param path File path to dictionary.
     */
    void load_dictionary(const string& path);

    /** @brief Get word formed by row r */
    string get_row_word(int r) const;

    /** @brief Get word formed by column c */
    string get_col_word(int c) const;

    /** @brief Get word formed by main diagonal */
    string get_diag1_word() const;

    /** @brief Get word formed by anti-diagonal */
    string get_diag2_word() const;

public:
    /**
     * @brief Constructs a Word Tic-Tac-Toe board.
     */
    word_TTT_Board();

    /**
     * @brief Places a letter on the board and updates game state.
     * @param move Move to apply.
     * @return true if move applied successfully.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has formed a valid word.
     * @param player Pointer to player.
     * @return true if player wins.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Always false, losing by default not applicable.
     */
    bool is_lose(Player<char>* p) override { return false; }

    /**
     * @brief Checks for draw (board full, no valid words).
     * @param player Pointer to player.
     * @return true if draw.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Checks if game is over (win or full board).
     * @param player Pointer to player.
     * @return true if game over.
     */
    bool game_is_over(Player<char>* p) override;

    /**
     * @brief Returns the internal dictionary.
     * @return Reference to dictionary set.
     */
    const set<string>& get_dict() const { return dictionary; }

    /**
     * @brief Checks if placing a letter forms a valid word.
     * @param mat Board matrix.
     * @param x Row index.
     * @param y Column index.
     * @param ch Letter to place.
     * @return true if it forms a valid word.
     */
    bool check_word_with_letter(const vector<vector<char>>& mat, int x, int y, char ch) const;

    /**
     * @brief Detects dangerous positions where opponent may form a word.
     * @param mat Board matrix.
     * @param x Row index.
     * @param y Column index.
     * @return true if position is a potential threat.
     */
    bool is_potential_threat(const vector<vector<char>>& mat, int x, int y) const;
};

//==============================================
//                    UI
//==============================================

/**
 * @class word_TTT_UI
 * @brief Handles input/output for Word Tic-Tac-Toe.
 */
class word_TTT_UI : public UI<char> {
public:
    /**
     * @brief Constructs Word Tic-Tac-Toe UI.
     */
    word_TTT_UI();

    /**
     * @brief Creates a human or AI player.
     * @param name Player name.
     * @param symbol Player symbol.
     * @param type PlayerType (HUMAN or COMPUTER).
     * @return Pointer to created Player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Reads a move from player or AI.
     * @param player Pointer to player.
     * @return Pointer to Move object.
     */
    Move<char>* get_move(Player<char>* player) override;
};

#endif
