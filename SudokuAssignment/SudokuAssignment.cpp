#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

typedef int sudoku[9][9];

bool readSudoku(const std::string& filename,sudoku &result) {
    std::ifstream file(filename);
  
    if (!file.is_open()) {
        std::cout << "could not open: "<< filename;
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::cout << "line: \n";
        std::cout << line;
    }

    file.close();
    return true;
}

int main(int argc, char* argv[])
{
    std::string path;
    while (true) {
        std::cout << "Enter file path:";
        std::getline(std::cin, path);
        if (path.empty()) {
            break;
        }
        sudoku toSolve;
        readSudoku(path, toSolve);
    }
}