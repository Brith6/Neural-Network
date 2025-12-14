import chess
import random
import sys

def get_label(board):
    if board.is_checkmate():
        return "Checkmate"
    if board.is_check():
        return "Check"
    return "Nothing"

def generate_dataset(filename, num_positions):
    with open(filename, "w") as f:
        count = 0
        while count < num_positions:
            board = chess.Board()
            # Play a random game roughly 50 moves long
            for _ in range(random.randint(5, 50)):
                if board.is_game_over():
                    break
                legal_moves = list(board.legal_moves)
                if not legal_moves:
                    break
                move = random.choice(legal_moves)
                board.push(move)
                
                # We want a balanced dataset.
                # "Nothing" is very common, "Checkmate" is rare.
                label = get_label(board)
                
                # Write to file (FEN + Label)
                # Only write "Nothing" sometimes to avoid having 99% "Nothing" data
                if label != "Nothing" or random.random() < 0.1:
                    # Remove the move counters from FEN for easier parsing (keep only board state + turn)
                    # Example FEN: rnbqkbnr/... w KQkq - 0 1
                    # We usually only need the first part for the network input, 
                    # but your parser handles the full string, which is fine.
                    f.write(f"{board.fen()} {label}\n")
                    count += 1
                    if count >= num_positions:
                        break
            
            if count % 100 == 0:
                print(f"Generated {count}/{num_positions} positions...", end="\r")

    print(f"\nDone! Dataset saved to {filename}")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python3 generate_dataset.py <filename> <amount>")
        sys.exit(1)
    
    generate_dataset(sys.argv[1], int(sys.argv[2]))