#include "word_TTT.h"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <sstream>
#include <map>
#include <queue>

using namespace std;

static string to_upper_string(string s) {
    for (auto& c : s) c = toupper(c);
    return s;
}

// ================= BOARD =================

word_TTT_Board::word_TTT_Board() : Board<char>(3, 3) {
    for (auto& r : board)
        for (auto& c : r)
            c = '.';
    load_dictionary("dic.txt");
}

void word_TTT_Board::load_dictionary(const string& path) {
    dictionary.clear();
    ifstream file(path);
    if (!file.is_open()) {
        cout << "Warning: Cannot open dictionary file: " << path << endl;
        return;
    }

    string w;
    while (file >> w) {
        w = to_upper_string(w);
        if (w.size() == 3)
            dictionary.insert(w);
    }
}

bool word_TTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char ch = toupper(move->get_symbol());

    if (x < 0 || x >= 3 || y < 0 || y >= 3) return false;
    if (board[x][y] != '.') return false;

    board[x][y] = ch;
    n_moves++;
    return true;
}

string word_TTT_Board::get_row_word(int r) const {
    return to_upper_string(string() + board[r][0] + board[r][1] + board[r][2]);
}

string word_TTT_Board::get_col_word(int c) const {
    return to_upper_string(string() + board[0][c] + board[1][c] + board[2][c]);
}

string word_TTT_Board::get_diag1_word() const {
    return to_upper_string(string() + board[0][0] + board[1][1] + board[2][2]);
}

string word_TTT_Board::get_diag2_word() const {
    return to_upper_string(string() + board[0][2] + board[1][1] + board[2][0]);
}

bool word_TTT_Board::is_win(Player<char>* player) {
    if (dictionary.empty()) return false;

    for (int i = 0; i < 3; i++)
        if (dictionary.count(get_row_word(i))) return true;

    for (int i = 0; i < 3; i++)
        if (dictionary.count(get_col_word(i))) return true;

    if (dictionary.count(get_diag1_word())) return true;
    if (dictionary.count(get_diag2_word())) return true;

    return false;
}

bool word_TTT_Board::is_draw(Player<char>* p) {
    if (is_win(p)) return false;

    for (auto& r : board)
        for (char c : r)
            if (c == '.') return false;

    return true;
}

bool word_TTT_Board::game_is_over(Player<char>* p) {
    return is_win(p) || is_draw(p);
}

bool word_TTT_Board::check_word_with_letter(const vector<vector<char>>& mat, int x, int y, char ch) const {
    vector<vector<char>> temp = mat;
    temp[x][y] = toupper(ch);

    string rowWord;
    for (int j = 0; j < 3; j++) rowWord += temp[x][j];
    if (dictionary.count(to_upper_string(rowWord))) return true;

    string colWord;
    for (int i = 0; i < 3; i++) colWord += temp[i][y];
    if (dictionary.count(to_upper_string(colWord))) return true;

    if (x == y) {
        string diagWord;
        for (int i = 0; i < 3; i++) diagWord += temp[i][i];
        if (dictionary.count(to_upper_string(diagWord))) return true;
    }

    if (x + y == 2) {
        string diagWord;
        for (int i = 0; i < 3; i++) diagWord += temp[i][2 - i];
        if (dictionary.count(to_upper_string(diagWord))) return true;
    }

    return false;
}

bool word_TTT_Board::is_potential_threat(const vector<vector<char>>& mat, int x, int y) const {


    vector<vector<char>> temp = mat;

    for (char ch = 'A'; ch <= 'Z'; ch++) {
        if (check_word_with_letter(temp, x, y, ch)) {
            return true;
        }
    }

    return false;
}

// ================ AI PLAYER ====================

bool word_TTT_AI_Player::is_winning_move(const vector<vector<char>>& mat, int x, int y, char ch) const {
    vector<vector<char>> temp = mat;
    temp[x][y] = toupper(ch);

    string rowWord;
    for (int j = 0; j < 3; j++) rowWord += temp[x][j];
    if (dictionary->count(to_upper_string(rowWord))) return true;

    string colWord;
    for (int i = 0; i < 3; i++) colWord += temp[i][y];
    if (dictionary->count(to_upper_string(colWord))) return true;

    if (x == y) {
        string diagWord;
        for (int i = 0; i < 3; i++) diagWord += temp[i][i];
        if (dictionary->count(to_upper_string(diagWord))) return true;
    }

    if (x + y == 2) {
        string diagWord;
        for (int i = 0; i < 3; i++) diagWord += temp[i][2 - i];
        if (dictionary->count(to_upper_string(diagWord))) return true;
    }

    return false;
}

