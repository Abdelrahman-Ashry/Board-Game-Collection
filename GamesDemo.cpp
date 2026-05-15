#include "NumericalTTT_Classes.h"
#include "BoardGame_Classes.h"
#include <ctime>
#include <limits>

#include "DiamondTTT_Classes.h"
#include "Infinity_TTT.h"
#include "MemoryTTT_Classes.h"
#include "MisereTTT_Classes.h"
#include "ObstaclesTTT_Classes.h"
#include "TTT_4x4_Classes.h"
#include "TTT_5x5_Classes.h"
#include "Four_In_A_Row.h"
#include "PyramidTTT_Classes.h"
#include "SUS.h"
#include "Ultimate_TTT.h"
#include "word_TTT.h"

using namespace std;

void run_Numerical_Game() {

    int continue_choice;

    do {
        cout << "\n=== Starting Numerical Tic-Tac-Toe ===\n";

        srand(static_cast<unsigned int>(time(0)));

        UI<int>* ui = new Numerical_UI();
        Board<int>* board = new Numerical_Board();
        Player<int>** players = ui->setup_players();

        GameManager<int> manager(board, players, ui);
        manager.run();

        delete board;
        delete ui;
        for (int i = 0; i < 2; ++i) {
            delete players[i];
        }
        delete[] players;

        // Ask user if they want to continue playing or return to menu
        cout << "\nDo you want to:\n";
        cout << "1. Continue playing Numerical Tic-Tac-Toe\n";
        cout << "2. Return to main menu\n";
		cout << "3. Exit application\n";
        cout << "Enter your choice (1 or 2 or 3): ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice != 1 && continue_choice != 2 && continue_choice != 3) {
            cout << "Invalid choice, returning to menu...\n";
            break;
        }
        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
		}
    }while (continue_choice == 1);
    cout << "Returning to main menu...\n";

}

void run_SUS() {
    int continue_choice;

    do {
        cout << "\n=== Starting SUS Game ===\n";

        srand(static_cast<unsigned int>(time(0)));

        UI<char>* ui = new SUS_UI();
        Board<char>* board = new SUS_Board();
        Player<char>** players = ui->setup_players();

        GameManager<char> sus_game(board, players, ui);
        sus_game.run();

        delete board;
        delete ui;

        for (int i = 0; i < 2; ++i) {
            delete players[i];
        }
        delete[] players;

        cout << "\nDo you want to:\n";
        cout << "1. Continue playing SUS\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice (1, 2, or 3): ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice != 1 && continue_choice != 2 && continue_choice != 3) {
            cout << "Invalid choice, returning to menu...\n";
            break;
        }
        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }

    } while (continue_choice == 1);

    cout << "Returning to main menu...\n";
}

void run_Misere() {

    int continue_choice;

    do {
        cout << "\n=== Starting Misere Tic-Tac-Toe ===\n";

        srand(static_cast<unsigned int>(time(0)));

        UI<char>* Misere_ui = new Misere_UI();
        Board<char>* Misere_board = new Misere_Board();
        Player<char>** players = Misere_ui->setup_players();
        GameManager<char> Misere_game(Misere_board, players, Misere_ui);
        Misere_game.run();

        delete Misere_board;
        delete Misere_ui;
        for (int i = 0; i < 2; ++i) {
            delete players[i];
        }
        delete[] players;

        // Ask user if they want to continue playing or return to menu
        cout << "\nDo you want to:\n";
        cout << "1. Continue playing Misere Tic-Tac-Toe\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice (1 or 2 or 3): ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice != 1 && continue_choice != 2 && continue_choice != 3) {
            cout << "Invalid choice, returning to menu...\n";
            break;
        }
        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }
    }while (continue_choice == 1);
    cout << "Returning to main menu...\n";

}

void run_4x4_Game() {
    int continue_choice;

    do {
        cout << "\n=== Starting 4x4 Tic-Tac-Toe ===\n";

        srand(static_cast<unsigned int>(time(0)));

        UI<char>* fourx4_ui = new Fourx4_UI();
        Board<char>* fourx4_board = new Fourx4_Board();
        Player<char>** players = fourx4_ui->setup_players();

        GameManager<char> fourx4_game(fourx4_board, players, fourx4_ui);
        fourx4_game.run();

        delete fourx4_board;
        delete fourx4_ui;
        for (int i = 0; i < 2; ++i) {
            delete players[i];
        }
        delete[] players;

        // Ask user if they want to continue playing or return to menu
        cout << "\nDo you want to:\n";
        cout << "1. Continue playing 4x4 Tic-Tac-Toe\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice (1 or 2 or 3): ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice != 1 && continue_choice != 2 && continue_choice != 3) {
            cout << "Invalid choice, returning to menu...\n";
            break;
        }
        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }
    } while (continue_choice == 1);
    cout << "Returning to main menu...\n";
}

