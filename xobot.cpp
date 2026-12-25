#error "gate proof: this line must stop the build"
// XOBot - tic-tac-toe with an unbeatable minimax AI in C++
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

char board[9] = {'1','2','3','4','5','6','7','8','9'};

void draw() {
    cout << "\n";
    for (int i = 0; i < 9; i += 3)
        cout << " " << board[i] << " | " << board[i+1] << " | " << board[i+2] << "\n";
    cout << "\n";
}

void legend() {
    cout << "Empty squares show their own number (1-9). Type a number to play there.\n";
    cout << "You are X, the computer is O.\n";
}

char winner() {
    const int lines[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (auto& l : lines)
        if (board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]])
            return board[l[0]];
    return ' ';
}

bool full() {
    for (char c : board) if (c != 'X' && c != 'O') return false;
    return true;
}

int minimax(bool aiTurn, int depth) {
    char w = winner();
    if (w == 'O') return 10 - depth;  // AI wins
    if (w == 'X') return depth - 10;  // human wins
    if (full()) return 0;
    int best = aiTurn ? -100 : 100;
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            char keep = board[i];
            board[i] = aiTurn ? 'O' : 'X';
            int score = minimax(!aiTurn, depth + 1);
            board[i] = keep;
            best = aiTurn ? max(best, score) : min(best, score);
        }
    }
    return best;
}

int bestMove() {
    int best = -100, move = -1;
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            char keep = board[i];
            board[i] = 'O';
            int score = minimax(false, 0);
            board[i] = keep;
            if (score > best) { best = score; move = i; }
        }
    }
    return move;
}

void reset() {
    for (int i = 0; i < 9; i++) board[i] = char('1' + i);
}

void finish() {
    char w = winner();
    if (w == ' ') cout << "Result: draw - the AI cannot be beaten.\n";
    else cout << "Result: " << w << " wins.\n";
}

int demo() {
    // a fixed game: the human takes corners, the AI answers perfectly
    reset();
    legend();
    draw();
    vector<int> humanMoves = {0, 2, 6, 7};
    for (int m : humanMoves) {
        if (board[m] == 'X' || board[m] == 'O') continue;
        board[m] = 'X';
        cout << "Human plays " << m + 1 << "\n";
        draw();
        if (winner() != ' ' || full()) break;
        int ai = bestMove();
        board[ai] = 'O';
        cout << "AI plays " << ai + 1 << "\n";
        draw();
        if (winner() != ' ' || full()) break;
    }
    finish();
    return 0;
}

void help() {
    cout << "XOBot - tic-tac-toe against an unbeatable minimax AI\n"
         << "Usage: ./xobot [--demo | --help]\n\n"
         << "  ./xobot          play a game: type 1-9 for your square, q to stop\n"
         << "  ./xobot --demo   run the recorded demo game\n"
         << "  ./xobot --help   this text\n";
}

int main(int argc, char** argv) {
    if (argc > 1) {
        string a = argv[1];
        if (a == "--help" || a == "-h") { help(); return 0; }
        if (a == "--demo") return demo();
        cout << "Unknown option: " << a << "\n";
        help();
        return 1;
    }
    reset();
    legend();
    draw();
    while (true) {
        cout << "Your move (1-9, q to stop): ";
        string in;
        if (!(cin >> in)) break;
        if (in == "q" || in == "Q") { cout << "Stopped.\n"; return 0; }
        if (in.size() != 1 || in[0] < '1' || in[0] > '9') {
            cout << "Type one number from 1 to 9.\n";
            continue;
        }
        int m = in[0] - '1';
        if (board[m] == 'X' || board[m] == 'O') {
            cout << "That square is taken. Empty squares show their number.\n";
            continue;
        }
        board[m] = 'X';
        draw();
        if (winner() != ' ' || full()) { finish(); return 0; }
        int ai = bestMove();
        board[ai] = 'O';
        cout << "AI plays " << ai + 1 << "\n";
        draw();
        if (winner() != ' ' || full()) { finish(); return 0; }
    }
    return 0;
}
