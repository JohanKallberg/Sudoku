#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <array>

namespace fs = std::filesystem;

const char SUDOKU_FILE_SIZE = 97;

using sudoku = std::array<std::array<char, 9>, 9>;
using sudokuSpace = std::array<std::array<std::array<char, 11>, 9>, 9>;

bool readSudoku(const std::string& filename, sudoku& result) {
	char buffer[SUDOKU_FILE_SIZE];
	std::ifstream file(filename);
	if (!file.is_open()) {
		return 0;
	}
	file.read(buffer, SUDOKU_FILE_SIZE);
	file.close();

	for (char row = 0; row < 9; row++) {
		for (char col = 0; col < 9; col++) {
			char val = buffer[row * 10 + col] - '0';
			result[row][col] = val <= 9 && val >= 1 ? val : 0;
		}
	}
	return true;
}

void printPossible(const sudokuSpace& toPrint) {
	for (char i = 0; i < 9; i++)
	{
		if (i % 3 == 0)
			std::cout << "____________________" << std::endl;
		for (char j = 0; j < 9; j++)
		{
			if (j % 3 == 0)
				std::cout << '|';
			std::cout << (int)toPrint[i][j][0] << " ";
		}
		std::cout << std::endl;
	}
}

void printSudoku(const sudoku& toPrint) {
	for (char i = 0; i < 9; i++)
	{
		if (i % 3 == 0)
			std::cout << "____________________" << std::endl;
		for (char j = 0; j < 9; j++)
		{
			if (j % 3 == 0)
				std::cout << '|';
			std::cout << (int)toPrint[i][j] << " ";
		}
		std::cout << std::endl;
	}
}

