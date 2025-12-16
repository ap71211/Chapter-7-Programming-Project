// Chapter 7 Programming Project.cpp : This file contains the 'main' function. Program execution begins and ends there
// 
//

#include <iostream>
#include <limits>
#include <cmath>
using namespace std;

const int SIZE = 3;
enum BoardState { PLAY, TIE, X_WIN, O_WIN };
enum WinnerCheck { SPACE_LEFT, NO_SPACE, WINNER };

void initiliazeBoard(char board[SIZE][SIZE]);
void displayBoard(const char board[SIZE][SIZE]);
void placeToken(char token, char board[SIZE][SIZE]);
void getLocation(int& row, int& col, const char board[SIZE][SIZE]);
BoardState getBoardState(char token, const char board[SIZE][SIZE]);
WinnerCheck checkForWinner(char token, const char board[SIZE][SIZE]);

int main()
{

	char board[SIZE][SIZE];
	char player1_token = 'X';
	char player2_token = 'O';

	initiliazeBoard(board);
	BoardState boardState = PLAY;

	displayBoard(board);

	while (boardState == PLAY) {
		cout << "\nPlayer 1 (X) turn.\n";
		placeToken(player1_token, board);
		displayBoard(board);

		boardState = getBoardState(player1_token, board);
		if (boardState == X_WIN || boardState == TIE) break;

		cout << "\nPlayer 2 (O) turn.\n";
		placeToken(player2_token, board);
		displayBoard(board);

		boardState = getBoardState(player2_token, board);

	}

	cout << "\n==============================\n";
	if (boardState == X_WIN) {
		cout << "PLayer 1 (X) WINS ! \n";
	}
	else if (boardState == O_WIN) {
		cout << "PLayer 2 (O) WINS ! \n";

	}
	else {
		cout << "IT'S A TIE ! \n";
	}
	cout << "==============================\n";

	return 0;


}

void initiliazeBoard(char board[SIZE][SIZE]) {
	for (int r = 0; r < SIZE; r++) {
		for (int c = 0; c < SIZE; c++) {
			board[r][c] = '*';
		}
	}
}

void displayBoard(const char board[SIZE][SIZE]){
	cout << "\n    1     2    3\n";
	cout << "   ----+----+----\n";
	for (int r = 0; r < SIZE; r++) {
		cout << (r + 1) << " | ";
		for (int c = 0; c < SIZE; c++) {
			cout << " " << board[r][c] << " | ";

		}
		cout << "\n   ----+----+----\n";

	}
}

void placeToken(char token, char board[SIZE][SIZE]) {
	int row, col;
	getLocation(row, col, board);
	board[row][col] = token;
}

void getLocation(int &row, int &col, const char board[SIZE][SIZE]){
	while (true) {
		cout << "Enter row (1-3): ";
		if (!(cin >> row)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid input. Please enter a number between 1 and 3.\n";
			continue;

		}

		cout << "Enter column (1-3): ";
		if (!(cin >> col)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid input. Please enter a number between 1 and 3.\n";
			continue;
		}

		row -= 1;
		col -= 1;

		if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
			cout << "Invalid input. Please enter numbers between 1 and 3.\n";
			continue;
		}
		if (board[row][col] != '*') {
			cout << "That space is already taken. Please choose another.\n";
			continue;
		}

		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return;
		
	}
}

BoardState getBoardState(char token, const char board[SIZE][SIZE]) {
	WinnerCheck state = checkForWinner(token, board);

	if (state == WINNER) {
		return (token == 'X') ? X_WIN : O_WIN;
		
	} else if (state == NO_SPACE) {
		return TIE;
	}
	else {

		return PLAY;
	}
}

WinnerCheck checkForWinner(char token, const char board[SIZE][SIZE]) {

	for (int r = 0; r < SIZE; r++) {
		bool rowWin = true; 
		for (int c = 0; c < SIZE; c++) {
			if (board[r][c] != token) rowWin = false;
		}
		if (rowWin) return WINNER;

	}

	for (int c = 0; c < SIZE; c++) {
		bool colWin = true;
		for (int r = 0; r < SIZE; r++) {
			if (board[r][c] != token) colWin = false;
		}
		if (colWin) return WINNER;
	}

	bool diag1 = true;
	for (int i = 0; i < SIZE; i++) {
		if (board[i][i] != token) diag1 = false;
	}
	if (diag1) return WINNER;

	bool diag2 = true;
	for (int i = 0; i < SIZE; i++) {
		if (board[i][SIZE - 1 - i] != token) diag2 = false;
	}
	if (diag2) return WINNER;

	for (int r = 0; r < SIZE; r++) {
		for (int c = 0; c < SIZE; c++) {
			if (board[r][c] == '*') {
				return SPACE_LEFT;
			}
		}

	}

	return NO_SPACE;
}