void run_5x5_Game() {
    TTT_5x5_Board* board = new TTT_5x5_Board();
    TTT_5x5_UI* ui = new TTT_5x5_UI();

    Player<char>** players = ui->setup_players();

    vector<Player<char>*> v = { players[0], players[1] };
    board->set_players(v);

    GameManager<char> game(board, players, ui);
    game.run();
}

void run_Obstacles() {
    int continue_choice;

    do {
        cout << "\n=== Starting Obstacles Tic-Tac-Toe ===\n";

        srand(static_cast<unsigned int>(time(0)));

        UI<char>* ui = new Obstacles_UI();
        Board<char>* board = new Obstacles_Board();
        Player<char>** players = ui->setup_players();

        GameManager<char> manager(board, players, ui);

        bool game_over = false;

        ui->display_board_matrix(board->get_board_matrix());

        Player<char>* currentPlayer = players[0];

        while (!game_over) {
            for (int turn = 0; turn < 2; turn++) {
                currentPlayer = players[turn];
                Move<char>* move = ui->get_move(currentPlayer);

                while (!board->update_board(move)) {
                    delete move;
                    move = ui->get_move(currentPlayer);
                }

                delete move;
                ui->display_board_matrix(board->get_board_matrix());

                if (board->is_win(currentPlayer)) {
                    ui->display_message(currentPlayer->get_name() + " wins!");
                    game_over = true;
                    break;
                }

                if (board->is_draw(currentPlayer)) {
                    ui->display_message("Draw!");
                    game_over = true;
                    break;
                }
            }

            if (!game_over) {
                dynamic_cast<Obstacles_Board*>(board)->add_obstacles();
                ui->display_board_matrix(board->get_board_matrix());

                if (board->is_draw(currentPlayer)) {
                    ui->display_message("Draw!");
                    game_over = true;
                }
            }
        }

        delete board;
        delete ui;
        for (int i = 0; i < 2; i++) delete players[i];
        delete[] players;

        cout << "\nDo you want to:\n";
        cout << "1. Continue playing Obstacles Tic-Tac-Toe\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice: ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }

    } while (continue_choice == 1);

    cout << "Returning to main menu...\n";
}

void run_Infinity_TTT() {

    int continue_choice;

    do {
        cout << "\n=== Starting Infinity Tic-Tac-Toe ===\n";

        srand(static_cast<unsigned int>(time(0)));

        // Create UI and Board
        UI<char>* ui = new Infinity_TTT_UI();
        Board<char>* board = new Infinity_TTT_Board();

        // Create players
        Player<char>** players = ui->setup_players();

        // Run the game
        GameManager<char> game(board, players, ui);
        game.run();

        // Cleanup
        delete board;
        delete ui;
        for (int i = 0; i < 2; ++i)
            delete players[i];
        delete[] players;

        // Ask user what next
        cout << "\nDo you want to:\n";
        cout << "1. Continue playing Infinity Tic-Tac-Toe\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice (1, 2, or 3): ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice != 1 && continue_choice != 2 && continue_choice != 3) {
            cout << "Invalid choice, returning to menu\n";
            break;
        }

        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }

    } while (continue_choice == 1);

    cout << "Returning to main menu\n";
}

void run_Diamond_Game() {

    int continue_choice;

    do {
        cout << "\n=== Starting Diamond Tic-Tac-Toe ===\n";

        srand(static_cast<unsigned int>(time(0)));

        UI<char>* ui = new Diamond_UI();
        Board<char>* board = new Diamond_Board();
        Player<char>** players = ui->setup_players();

        GameManager<char> game(board, players, ui);
        game.run();

        delete board;
        delete ui;
        for (int i = 0; i < 2; ++i)
            delete players[i];
        delete[] players;

        cout << "\nDo you want to:\n";
        cout << "1. Continue playing Diamond Tic-Tac-Toe\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice: ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }

    } while (continue_choice == 1);

    cout << "Returning to main menu...\n";
}

