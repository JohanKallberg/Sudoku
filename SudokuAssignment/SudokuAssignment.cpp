#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <array>
#include <random>

namespace fs = std::filesystem;

const char SUDOKU_FILE_SIZE = 97;

using sudoku = std::array<std::array<char, 9>, 9>;
using sudokuSpace = std::array<std::array<std::array<char, 11>, 9>, 9>;
enum class SudokuStatus {
	UNVERIFIED,
	SOLVED,
	FAIL_INCOMPLETE,
	FAIL_NO_SOLUTION
};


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

std::string grade(const int difficulty) {
	if (difficulty < 10)
		return "Easy";
	if (difficulty < 30)
		return "Medium";
	if (difficulty < 50)
		return "Hard";
	return "Samurai";
}

bool brokenStatus(const SudokuStatus status) {
	switch (status)
	{
	case SudokuStatus::FAIL_INCOMPLETE:
	case SudokuStatus::FAIL_NO_SOLUTION:
		return true;
	default:
		return false;
		break;
	}
}

SudokuStatus eliminateSolutions(sudokuSpace& toUpdate) {
	for (char row = 0; row < 9; row++) {
		for (char col = 0; col < 9; col++) {
			if (toUpdate[row][col][0]) {
				continue;
			}

			//eliminate by row and col
			for (char i = 0; i < 9; i++) {
				char rowValue = toUpdate[row][i][0];
				if (rowValue) {
					toUpdate[row][col][rowValue] = 0;
				}
				char colValue = toUpdate[i][col][0];
				if (colValue) {
					toUpdate[row][col][colValue] = 0;
				}
			}
			//eliminate by square
			char squareRow = row / 3;
			char squareCol = col / 3;
			for (char srow = 0; srow < 3; srow++) {
				for (char scol = 0; scol < 3; scol++) {
					char sval = toUpdate[squareRow * 3 + srow][squareCol * 3 + scol][0];
					if (sval) {
						toUpdate[row][col][sval] = 0;
					}
				}
			}

			//count available solutions
			char solutionCount = 0;
			for (char i = 1; i < 10; i++) {
				if (toUpdate[row][col][i]) {
					solutionCount++;
				}
			}
			toUpdate[row][col][10] = solutionCount;
			if (solutionCount == 0)
			{
				return SudokuStatus::FAIL_NO_SOLUTION;
			}
		}
	}
	return SudokuStatus::UNVERIFIED;
}

SudokuStatus initSpace(const sudoku& solve, sudokuSpace& toInit, char& openTiles) {
	openTiles = 0;
	for (char row = 0; row < 9; row++) {
		for (char col = 0; col < 9; col++) {
			if (solve[row][col]) {
				toInit[row][col][0] = solve[row][col];
				for (char i = 0; i < 9; i++) {
					if (solve[row][col] == solve[row][i] && i != col) {
						return SudokuStatus::FAIL_NO_SOLUTION;
					}
					if (solve[row][col] == solve[i][col] && i != row) {
						return SudokuStatus::FAIL_NO_SOLUTION;
					}
				}
				//eliminate by square
				char squareRow = row / 3;
				char squareCol = col / 3;
				for (char srow = 0; srow < 3; srow++) {
					for (char scol = 0; scol < 3; scol++) {
						char sval = solve[squareRow * 3 + srow][squareCol * 3 + scol];
						if (solve[row][col] == sval && !(row == squareRow * 3 + srow && col == squareCol * 3 + scol)) {
							return SudokuStatus::FAIL_NO_SOLUTION;
						}
					}
				}
			}
			else {
				openTiles++;
				for (char i = 0; i < 10; i++) {
					toInit[row][col][i] = i;
				}
			}
		}
	}
	return eliminateSolutions(toInit);

}