bool solveSudoku(const sudoku& toSolve, sudoku& result, int& difficulty)
{
	printSudoku(toSolve);
	sudokuSpace possibleSolutions;
	char tilesLeftToSolve = 0;
	for (char row = 0; row < 9; row++) {
		for (char col = 0; col < 9; col++) {
			if (toSolve[row][col]) {
				possibleSolutions[row][col][0] = toSolve[row][col];
				result[row][col] = possibleSolutions[row][col][0];
			}
			else {
				tilesLeftToSolve++;
				for (char i = 0; i < 10; i++) {
					possibleSolutions[row][col][i] = i;
				}
			}
		}
	}

	char prevTileLeftToSolve = 9 * 9;
	while (true) {
		if (tilesLeftToSolve == 0) {
			return true;
		}
		if (prevTileLeftToSolve == tilesLeftToSolve) {
			//we have to guess (and we have to guess all possible solutions to make sure only one solution is possible) we count guesses is good for grading
			char rowToGuess = 0;
			char colToGuess = 0;
			char minRequiredGuesses = 9;
			for (char row = 0; row < 9; row++) {
				for (char col = 0; col < 9; col++) {
					if (possibleSolutions[row][col][0] || possibleSolutions[row][col][10] >= minRequiredGuesses) {
						continue;
					}
					minRequiredGuesses = possibleSolutions[row][col][10];
					rowToGuess = row;
					colToGuess = col;
				}
			}
			int validGuesses = 0;
			difficulty += minRequiredGuesses;
			int newguess = 1;
			sudoku success{};
			for (char i = 1; i < 10; i++) {
				if (possibleSolutions[rowToGuess][colToGuess][i])
				{
					sudoku guess = result;
					sudoku guessResult{};
					guess[rowToGuess][colToGuess] = i;
					int aggregateDifficulty = difficulty;

					if (solveSudoku(guess, guessResult, aggregateDifficulty))
					{
						difficulty += aggregateDifficulty;
						validGuesses++;
						success = guessResult;
					}
					newguess++;
				}
			}
			if (validGuesses == 1) {
				result = success;
				return true;
			}
			return false;
		}
		prevTileLeftToSolve = tilesLeftToSolve;
		std::cout << "Current State: " << std::endl;
		printPossible(possibleSolutions);
		for (char row = 0; row < 9; row++) {
			for (char col = 0; col < 9; col++) {
				if (possibleSolutions[row][col][0]) {
					continue;
				}

				//eliminate by row and col
				for (char i = 0; i < 9; i++) {
					char rowValue = possibleSolutions[row][i][0];
					if (rowValue) {
						possibleSolutions[row][col][rowValue] = 0;
					}
					char colValue = possibleSolutions[i][col][0];
					if (colValue) {
						possibleSolutions[row][col][colValue] = 0;
					}
				}
				//eliminate by square
				char squareRow = row / 3;
				char squareCol = col / 3;
				for (char srow = 0; srow < 3; srow++) {
					for (char scol = 0; scol < 3; scol++) {
						char sval = possibleSolutions[squareRow * 3 + srow][squareCol * 3 + scol][0];
						if (sval) {
							possibleSolutions[row][col][sval] = 0;
						}
					}
				}

				//count available solutions
				char solution = 0;
				char solutionCount = 0;
				for (char i = 1; i < 10; i++) {
					if (possibleSolutions[row][col][i]) {
						solution = possibleSolutions[row][col][i];
						solutionCount++;
					}
				}
				possibleSolutions[row][col][10] = solutionCount;
				if (1 == solutionCount) {
					possibleSolutions[row][col][0] = solution;
					result[row][col] = solution;
					tilesLeftToSolve--;
				}
				else if (solutionCount == 0)
				{
					std::cout << "impossible " << (int)row << (int)col << std::endl;
					// it is impossible abort
					return false;
				}
			}
		}
		/*
		// assign based on only possible
		for (char row = 0; row < 9; row++) {
			for (char col = 0; col < 9; col++) {
				if (possibleSolutions[row][col][0]) {
					continue;
				}
				//if one of the solutions don't appear in any other possible for the row, col,square it is correct.
				for (char i = 1; i < 10; i++) {
					if (!possibleSolutions[row][col][i]) {
						continue;
					}
					char rowPossible = 0;
					char colPossible = 0;
					for (char j = 0; j < 9; j++) {
						if (possibleSolutions[row][j][i] && col != j)
							rowPossible++;
						if (possibleSolutions[j][col][i] && row != j)
							colPossible++;
					}
					if (!rowPossible || !colPossible) {
						possibleSolutions[row][col][0] = possibleSolutions[row][col][i];
						result[row][col] = possibleSolutions[row][col][i];
						tilesLeftToSolve--;
						break;
					}
					char squarePossible = 0;
					char squareRow = row / 3;
					char squareCol = col / 3;
					for (char srow = 0; srow < 3; srow++) {
						for (char scol = 0; scol < 3; scol++) {
							char sval = possibleSolutions[squareRow * 3 + srow][squareCol * 3 + scol][i];
							if (sval && squareRow * 3 + srow != row && squareCol * 3 + scol != col) {
								squarePossible++;
							}
						}
					}
					if (!squarePossible) {
						possibleSolutions[row][col][0] = possibleSolutions[row][col][i];
						result[row][col] = possibleSolutions[row][col][i];
						tilesLeftToSolve--;
						break;
					}
				}
			}
		}*/
	}
}


int main(int argc, char* argv[])
{
	fs::path working_dir = fs::current_path();
	std::string select;
	std::cout << "In Working dir " << working_dir << std::endl;
	while (true) {
		try {
			// Iterate through directory
			for (const auto& entry : fs::directory_iterator(working_dir)) {
				if (entry.is_regular_file() && entry.file_size() == SUDOKU_FILE_SIZE) {
					std::cout << entry.path().filename() << std::endl;
					std::cout << "Solve? y/n or quit: ";
					std::getline(std::cin, select);
					if (select == "y") {
						sudoku toSolve{};
						if (readSudoku(entry.path().string(), toSolve)) {
							sudoku solution{};
							int difficulty = 0;
							if (solveSudoku(toSolve, solution, difficulty)) {
								std::cout << "Solved " << entry.path().filename() << " difficulty " << difficulty << std::endl;
								printSudoku(solution);
							}
							else {
								std::cout << "Failed to solve" << entry.path().filename() << " difficulty " << difficulty << std::endl;
							}
						}

					}
					else if (select == "n") {
						continue;
					}
					else {
						return 0;
					}

				}
			}
		}
		catch (const std::exception& e) {
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}
	return 0;
}