void run_Memory_TTT() {

    int continue_choice;

    do {
        cout << "\n=== Starting Memory Tic-Tac-Toe ===\n";

        srand(static_cast<unsigned int>(time(0)));

        UI<char>* ui = new Memory_UI();
        Board<char>* board = new Memory_Board();
        Player<char>** players = ui->setup_players();

        GameManager<char> game(board, players, ui);
        game.run();

        delete board;
        delete ui;
        for (int i = 0; i < 2; ++i)
            delete players[i];
        delete[] players;

        cout << "\nDo you want to:\n";
        cout << "1. Continue playing Memory Tic-Tac-Toe\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice: ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }

    } while (continue_choice == 1);

    cout << "Returning to main menu...\n";
}

void run_Four_In_A_Row() {
    int continue_choice;

    do {
        cout << "\n=== Starting Four-In-A-Row ===\n";

        srand(static_cast<unsigned int>(time(0)));

        FourInARow_UI* ui = new FourInARow_UI();
        FourInARow_Board* board = new FourInARow_Board();
        Player<char>** players = ui->setup_players();

        GameManager<char> manager(board, players, ui);
        manager.run();

        delete board;
        delete ui;
        for (int i = 0; i < 2; ++i) {
            delete players[i];
        }
        delete[] players;

        cout << "\nDo you want to:\n";
        cout << "1. Continue playing Four-In-A-Row\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice (1 or 2 or 3): ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice != 1 && continue_choice != 2 && continue_choice != 3) {
            cout << "Invalid choice, returning to menu...\n";
            break;
        }
        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }

    } while (continue_choice == 1);

    cout << "Returning to main menu...\n";
}

void run_Pyramid_Game() {
    int continue_choice;

    do {
        cout << "\n=== Starting Pyramid Tic-Tac-Toe ===\n";

        srand(static_cast<unsigned int>(time(0)));

        UI<char>* pyramid_ui = new Pyramid_UI;
        Board<char>* pyramid_board = new Pyramid_Board();
        Player<char>** players = pyramid_ui->setup_players();

        // Create game manager and run game
        GameManager<char> pyramid_game(pyramid_board, players, pyramid_ui);

        // Display initial board using custom display
        Pyramid_Board* pyramid_ptr = dynamic_cast<Pyramid_Board*>(pyramid_board);
        if (pyramid_ptr) {
            pyramid_ptr->display_board();
        }

        pyramid_game.run();

        delete pyramid_board;
        delete pyramid_ui;
        for (int i = 0; i < 2; ++i) {
            delete players[i];
        }
        delete[] players;

        // Ask user if they want to continue playing or return to menu
        cout << "\nDo you want to:\n";
        cout << "1. Continue playing Pyramid Tic-Tac-Toe\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit application\n";
        cout << "Enter your choice (1 or 2 or 3): ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice != 1 && continue_choice != 2 && continue_choice != 3) {
            cout << "Invalid choice, returning to menu...\n";
            break;
        }
        if (continue_choice == 3) {
            cout << "Exiting application.\n";
            exit(0);
        }
    } while (continue_choice == 1);
    cout << "Returning to main menu...\n";
}

void run_word_TTT() {

    int choice;

    do {
        cout << "\n=== Starting Word Tic-Tac-Toe ===\n";

        UI<char>* ui = new word_TTT_UI();
        Board<char>* board = new word_TTT_Board();
        Player<char>** players = ui->setup_players();

        GameManager<char> game(board, players, ui);
        game.run();

        delete board;
        delete ui;
        for (int i = 0; i < 2; ++i) delete players[i];
        delete[] players;

        cout << "\n1. Play Again\n2. Return to Menu\n3. Exit\nChoice: ";
        cin >> choice;

        if (choice == 3) exit(0);

    } while (choice == 1);

    cout << "Returning to menu...\n";
}

void run_UltimateTTT() {
    int continue_choice;

    do {

        srand(static_cast<unsigned int>(time(0)));

        // Create UI, board, and players
        UltimateTTT_UI* ui = new UltimateTTT_UI();
        UltimateTTT_Board* board = new UltimateTTT_Board();
        Player<char>** players = ui->setup_players();

        // Create and run game manager
        GameManager<char> game(board, players, ui);
        game.run();

        delete board;
        delete ui;
        delete players[0];
        delete players[1];
        delete[] players;

        cout << "\nDo you want to:\n";
        cout << "1. Play again\n";
        cout << "2. Return to main menu\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> continue_choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (continue_choice == 3) {
            cout << "Goodbye!\n";
            exit(0);
        }

    } while (continue_choice == 1);

    cout << "Returning to main menu...\n";
}