SudokuStatus solveSudoku(sudoku& solve, int& difficulty) {
	sudokuSpace possibleSolutions;
	char openTiles = 0;
	auto status = initSpace(solve, possibleSolutions, openTiles);
	if (brokenStatus(status)) {
		return status;
	}
	char prevOpenTiles = 9 * 9;
	while (true) {
		if (openTiles == 0) {
			return SudokuStatus::SOLVED;
		}
		if (prevOpenTiles == openTiles) {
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
			sudoku success{};
			for (char i = 1; i < 10; i++) {
				if (possibleSolutions[rowToGuess][colToGuess][i]) {
					sudoku guess = solve;
					guess[rowToGuess][colToGuess] = i;
					int aggregateDifficulty = difficulty;
					auto res = solveSudoku(guess, aggregateDifficulty);
					if (SudokuStatus::SOLVED == res) {
						difficulty += aggregateDifficulty;
						validGuesses++;
						success = guess;
					}
					else if (SudokuStatus::FAIL_INCOMPLETE == res)
						return res;

				}
			}
			if (validGuesses == 1) {
				solve = success;
				return SudokuStatus::SOLVED;
			}
			else if (validGuesses > 1)
				return SudokuStatus::FAIL_INCOMPLETE;
			return SudokuStatus::FAIL_NO_SOLUTION;
		}

		prevOpenTiles = openTiles;
		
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
					solve[row][col] = solution;
					openTiles--;
				}
				else if (solutionCount == 0)
				{
					return SudokuStatus::FAIL_NO_SOLUTION;
				}
			}
		}
	}
}
	//this refacored version failes to solve the samurai sample, believes there are multiple solutions
/*
		prevOpenTiles = openTiles;
		status = eliminateSolutions(possibleSolutions);
		if (brokenStatus(status)) {
			return status;
		}
		for (char row = 0; row < 9; row++) {
			for (char col = 0; col < 9; col++) {
				if (possibleSolutions[row][col][0]) {
					continue;
				}
				if (1 == possibleSolutions[row][col][10]) {
					for (int i = 1; i < 10; i++) {
						if (possibleSolutions[row][col][i]) {
							solve[row][col] = possibleSolutions[row][col][i];
							break;
						}
					}
					possibleSolutions[row][col][0] = solve[row][col];
					openTiles--;
				}
			}
		}
	}
}
*/

sudoku generate() {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(1, 9);
	std::uniform_int_distribution<> sdist(0, 8);
	sudoku generated{};
	sudoku solveIt{};
	int diff;
	bool workingStart = false;
    sudokuSpace toSolve;
	sudokuSpace temp;
	char openTiles = 0;
	while (true) {
		for (char i = 0; i < 15; i++) {
			char row = sdist(gen);
			char col = sdist(gen);
			char guess = dist(gen);
			generated[row][col] = guess;
		}
		if (initSpace(generated,toSolve,openTiles) != SudokuStatus::FAIL_NO_SOLUTION)
			break;
		generated = {};
	}
	std::cout << "start generating" << std::endl;
	while (true) {
		char row = sdist(gen);
		char col = sdist(gen);
		char guess = dist(gen);
		temp = toSolve;
		if (generated[row][col] || !toSolve[row][col][guess])
			continue;
		toSolve[row][col][0] = guess;
		if (SudokuStatus::FAIL_NO_SOLUTION == eliminateSolutions(toSolve)) {
			toSolve = temp;
			continue;
		}

		generated[row][col] = guess;
		solveIt = generated;
		int difficulty = 0;
		switch (solveSudoku(solveIt, diff)) {
		case SudokuStatus::SOLVED:
			std::cout << "Generated grade " << grade(difficulty) << std::endl;
			printSudoku(generated);
			return generated;
			break;
		case SudokuStatus::FAIL_INCOMPLETE:
			continue;
		case SudokuStatus::FAIL_NO_SOLUTION:
			generated[row][col] = 0;
			toSolve = temp;
			break;
		default:
			break;
		}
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
					std::cout << "Solve? y/n or generate new? g or  quit: q" << std::endl;
					std::getline(std::cin, select);
					if ("y" == select) {
						sudoku toSolve{};
						if (readSudoku(entry.path().string(), toSolve)) {
							int difficulty = 0;
							std::cout << "Starting Sudoku: " << std::endl;
							printSudoku(toSolve);
							switch (solveSudoku(toSolve, difficulty)) {
							case SudokuStatus::SOLVED:
								std::cout << "Solved " << entry.path().filename() << " with the grade " << grade(difficulty) << std::endl;
								printSudoku(toSolve);
								break;
							case SudokuStatus::FAIL_INCOMPLETE:
								std::cout << "The soduku " << entry.path().filename() << " has more than one solution." << std::endl;
								break;
							case SudokuStatus::FAIL_NO_SOLUTION:
								std::cout << "The soduku " << entry.path().filename() << " has no valid solution." << std::endl;
								break;
							default:
								break;
							}
						}

					}
					else if ("n" == select) {
						continue;
					}
					else if ("g" == select) {
						generate();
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