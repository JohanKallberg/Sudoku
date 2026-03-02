#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
namespace fs = std::filesystem;

typedef int sudoku[9][9];

bool readSudoku(const std::string& filename, sudoku& result) {
	std::ifstream file(filename);

	if (!file.is_open()) {
		std::cout << "Could not open: " << filename;
		return false;
	}

	std::string line;
	for (int row = 0; row < 9; row++){
		std::getline(file, line);
		std::cout << "row " << row<< ": ";
		for (int col = 0; col < 9; col++) {
			int val = line[col] - '0';
			result[row][col] = val <= 9 && val >= 1 ? val : 0;
		}
	}
	file.close();
	return true;
}

int main(int argc, char* argv[])
{
	const int SUDOKU_FILE_SIZE = 97;
	fs::path working_dir = fs::current_path();
	std::string select;
	std::cout << "In Working dir " << working_dir << std::endl;
	while (true) {
		try {
			// Iterate through directory
			int index = 0;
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