bool word_TTT_AI_Player::is_blocking_move(const vector<vector<char>>& mat, int x, int y, char aiChar) const {

    for (char ch = 'A'; ch <= 'Z'; ch++) {
        if (toupper(ch) == toupper(aiChar)) continue;

        if (is_winning_move(mat, x, y, ch)) {
            return true;
        }
    }

    return false;
}

vector<pair<int, int>> word_TTT_AI_Player::get_critical_positions(const vector<vector<char>>& mat) const {
    vector<pair<int, int>> critical;


    for (int i = 0; i < 3; i++) {
        int emptyCount = 0;
        int emptyPos = -1;
        bool hasTwoLetters = false;

        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                emptyCount++;
                emptyPos = j;
            }
        }

        if (emptyCount == 1) {
            int letterCount = 0;
            for (int j = 0; j < 3; j++) {
                if (j != emptyPos && mat[i][j] != '.') {
                    letterCount++;
                }
            }
            if (letterCount == 2) {
                critical.push_back({i, emptyPos});
            }
        }
    }

    for (int j = 0; j < 3; j++) {
        int emptyCount = 0;
        int emptyPos = -1;

        for (int i = 0; i < 3; i++) {
            if (mat[i][j] == '.') {
                emptyCount++;
                emptyPos = i;
            }
        }

        if (emptyCount == 1) {
            int letterCount = 0;
            for (int i = 0; i < 3; i++) {
                if (i != emptyPos && mat[i][j] != '.') {
                    letterCount++;
                }
            }
            if (letterCount == 2) {
                critical.push_back({emptyPos, j});
            }
        }
    }

    int emptyCount = 0;
    int emptyPos = -1;
    for (int i = 0; i < 3; i++) {
        if (mat[i][i] == '.') {
            emptyCount++;
            emptyPos = i;
        }
    }
    if (emptyCount == 1) {
        int letterCount = 0;
        for (int i = 0; i < 3; i++) {
            if (i != emptyPos && mat[i][i] != '.') {
                letterCount++;
            }
        }
        if (letterCount == 2) {
            critical.push_back({emptyPos, emptyPos});
        }
    }

    emptyCount = 0;
    emptyPos = -1;
    for (int i = 0; i < 3; i++) {
        if (mat[i][2 - i] == '.') {
            emptyCount++;
            emptyPos = i;
        }
    }
    if (emptyCount == 1) {
        int letterCount = 0;
        for (int i = 0; i < 3; i++) {
            if (i != emptyPos && mat[i][2 - i] != '.') {
                letterCount++;
            }
        }
        if (letterCount == 2) {
            critical.push_back({emptyPos, 2 - emptyPos});
        }
    }

    return critical;
}

bool word_TTT_AI_Player::is_potential_word_line(const vector<vector<char>>& mat, int x1, int y1, int x2, int y2, int x3, int y3) const {
    char c1 = mat[x1][y1];
    char c2 = mat[x2][y2];
    char c3 = mat[x3][y3];

    int emptyCount = (c1 == '.') + (c2 == '.') + (c3 == '.');
    if (emptyCount >= 2) return true;

    if (emptyCount == 1) {
        string pattern;
        if (c1 != '.') pattern += c1;
        if (c2 != '.') pattern += c2;
        if (c3 != '.') pattern += c3;

        if (pattern.size() == 2) {
            for (const string& word : *dictionary) {
                if ((word[0] == pattern[0] && word[1] == pattern[1]) ||
                    (word[0] == pattern[1] && word[1] == pattern[0])) {
                    return true;
                }
            }
        }
    }

    return false;
}

