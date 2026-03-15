#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

void print_board(char b[3][3]) { //initial conditions set up a 3/3 grid (only how the board functions not the board itself)
    cout << "\n";
    for (int i = 0; i < 3; i++) { //for loop iterates through the three rows (012)
        for (int j = 0; j < 3; j++) {//same thing but for columns
            cout << b[i][j];
        }
        cout << "\n\n";
    }
}

char check_winner(char b[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (b[i][0] != '.' && b[i][0] == b[i][1] && b[i][1] == b[i][2]) return b[i][0];
        if (b[0][i] != '.' && b[0][i] == b[1][i] && b[1][i] == b[2][i]) return b[0][i];
    }

    if (b[0][0] != '.' && b[0][0] == b[1][1] && b[1][1] == b[2][2]) return b[0][0];
    if (b[0][2] != '.' && b[0][2] == b[1][1] && b[1][1] == b[2][0]) return b[0][2];

    return '.';
}

bool board_full(char b[3][3]) { //this function checks if the board is empty or full
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b[i][j] == '.') return false;
        }
    }
    return true;
}

void player_move(char b[3][3]) { //player move logic
    int move;
    int row, col;

    while (true) {
        cout << "Select your move (numeric keypad): ";
        cin >> move;

        if (cin.fail()) { //.fail is used here if player types in anything that isnt a number
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid move; please select again\n";
            continue;
        }

        if (move < 1 || move > 9) {
            cout << "Invalid move; please select again\n";
            continue;
        }

        row = 2 - (move - 1) / 3;
        col = (move - 1) % 3;

        if (b[row][col] != '.') {
            cout << "Invalid move; please select again\n";
            continue;
        }

        b[row][col] = 'x'; //places the x in the chosen rown, column
        break; 
    }
}

void computer_move(char b[3][3]) { //computer player logic
    int move, row, col;

    while (true) {
        move = rand() % 9 + 1; //computer picks random number from 1-9
        row = 2 - (move - 1) / 3; 
        col = (move - 1) % 3;

        if (b[row][col] == '.') {
            b[row][col] = 'o';
            cout << "Computer chose: " << move << "\n";
            break;
        }
    }
}

int main() {
    srand(time(0));

    char board[3][3] = { //here we actually set up the board
        {'.', '.', '.'},
        {'.', '.', '.'},
        {'.', '.', '.'}
    };

    while (true) {
        print_board(board);
        player_move(board);

        if (check_winner(board) == 'x') {
            print_board(board);
            cout << "Player X wins!\n";
            break;
        }

        if (board_full(board)) {
            print_board(board);
            cout << "It's a draw!\n";
            break;
        }

        computer_move(board);

        if (check_winner(board) == 'o') {
            print_board(board);
            cout << "Computer (O) wins!\n";
            break;
        }

        if (board_full(board)) {
            print_board(board);
            cout << "It's a draw!\n";
            break;
        }
    }

    return 0;
}