#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include "BoardGame_Classes.h"
#include "NumericalTTT_Classes.h"
#include "TTT_4x4_Classes.h"
#include "TTT_5x5_Classes.h"

using namespace std;

void run_Numerical_Game();
void run_Misere();
void run_4x4_Game();
void run_5x5_Game();
void run_SUS();
void run_Obstacles();
void run_Infinity_TTT();
void run_Diamond_Game();
void run_Memory_TTT();
void run_Four_In_A_Row();
void run_Pyramid_Game();
void run_word_TTT();
void run_UltimateTTT();

void menu() {
    cout << "Welcome to the Board Game Collection!\n";
    cout << "These are the available games:\n";
    cout << "1. SUS\n";
    cout << "2. Four-in-a-row \n";
    cout << "3. 5 x 5 Tic Tac Toe \n";
    cout << "4. Word Tic-tac-toe \n";
    cout << "5. Misere Tic Tac Toe \n";
    cout << "6. Diamond Tic-Tac-Toe \n";
    cout << "7. 4 x 4 Tic-Tac-Toe \n";
    cout << "8. Pyramid Tic-Tac-Toe \n";
    cout << "9. Numerical Tic-Tac-Toe \n";
    cout << "10. Obstacles Tic-Tac-Toe \n";
    cout << "11. Infinity Tic-Tac-Toe \n";
    cout << "12. Ultimate Tic Tac Toe \n"; // BOUNS
    cout << "13. Memory Tic-Tac-Toe \n";   //BOUNS
    cout << "0. Exit\n";
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    int choice;

    do {
        menu();
        cout << "Enter a game number to play: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                run_SUS();
                break;
            case 2:
                run_Four_In_A_Row();
                break;
            case 3:
                run_5x5_Game();
				break;
            case 4:
                run_word_TTT();
                break;
            case 5:
                run_Misere();
                break;
            case 6:
                run_Diamond_Game();
                break;
            case 7:
                run_4x4_Game();
                break;
            case 8:
                run_Pyramid_Game();
                break;
            case 9:
                run_Numerical_Game();
                break;
            case 10:
                run_Obstacles();
                break;
            case 11:
                run_Infinity_TTT();
                break;
            case 12:
                run_UltimateTTT();
                break;
            case 13:
                run_Memory_TTT();
                break;
            case 0:
                cout << "Exiting application.\n";
                break;
            default:
                cout << "Invalid choice. Please try again\n";
        }
    } while (choice != 0);

    return 0;
}