char word_TTT_AI_Player::get_smart_letter_for_position(const vector<vector<char>>& mat, int x, int y, char aiChar, bool offensive) const {
    if (offensive) {
        for (char ch = 'A'; ch <= 'Z'; ch++) {
            if (toupper(ch) == toupper(aiChar)) continue;
            if (is_winning_move(mat, x, y, ch)) {
                return ch;
            }
        }
    }

    vector<char> badLetters;

    for (char ch = 'A'; ch <= 'Z'; ch++) {
        vector<vector<char>> temp = mat;
        temp[x][y] = toupper(ch);


        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue;
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && nx < 3 && ny >= 0 && ny < 3 && mat[nx][ny] == '.') {
                    for (char humanCh = 'A'; humanCh <= 'Z'; humanCh++) {
                        if (toupper(humanCh) == toupper(aiChar)) continue;
                        if (is_winning_move(temp, nx, ny, humanCh)) {
                            badLetters.push_back(ch);
                            break;
                        }
                    }
                }
            }
        }
    }


    vector<char> safeLetters = {'Q', 'X', 'Z', 'J', 'K', 'V', 'W', 'Y'};

    for (char ch : safeLetters) {
        if (toupper(ch) != toupper(aiChar)) {
            bool isSafe = true;
            for (char bad : badLetters) {
                if (toupper(ch) == toupper(bad)) {
                    isSafe = false;
                    break;
                }
            }
            if (isSafe) {
                return ch;
            }
        }
    }

    srand(time(nullptr));
    string letters = "BCDFGHJKLMNPQRSTVWXYZ";
    for (int i = 0; i < 10; i++) {
        char ch = letters[rand() % letters.size()];
        bool isBad = false;
        for (char bad : badLetters) {
            if (toupper(ch) == toupper(bad)) {
                isBad = true;
                break;
            }
        }
        if (!isBad && toupper(ch) != toupper(aiChar)) {
            return ch;
        }
    }


    return 'Q';
}

int word_TTT_AI_Player::evaluate_position(const vector<vector<char>>& mat, int x, int y, char ch) const {
    int score = 0;


    if (x == 1 && y == 1) score += 50;

    else if ((x == 0 && y == 0) || (x == 0 && y == 2) ||
             (x == 2 && y == 0) || (x == 2 && y == 2)) score += 30;

    else score += 10;

    if (is_blocking_move(mat, x, y, this->symbol)) {
        score += 1000;
    }

    if (is_winning_move(mat, x, y, ch)) {
        score += 2000;
    }

    vector<string> commonWords = {"THE", "AND", "FOR", "ARE", "BUT", "NOT", "YOU", "ALL", "ANY", "CAN"};
    vector<vector<char>> temp = mat;
    temp[x][y] = toupper(ch);

    string rowWord;
    for (int j = 0; j < 3; j++) rowWord += temp[x][j];
    for (const string& word : commonWords) {
        int matches = 0;
        for (int j = 0; j < 3; j++) {
            if (rowWord[j] != '.' && toupper(rowWord[j]) == word[j]) {
                matches++;
            }
        }
        if (matches >= 2) {
            score -= 500;
        }
    }

    return score;
}

