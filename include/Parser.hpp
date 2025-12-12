#ifndef PARSER_HPP
#define PARSER_HPP

#include "Matrix.hpp"
#include <string>
#include <vector>

class Parser {
public:
    // Parses a single FEN string into a 1x64 Matrix (or 1x768 if we go one-hot later)
    static Matrix parseFEN(const std::string& fen);

    // Helper to map a character to a value
    static double getPieceValue(char piece);
};

#endif // PARSER_HPP
