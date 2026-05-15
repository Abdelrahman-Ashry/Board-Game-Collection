#include "TTT_4x4_Classes.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <algorithm>
#include <functional>
#include <climits>
#include <tuple>
#include <random>
#include <chrono>
#include <map>


using namespace std;

// small RNG for AI move tie-breaking
static std::mt19937 _rng((unsigned)std::chrono::high_resolution_clock::now().time_since_epoch().count());

Fourx4_Board::Fourx4_Board() : Board(4, 4) {
    // Initialize board with starting positions
    for (auto& row : board) {
        for (auto& cell : row) {
            cell = blank_symbol;
        }
    }

    // Top row: O X O X
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    // Bottom row: X O X O
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool Fourx4_Board::update_board(Move<char>* move) {
    // For this game, we'll handle the actual movement in the UI
    // This method is kept for compatibility with the framework
    return true;
}

bool Fourx4_Board::execute_move(int from_x, int from_y, int to_x, int to_y, char symbol) {
    // Validate the move
    if (!is_valid_move(from_x, from_y, to_x, to_y, symbol)) {
        return false;
    }

    // Execute the move
    board[to_x][to_y] = symbol;
    board[from_x][from_y] = blank_symbol;
    n_moves++;

    return true;
}

bool Fourx4_Board::is_win(Player<char>* player) {
    char symbol = player->get_symbol();

    // Check rows for three in a row
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j] == symbol && board[i][j+1] == symbol && board[i][j+2] == symbol) {
                return true;
            }
        }
    }

    // Check columns for three in a row
    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 2; i++) {
            if (board[i][j] == symbol && board[i+1][j] == symbol && board[i+2][j] == symbol) {
                return true;
            }
        }
    }

    // Check diagonals (top-left to bottom-right)
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j] == symbol && board[i+1][j+1] == symbol && board[i+2][j+2] == symbol) {
                return true;
            }
        }
    }

    // Check diagonals (top-right to bottom-left)
    for (int i = 0; i < 2; i++) {
        for (int j = 2; j < 4; j++) {
            if (board[i][j] == symbol && board[i+1][j-1] == symbol && board[i+2][j-2] == symbol) {
                return true;
            }
        }
    }

    return false;
}

bool Fourx4_Board::is_draw(Player<char>* player) {
    // Consider draw after many moves without a win
    return n_moves >= 40 && !is_win(player); // increased threshold to avoid early draw
}

bool Fourx4_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

bool Fourx4_Board::is_valid_move(int from_x, int from_y, int to_x, int to_y, char symbol) {
    // Check bounds
    if (from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4 ||
        to_x < 0 || to_x >= 4 || to_y < 0 || to_y >= 4) {
        return false;
    }

    // Check if moving own token
    if (board[from_x][from_y] != symbol) {
        return false;
    }

    // Check if destination is empty
    if (board[to_x][to_y] != blank_symbol) {
        return false;
    }

    // Check if move is adjacent (horizontal or vertical only, no diagonal)
    int dx = abs(from_x - to_x);
    int dy = abs(from_y - to_y);

    bool is_adjacent = (dx == 1 && dy == 0) || (dx == 0 && dy == 1);

    if (!is_adjacent) {
        return false;
    }

    return true;
}

vector<pair<int, int>> Fourx4_Board::get_player_tokens(char symbol) {
    vector<pair<int, int>> tokens;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == symbol) {
                tokens.push_back({i, j});
            }
        }
    }
    return tokens;
}

// --------------------
// Helper methods for AI (copy/restore board and n_moves)
vector<vector<char>> Fourx4_Board::get_board_copy() {
    return board; // board is a vector<vector<char>> inherited from Board
}

void Fourx4_Board::set_board_copy(const vector<vector<char>>& b) {
    if (b.size() == board.size() && b[0].size() == board[0].size()) {
        board = b;
    }
}

int Fourx4_Board::get_n_moves_copy() {
    return n_moves;
}

void Fourx4_Board::set_n_moves_copy(int nm) {
    n_moves = nm;
}
// --------------------

Fourx4_UI::Fourx4_UI() : UI<char>("Welcome to 4x4 Tic-Tac-Toe!", 3) {}

