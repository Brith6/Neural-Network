#include "Parser.hpp"
#include <sstream>
#include <iostream>

double Parser::getPieceValue(char piece) {
    // Simple integer mapping for now
    // White pieces: Positive
    // Black pieces: Negative
    // Values based on standard chess piece values (roughly)
    switch (piece) {
        case 'P': return 1.0;
        case 'N': return 3.0;
        case 'B': return 3.0;
        case 'R': return 5.0;
        case 'Q': return 9.0;
        case 'K': return 10.0; // King value is arbitrary but should be distinct
        case 'p': return -1.0;
        case 'n': return -3.0;
        case 'b': return -3.0;
        case 'r': return -5.0;
        case 'q': return -9.0;
        case 'k': return -10.0;
        default: return 0.0; // Empty square or unknown
    }
}

Matrix Parser::parseFEN(const std::string& fen) {
    Matrix board(1, 64, 0.0); // Flattened 8x8 board
    int row = 0;
    int col = 0;

    // FEN string example: rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
    // We only care about the first part (piece placement)
    
    for (char c : fen) {
        if (c == ' ') break; // End of piece placement section
        
        if (c == '/') {
            row++;
            col = 0;
        } else if (isdigit(c)) {
            // Number represents empty squares
            int emptySquares = c - '0';
            col += emptySquares;
        } else {
            // It's a piece
            if (row < 8 && col < 8) {
                board.at(0, row * 8 + col) = getPieceValue(c);
                col++;
            }
        }
    }
    
    return board;
}
