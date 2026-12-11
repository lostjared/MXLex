#include <MXLex/scanner.hpp>
#include <MXLex/token.hpp>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

#ifdef _WIN32
int wmain(int argc, wchar_t **argv) {
    auto &errors = std::wcerr;
#else
int main(int argc, char **argv) {
    auto &errors = std::cerr;
#endif
    if (argc != 2) {
        errors << "Requires one argument: filename\n" << argv[0] << " input.\n";
        return EXIT_FAILURE;
    }
    try {
        std::ifstream file(std::filesystem::path(argv[1]), std::ios::binary);
        if (!file.is_open()) {
            errors << "Error opening file: " << argv[1] << "\n";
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