Player<char>* Fourx4_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";
    return new Fourx4_Player(name, symbol, type);
}

Move<char>* Fourx4_UI::get_move(Player<char>* player) {
    int from_x, from_y, to_x, to_y;
    char symbol = player->get_symbol();

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\n" << player->get_name() << "'s turn!\n";

        // Show player's tokens
        Fourx4_Board* board = dynamic_cast<Fourx4_Board*>(player->get_board_ptr());
        if (!board) {
            cout << "Error: Invalid board type!\n";
            return new Move<char>(-1, -1, symbol);
        }

        vector<pair<int, int>> tokens = board->get_player_tokens(symbol);

        cout << "Your tokens are at positions: ";
        for (auto& token : tokens) {
            cout << "(" << token.first << "," << token.second << ") ";
        }
        cout << "\n";

        while (true) {
            cout << "Enter source coordinates (row col) of your token to move: ";
            if (!(cin >> from_x >> from_y)) {
                cout << "Invalid input! Please enter numbers.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cout << "Enter destination coordinates (row col) to move to: ";
            if (!(cin >> to_x >> to_y)) {
                cout << "Invalid input! Please enter numbers.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            // Validate and execute the move
            if (board->execute_move(from_x, from_y, to_x, to_y, symbol)) {
                break;
            }
            cout << "Invalid move! Please try again.\n";
        }

        cout << "Move registered: moved " << symbol << " from (" << from_x << "," << from_y
             << ") to (" << to_x << "," << to_y << ")\n";

        // Return the destination as a regular Move for framework compatibility
        return new Move<char>(to_x, to_y, symbol);
    }
    else { // COMPUTER player - HARD AI: minimax + blocking + threat avoidance
        cout << "\nComputer " << player->get_name() << "'s turn (" << symbol << ")\n";

        Fourx4_Board* boardPtr = dynamic_cast<Fourx4_Board*>(player->get_board_ptr());
        if (!boardPtr) {
            cout << "Error: Invalid board type!\n";
            return new Move<char>(-1, -1, symbol);
        }

        char mySym = symbol;
        char oppSym = (symbol == 'X') ? 'O' : 'X';

        // generate legal moves for a symbol
        auto generate_moves = [&](char s) -> vector<tuple<int,int,int,int>> {
            vector<tuple<int,int,int,int>> moves;
            auto tokens = boardPtr->get_player_tokens(s);
            int dirs[4][2] = {{0,1},{1,0},{0,-1},{-1,0}};
            for (auto &t : tokens) {
                int fx = t.first, fy = t.second;
                for (int d=0; d<4; ++d) {
                    int tx = fx + dirs[d][0], ty = fy + dirs[d][1];
                    if (tx>=0 && tx<4 && ty>=0 && ty<4) {
                        if (boardPtr->get_board_copy()[tx][ty] == '.') {
                            moves.emplace_back(fx,fy,tx,ty);
                        }
                    }
                }
            }
            return moves;
        };

        // quick terminal check helper
        auto wins_after_move = [&](char moverSym, int fx, int fy, int tx, int ty) -> bool {
            auto saved = boardPtr->get_board_copy();
            int saved_n = boardPtr->get_n_moves_copy();
            bool ok = boardPtr->execute_move(fx,fy,tx,ty,moverSym);
            bool win = false;
            if (ok) {
                Fourx4_Player tmp(moverSym == 'X' ? "Xtmp" : "Otmp", moverSym, PlayerType::COMPUTER);
                win = boardPtr->is_win(&tmp);
            }
            boardPtr->set_board_copy(saved);
            boardPtr->set_n_moves_copy(saved_n);
            return win;
        };

        // evaluation heuristics:
        // +1000 win, -1000 loss, else score = (#my almost-3) - (#opp almost-3) scaled
        auto evaluate_board = [&](char maximizingSymbol) -> int {
            Fourx4_Player maxP("tmp", maximizingSymbol, PlayerType::COMPUTER);
            Fourx4_Player minP("tmp2", (maximizingSymbol == 'X' ? 'O' : 'X'), PlayerType::COMPUTER);

            if (boardPtr->is_win(&maxP)) return 1000;
            if (boardPtr->is_win(&minP)) return -1000;

            auto count_almost3 = [&](char s)->int {
                int cnt = 0;
                // rows
                for (int i=0;i<4;i++){
                    for (int j=0;j<2;j++){
                        int s_count=0, empty_count=0;
                        for (int k=0;k<3;k++){
                            char c = boardPtr->get_board_copy()[i][j+k];
                            if (c==s) s_count++;
                            else if (c=='.') empty_count++;
                        }
                        if (s_count==2 && empty_count==1) cnt++;
                    }
                }
                // cols
                for (int j=0;j<4;j++){
                    for (int i=0;i<2;i++){
                        int s_count=0, empty_count=0;
                        for (int k=0;k<3;k++){
                            char c = boardPtr->get_board_copy()[i+k][j];
                            if (c==s) s_count++;
                            else if (c=='.') empty_count++;
                        }
                        if (s_count==2 && empty_count==1) cnt++;
                    }
                }
                // TL-BR diagonals
                for (int i=0;i<2;i++){
                    for (int j=0;j<2;j++){
                        int s_count=0, empty_count=0;
                        for (int k=0;k<3;k++){
                            char c = boardPtr->get_board_copy()[i+k][j+k];
                            if (c==s) s_count++;
                            else if (c=='.') empty_count++;
                        }
                        if (s_count==2 && empty_count==1) cnt++;
                    }
                }
                // TR-BL diagonals
                for (int i=0;i<2;i++){
                    for (int j=2;j<4;j++){
                        int s_count=0, empty_count=0;
                        for (int k=0;k<3;k++){
                            char c = boardPtr->get_board_copy()[i+k][j-k];
                            if (c==s) s_count++;
                            else if (c=='.') empty_count++;
                        }
                        if (s_count==2 && empty_count==1) cnt++;
                    }
                }
                return cnt;
            };

            int myAlmost = count_almost3(mySym);
            int oppAlmost = count_almost3(oppSym);
            return (myAlmost - oppAlmost) * 10;
        };

        // Minimax with alpha-beta pruning. depth parameter controls lookahead.
        function<int(int,int,int,char)> minimax = [&](int depth, int alpha, int beta, char toMove)->int {
            Fourx4_Player me_tmp("meTmp", mySym, PlayerType::COMPUTER);
            Fourx4_Player opp_tmp("oppTmp", oppSym, PlayerType::COMPUTER);
            if (boardPtr->is_win(&me_tmp)) return 1000;
            if (boardPtr->is_win(&opp_tmp)) return -1000;
            if (depth == 0) return evaluate_board(mySym);

            if (toMove == mySym) {
                int maxEval = INT_MIN;
                auto moves = generate_moves(mySym);
                if (moves.empty()) return evaluate_board(mySym);
                for (auto &m : moves) {
                    int fx,fy,tx,ty;
                    tie(fx,fy,tx,ty) = m;
                    auto saved = boardPtr->get_board_copy();
                    int saved_n = boardPtr->get_n_moves_copy();
                    boardPtr->execute_move(fx,fy,tx,ty,mySym);

                    // If after our move opponent can immediately win, treat that move as very bad
                    bool opp_can_win = false;
                    auto oppmoves = generate_moves(oppSym);
                    for (auto &om : oppmoves) {
                        int ofx,ofy,otx,oty;
                        tie(ofx,ofy,otx,oty) = om;
                        if (wins_after_move(oppSym, ofx,ofy,otx,oty)) {
                            opp_can_win = true;
                            break;
                        }
                    }
                    int eval;
                    if (opp_can_win) {
                        eval = -900; // avoid moves that give immediate opponent win
                    } else {
                        eval = minimax(depth-1, alpha, beta, oppSym);
                    }

                    boardPtr->set_board_copy(saved);
                    boardPtr->set_n_moves_copy(saved_n);

                    maxEval = max(maxEval, eval);
                    alpha = max(alpha, eval);
                    if (alpha >= beta) break;
                }
                return maxEval;
            } else {
                int minEval = INT_MAX;
                auto moves = generate_moves(oppSym);
                if (moves.empty()) return evaluate_board(mySym);
                for (auto &m : moves) {
                    int fx,fy,tx,ty;
                    tie(fx,fy,tx,ty) = m;
                    auto saved = boardPtr->get_board_copy();
                    int saved_n = boardPtr->get_n_moves_copy();
                    boardPtr->execute_move(fx,fy,tx,ty,oppSym);

                    // If opponent move allows us immediate win, it's a bad branch for opp (good for us)
                    bool i_can_win = false;
                    auto mymoves = generate_moves(mySym);
                    for (auto &mm : mymoves) {
                        int mfx,mfy,mtx,mty;
                        tie(mfx,mfy,mtx,mty) = mm;
                        if (wins_after_move(mySym, mfx,mfy,mtx,mty)) {
                            i_can_win = true;
                            break;
                        }
                    }
                    int eval;
                    if (i_can_win) {
                        eval = 900; // opponent shouldn't play into us winning, so treat as good for us
                    } else {
                        eval = minimax(depth-1, alpha, beta, mySym);
                    }

                    boardPtr->set_board_copy(saved);
                    boardPtr->set_n_moves_copy(saved_n);

                    minEval = min(minEval, eval);
                    beta = min(beta, eval);
                    if (beta <= alpha) break;
                }
                return minEval;
            }
        };

        // Strategy:
        // 1) If we can win in one move -> do it.
        // 2) If opponent can win in one move -> block that move (prefer blocks that also create our threats)
        // 3) Otherwise run minimax with alpha-beta to choose best move, avoiding moves that allow immediate opponent wins.
        auto myMoves = generate_moves(mySym);
        // 1) immediate win
        vector<tuple<int,int,int,int>> winningMoves;
        for (auto &m : myMoves) {
            int fx,fy,tx,ty;
            tie(fx,fy,tx,ty) = m;
            if (wins_after_move(mySym, fx,fy,tx,ty)) {
                winningMoves.push_back(m);
            }
        }
        if (!winningMoves.empty()) {
            // choose randomly among winning moves
            std::uniform_int_distribution<int> dist(0, (int)winningMoves.size()-1);
            auto chosen = winningMoves[dist(_rng)];
            int fx,fy,tx,ty; tie(fx,fy,tx,ty) = chosen;
            boardPtr->execute_move(fx,fy,tx,ty,mySym);
            cout << "Computer plays winning move from ("<<fx<<","<<fy<<") to ("<<tx<<","<<ty<<")\n";
            return new Move<char>(tx, ty, mySym);
        }

        // 2) check opponent immediate winning moves -> block them
        auto oppMoves = generate_moves(oppSym);
        vector<tuple<int,int,int,int>> oppWins;
        for (auto &om : oppMoves) {
            int ofx,ofy,otx,oty; tie(ofx,ofy,otx,oty) = om;
            if (wins_after_move(oppSym, ofx,ofy,otx,oty)) {
                oppWins.push_back(om);
            }
        }
        if (!oppWins.empty()) {
            // For each opponent-winning move, try to find a blocking move (i.e., move to the destination cell or change pattern)
            // blocking can be by moving one of our tokens into that cell (if legal) or moving to create own immediate threat that prevents opp
            // We'll prioritize moves that block multiple opponent threats.
            // Build a map dest -> how many opponent threats target it
            map<pair<int,int>, int> threatCount;
            for (auto &om : oppWins) {
                int ofx,ofy,otx,oty; tie(ofx,ofy,otx,oty) = om;
                threatCount[{otx,oty}]++;
            }

            // collect candidate blocking moves
            vector<pair<int,tuple<int,int,int,int>>> blocks; // score, move
            for (auto &m : myMoves) {
                int fx,fy,tx,ty; tie(fx,fy,tx,ty) = m;
                int score = 0;
                // if we move INTO a threatened destination -> good
                auto it = threatCount.find({tx,ty});
                if (it != threatCount.end()) score += 1000 * it->second;
                // if our move creates a win -> even better (should have been caught earlier)
                if (wins_after_move(mySym, fx,fy,tx,ty)) score += 2000;
                // if our move creates an "almost" (two in row) raise score
                // quick heuristic: count how many lines become 2-of-us + empty
                auto saved = boardPtr->get_board_copy();
                int saved_n = boardPtr->get_n_moves_copy();
                boardPtr->execute_move(fx,fy,tx,ty,mySym);
                int heuristicGain = evaluate_board(mySym);
                boardPtr->set_board_copy(saved);
                boardPtr->set_n_moves_copy(saved_n);
                score += heuristicGain;
                blocks.push_back({score, make_tuple(fx,fy,tx,ty)});
            }
            if (!blocks.empty()) {
                // choose block move with best score
                sort(blocks.begin(), blocks.end(), [](auto &a, auto &b){ return a.first > b.first; });
                auto best = blocks.front().second;
                int fx,fy,tx,ty; tie(fx,fy,tx,ty) = best;
                boardPtr->execute_move(fx,fy,tx,ty,mySym);
                cout << "Computer blocks move: from ("<<fx<<","<<fy<<") to ("<<tx<<","<<ty<<")\n";
                return new Move<char>(tx, ty, mySym);
            }
        }

        // 3) fallback to minimax search
        int searchDepth = 5; // reasonable depth for performance; adjust if needed
        int bestScore = INT_MIN;
        vector<tuple<int,int,int,int>> bestMoves;

        for (auto &m : myMoves) {
            int fx,fy,tx,ty; tie(fx,fy,tx,ty) = m;
            auto saved = boardPtr->get_board_copy();
            int saved_n = boardPtr->get_n_moves_copy();
            boardPtr->execute_move(fx,fy,tx,ty,mySym);

            // avoid moves that immediately allow opponent to win
            bool oppCanWinNext = false;
            auto opps = generate_moves(oppSym);
            for (auto &om : opps) {
                int ofx,ofy,otx,oty; tie(ofx,ofy,otx,oty) = om;
                if (wins_after_move(oppSym, ofx,ofy,otx,oty)) { oppCanWinNext = true; break; }
            }

            int score;
            if (oppCanWinNext) {
                score = -900; // strongly discourage
            } else {
                score = minimax(searchDepth-1, INT_MIN, INT_MAX, oppSym);
            }

            boardPtr->set_board_copy(saved);
            boardPtr->set_n_moves_copy(saved_n);

            if (score > bestScore) {
                bestScore = score;
                bestMoves.clear();
                bestMoves.push_back(m);
            } else if (score == bestScore) {
                bestMoves.push_back(m);
            }
        }

        if (!bestMoves.empty()) {
            // randomize among best moves to avoid deterministic pattern
            std::uniform_int_distribution<int> dist(0, (int)bestMoves.size()-1);
            auto chosen = bestMoves[dist(_rng)];
            int fx,fy,tx,ty; tie(fx,fy,tx,ty) = chosen;
            bool ok = boardPtr->execute_move(fx,fy,tx,ty,mySym);
            if (!ok) {
                // fallback: pick any legal move
                for (auto &m : myMoves) {
                    int sx,sy,dx,dy; tie(sx,sy,dx,dy) = m;
                    if (boardPtr->execute_move(sx,sy,dx,dy,mySym)) {
                        cout << "Computer fallback moves " << mySym << " from (" << sx << "," << sy
                             << ") to (" << dx << "," << dy << ")\n";
                        return new Move<char>(dx, dy, mySym);
                    }
                }
                return new Move<char>(-1,-1,mySym);
            } else {
                cout << "Computer moves " << mySym << " from (" << fx << "," << fy
                     << ") to (" << tx << "," << ty << ")\n";
                return new Move<char>(tx, ty, mySym);
            }
        }

        // final fallback: any legal move (shouldn't reach)
        if (!myMoves.empty()) {
            int idx = std::uniform_int_distribution<int>(0, (int)myMoves.size()-1)(_rng);
            int fx,fy,tx,ty; tie(fx,fy,tx,ty) = myMoves[idx];
            boardPtr->execute_move(fx,fy,tx,ty,mySym);
            cout << "Computer fallback (last) moves " << mySym << " from (" << fx << "," << fy
                 << ") to (" << tx << "," << ty << ")\n";
            return new Move<char>(tx, ty, mySym);
        }

        // no move possible
        cout << "Computer cannot find a valid move!\n";
        return new Move<char>(-1,-1,mySym);
    }
}
