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
enum class SudokuResult {
	SUCCESS,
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


SudokuResult solveSudoku(const sudoku& toSolve, sudoku& result, int& difficulty) {
	sudokuSpace possibleSolutions;
	char tilesLeftToSolve = 0;
	result = toSolve;
	for (char row = 0; row < 9; row++) {
		for (char col = 0; col < 9; col++) {
			if (toSolve[row][col]) {
				possibleSolutions[row][col][0] = toSolve[row][col];
				for (char i = 0; i < 9; i++) {
					if (toSolve[row][col] == toSolve[row][i] && i != col) {
						return SudokuResult::FAIL_NO_SOLUTION;
					}
					if (toSolve[row][col] == toSolve[i][col] && i != row) {
						return SudokuResult::FAIL_NO_SOLUTION;
					}
				}
				//eliminate by square
				char squareRow = row / 3;
				char squareCol = col / 3;
				for (char srow = 0; srow < 3; srow++) {
					for (char scol = 0; scol < 3; scol++) {
						char sval = toSolve[squareRow * 3 + srow][squareCol * 3 + scol];
						if (toSolve[row][col] == sval && !(row == squareRow * 3 + srow && col == squareCol * 3 + scol)) {
							return SudokuResult::FAIL_NO_SOLUTION;
						}
					}
				}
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
			return SudokuResult::SUCCESS;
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
			sudoku success{};
			for (char i = 1; i < 10; i++) {
				if (possibleSolutions[rowToGuess][colToGuess][i])
				{
					sudoku guess = result;
					sudoku guessResult{};
					guess[rowToGuess][colToGuess] = i;
					int aggregateDifficulty = difficulty;
					auto res = solveSudoku(guess, guessResult, aggregateDifficulty);
					if (SudokuResult::SUCCESS == res)
					{
						difficulty += aggregateDifficulty;
						validGuesses++;
						success = guessResult;
					}
					else if (SudokuResult::FAIL_INCOMPLETE == res)
						return res;

				}
			}
			if (validGuesses == 1) {
				result = success;
				return SudokuResult::SUCCESS;
			}
			else if (validGuesses > 1)
				return SudokuResult::FAIL_INCOMPLETE;
			return SudokuResult::FAIL_NO_SOLUTION;
		}
		prevTileLeftToSolve = tilesLeftToSolve;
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
					return SudokuResult::FAIL_NO_SOLUTION;
				}
			}
		}
	}
}

sudoku generate() {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(1, 9);
	std::uniform_int_distribution<> sdist(0, 8);
	sudoku generated{};
	sudoku solve{};
	int diff;
	bool workingStart = false;
	while (true) {
		for (char i = 0; i < 15; i++) {
			char row = sdist(gen);
			char col = sdist(gen);
			char guess = dist(gen);
			generated[row][col] = guess;
		}
		if (solveSudoku(generated, solve, diff) != SudokuResult::FAIL_NO_SOLUTION)
			break;
		generated = {};
	}
	std::cout << "start generated" << std::endl;
	while (true) {
		char row = sdist(gen);
		char col = sdist(gen);
		char guess = dist(gen);
		char prev = generated[row][col];
		if (prev)
			continue;
		generated[row][col] = guess;
		int difficulty = 0;
		switch (solveSudoku(generated, solve, diff)) {
		case SudokuResult::SUCCESS:
			std::cout << "Generated grade " << grade(difficulty) << std::endl;
			printSudoku(generated);
			return generated;
			break;
		case SudokuResult::FAIL_INCOMPLETE:
			continue;
		case SudokuResult::FAIL_NO_SOLUTION:
			generated[row][col] = prev;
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
					std::cout << "Solve? y/n or generate new? g or  quit: q"<<std::endl;
					std::getline(std::cin, select);
					if ("y" == select) {
						sudoku toSolve{};
						if (readSudoku(entry.path().string(), toSolve)) {
							sudoku solution{};
							int difficulty = 0;
							std::cout << "Starting Sudoku: " << std::endl;
							printSudoku(toSolve);
							switch (solveSudoku(toSolve, solution, difficulty)) {
							case SudokuResult::SUCCESS:
								std::cout << "Solved " << entry.path().filename() << " with the grade " << grade(difficulty) << std::endl;
								printSudoku(solution);
								break;
							case SudokuResult::FAIL_INCOMPLETE:
								std::cout << "The soduku " << entry.path().filename() << " has more than one solution." << std::endl;
								break;
							case SudokuResult::FAIL_NO_SOLUTION:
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