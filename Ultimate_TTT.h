#ifndef ULTIMATE_TTT_CLASSES_H
#define ULTIMATE_TTT_CLASSES_H

#include "BoardGame_Classes.h"
#include <iostream>
using namespace std;

/**
 * @brief Represents a small 3×3 Tic-Tac-Toe board inside the Ultimate TTT game.
 *
 * Each small board works like a normal Tic-Tac-Toe:
 *  - A small board can be won by X or O
 *  - It can end in a draw
 *  - Its winner affects the large 3×3 ultimate board
 */
class SmallBoard : public Board<char> {
private:
    char winner;   ///< Stores the winner of this small board ('X', 'O', or '.')
public:

    /**
     * @brief Initializes an empty small board.
     */
    SmallBoard();

    /**
     * @brief Places a move in the small board.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if a player won this small board.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Returns true if the opponent has won.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the small board is full with no winner.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Returns true if the board is win/lose/draw.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Returns the symbol of the winner of this board.
     */
    char getWinner() const { return winner; }
};


/**
 * @brief The main 3×3 grid of SmallBoards that forms Ultimate Tic-Tac-Toe.
 *
 * A player wins the entire game if they win 3 small boards in a row.
 * Each move determines which small board the opponent must play in next.
 */
class UltimateTTT_Board : public Board<char> {
private:
    SmallBoard* boards[3][3];  ///< 9 small boards forming the big board
    char ultimateWinner;       ///< Winner of the entire ultimate game

public:
    /**
     * @brief Creates all 9 small boards and initializes the ultimate board.
     */
    UltimateTTT_Board();

    /**
     * @brief Frees memory used by the 9 allocated small boards.
     */
    ~UltimateTTT_Board();

    /**
     * @brief Applies a move to the correct small board.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has won the ultimate game.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the opponent has won the ultimate game.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Draw: all small boards finished & no ultimate winner.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief True if the ultimate board is win/lose/draw.
     */
    bool game_is_over(Player<char>* player) override;
};


//=============================================================
//   PLAYER
//=============================================================

/**
 * @brief Player for Ultimate Tic-Tac-Toe.
 */
class UltimateTTT_Player : public Player<char> {
public:
    UltimateTTT_Player(string name, char symbol, PlayerType type);
};


//=============================================================
//   UI
//=============================================================

/**
 * @brief Handles user input/output and creates human/AI players.
 */
class UltimateTTT_UI : public UI<char> {
public:
    UltimateTTT_UI();

    /**
     * @brief Creates the two players needed for the game.
     */
    Player<char>** setup_players() override;

    /**
     * @brief Creates either a human or AI player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets a move from either a human or AI.
     */
    Move<char>* get_move(Player<char>* player) override;

};

#endif // ULTIMATE_TTT_CLASSES_H
