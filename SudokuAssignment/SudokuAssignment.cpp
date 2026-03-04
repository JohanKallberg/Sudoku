#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
namespace fs = std::filesystem;

const char SUDOKU_FILE_SIZE = 97;
typedef char sudoku[9][9];
typedef char sudokuSpace[9][9][11];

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



bool solveSudoku(const sudoku& toSolve, sudoku& result)
{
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
		if (prevTileLeftToSolve == tilesLeftToSolve)
		{
			std::cout << "failed to solve! " << std::endl;
			return false;
		}
		else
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
					if (tilesLeftToSolve == 0) {
						std::cout << "SOLVED! " << std::endl;
						printPossible(possibleSolutions);
						return true;
					}
				}
			}
		}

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
						tilesLeftToSolve--;
						break;
					}
				}
			}
		}

		//guess and brute force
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
						sudoku toSolve;
						if (readSudoku(entry.path().string(), toSolve)) {
							sudoku solution;
							solveSudoku(toSolve, solution);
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