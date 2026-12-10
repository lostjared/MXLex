#include <MXLex/scanner.hpp>
#include <MXLex/token.hpp>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Requires one argument: filename\n" << argv[0] << " input.\n";
        return EXIT_FAILURE;
    }
    try {
        std::fstream file;
        file.open(argv[1], std::ios::in);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << argv[1] << "\n";
            return EXIT_FAILURE;
        }
        mx::Scanner scanner(file);
        for (const auto &token : scanner.lex()) {
		mx::TOKEN_TYPE token_type = token.get_type();
            if (token_type == mx::TOKEN_TYPE::TOKEN_NULL)
                break;
            if (token_type == mx::TOKEN_TYPE::TOKEN_ERROR) {
                std::cerr << token << "\n";
                return EXIT_FAILURE;
            }
            std::cout << "[" << token.get_line() << "] -> " << token << "\n";
        }
    } catch (const mx::ScannerError &e) {
        std::cerr << "Token Error Exception: " << e.what() << "\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