Move<char>* word_TTT_AI_Player::get_best_move(Board<char>* boardPtr) {
    vector<vector<char>> mat = boardPtr->get_board_matrix();
    char aiChar = this->symbol;

    bool boardEmpty = true;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] != '.') {
                boardEmpty = false;
                break;
            }
        }
        if (!boardEmpty) break;
    }

    if (boardEmpty) {
        return new Move<char>(1, 1, 'Q');
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    if (toupper(ch) == toupper(aiChar)) continue;
                    if (is_winning_move(mat, i, j, ch)) {
                        return new Move<char>(i, j, ch);
                    }
                }
            }
        }
    }

    vector<pair<int, int>> critical = get_critical_positions(mat);
    if (!critical.empty()) {
        int x = critical[0].first;
        int y = critical[0].second;
        char safeLetter = get_smart_letter_for_position(mat, x, y, aiChar, false);
        return new Move<char>(x, y, safeLetter);
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                bool isThreat = false;
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    if (toupper(ch) == toupper(aiChar)) continue;
                    vector<vector<char>> temp = mat;
                    temp[i][j] = toupper(ch);


                    string rowWord;
                    for (int k = 0; k < 3; k++) rowWord += temp[i][k];
                    if (rowWord.find('.') == string::npos) {
                        if (dictionary->count(to_upper_string(rowWord))) {
                            isThreat = true;
                            break;
                        }
                    }

                    string colWord;
                    for (int k = 0; k < 3; k++) colWord += temp[k][j];
                    if (colWord.find('.') == string::npos) {
                        if (dictionary->count(to_upper_string(colWord))) {
                            isThreat = true;
                            break;
                        }
                    }

                    if (i == j) {
                        string diagWord;
                        for (int k = 0; k < 3; k++) diagWord += temp[k][k];
                        if (diagWord.find('.') == string::npos) {
                            if (dictionary->count(to_upper_string(diagWord))) {
                                isThreat = true;
                                break;
                            }
                        }
                    }

                    if (i + j == 2) {
                        string diagWord;
                        for (int k = 0; k < 3; k++) diagWord += temp[k][2 - k];
                        if (diagWord.find('.') == string::npos) {
                            if (dictionary->count(to_upper_string(diagWord))) {
                                isThreat = true;
                                break;
                            }
                        }
                    }
                }

                if (isThreat) {
                    char safeLetter = get_smart_letter_for_position(mat, i, j, aiChar, false);
                    return new Move<char>(i, j, safeLetter);
                }
            }
        }
    }

    int bestScore = -INT_MAX;
    int bestX = -1, bestY = -1;
    char bestLetter = 'Q';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                vector<char> lettersToTry = {'Q', 'X', 'Z', 'J', 'K', 'V'};

                for (char ch : lettersToTry) {
                    if (toupper(ch) == toupper(aiChar)) continue;

                    int score = evaluate_position(mat, i, j, ch);

                    vector<vector<char>> temp = mat;
                    temp[i][j] = toupper(ch);

                    vector<string> dangerousPatterns = {"A_E", "_GE", "AG_", "A__", "_G_", "__E"};
                    string rowPattern;
                    for (int k = 0; k < 3; k++) {
                        if (temp[i][k] == '.') rowPattern += '_';
                        else rowPattern += temp[i][k];
                    }

                    for (const string& pattern : dangerousPatterns) {
                        int matches = 0;
                        for (int k = 0; k < 3; k++) {
                            if (pattern[k] != '_' && pattern[k] == rowPattern[k]) {
                                matches++;
                            }
                        }
                        if (matches >= 2) {
                            score -= 300;
                        }
                    }

                    if (score > bestScore) {
                        bestScore = score;
                        bestX = i;
                        bestY = j;
                        bestLetter = ch;
                    }
                }
            }
        }
    }

    if (bestX != -1) {
        return new Move<char>(bestX, bestY, bestLetter);
    }

    srand(time(nullptr));
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[i][j] == '.') {
                char letters[] = {'Q', 'X', 'Z', 'J', 'K'};
                char randomLetter = letters[rand() % 5];
                return new Move<char>(i, j, randomLetter);
            }
        }
    }

    return new Move<char>(0, 0, 'Q');
}

// ================= UI =================

word_TTT_UI::word_TTT_UI() : UI<char>("Word Tic-Tac-Toe", 3) {}

Player<char>* word_TTT_UI::create_player(string& name, char symbol, PlayerType type) {
    static word_TTT_Board* tempBoard = nullptr;
    if (!tempBoard) {
        tempBoard = new word_TTT_Board();
    }

    if (type == PlayerType::COMPUTER) {
        return new word_TTT_AI_Player(name, symbol, &tempBoard->get_dict());
    }
    return new word_TTT_Player(name, symbol, type);
}

Move<char>* word_TTT_UI::get_move(Player<char>* player) {
    // ========== COMPUTER AI MOVE ==========
    if (player->get_type() == PlayerType::COMPUTER) {
        cout << player->get_name() << " (AI) is thinking..." << endl;

        word_TTT_AI_Player* ai = dynamic_cast<word_TTT_AI_Player*>(player);
        if (ai) {
            Move<char>* m = ai->get_best_move(player->get_board_ptr());

            cout << player->get_name() << " (AI) played at ("
                 << m->get_x() << ", " << m->get_y()
                 << ") with letter '" << char(toupper(m->get_symbol())) << "'\n";

            return m;
        }
    }

    // ========== HUMAN MOVE ==========
    Board<char>* board = player->get_board_ptr();
    string line;
    int x, y;
    char ch;

    while (true) {
        cout << player->get_name() << " enter (row col letter): ";
        getline(cin, line);

        if (line.size() == 0) continue;

        stringstream ss(line);
        string letterToken;

        if (!(ss >> x >> y >> letterToken)) {
            cout << "Invalid input! Enter: number number letter\n";
            continue;
        }

        if (letterToken.size() != 1 || !isalpha(letterToken[0])) {
            cout << "Please enter ONLY ONE letter.\n";
            continue;
        }

        ch = toupper(letterToken[0]);

        if (x < 0 || x >= 3 || y < 0 || y >= 3) {
            cout << "Position must be between 0 and 2.\n";
            continue;
        }

        if (board->get_board_matrix()[x][y] != '.') {
            cout << "This cell is already taken!\n";
            continue;
        }

        break;
    }

    cout << player->get_name()
         << " played at (" << x << ", " << y
         << ") with letter '" << ch << "'\n";

    return new Move<char>(x, y, ch);
}



