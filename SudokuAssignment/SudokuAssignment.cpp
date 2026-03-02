#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
namespace fs = std::filesystem;

const char SUDOKU_FILE_SIZE = 97;
typedef char sudoku[9][9];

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
			char val = buffer[row*10+col] - '0';
			result[row][col] = val <= 9 && val >= 1 ? val : 0;
		}
	}
	return true;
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
					if (select == "y")
					{
						sudoku toSolve;
						readSudoku(entry.path().string(), toSolve);
					}
					else if (select == "n")
					{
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