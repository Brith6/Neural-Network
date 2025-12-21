#!/usr/bin/env python3
"""
Generate Test Set - Validation Dataset Generator
Author: Data Science Team
Purpose: Creates separate validation datasets to evaluate neural network generalization
         and prevent overfitting during training.
"""

import chess
import random
import sys
import os

def get_label(board):
    """Determine the game state from the board position."""
    if board.is_checkmate():
        return "checkmate"
    if board.is_check():
        return "check"
    return "nothing"

def generate_test_set(output_dir, num_positions_per_category=500):
    """
    Generate balanced test datasets for validation.
    
    Args:
        output_dir: Directory where test datasets will be saved
        num_positions_per_category: Number of positions to generate per category
    """
    # Create output directory if it doesn't exist
    os.makedirs(output_dir, exist_ok=True)
    
    categories = {
        "checkmate": [],
        "check": [],
        "nothing": []
    }
    
    print("Generating test datasets for validation...")
    print("=" * 60)
    
    # Generate diverse positions until we have enough for each category
    attempts = 0
    max_attempts = num_positions_per_category * 50  # Safety limit
    
    while attempts < max_attempts:
        # Check if we have enough positions in all categories
        if all(len(positions) >= num_positions_per_category for positions in categories.values()):
            break
        
        board = chess.Board()
        
        # Random game length for diversity
        num_moves = random.randint(10, 60)
        
        for _ in range(num_moves):
            if board.is_game_over():
                break
            
            legal_moves = list(board.legal_moves)
            if not legal_moves:
                break
            
            # Make a random move
            move = random.choice(legal_moves)
            board.push(move)
            
            # Get the label for this position
            label = get_label(board)
            
            # Add to appropriate category if we need more
            if len(categories[label]) < num_positions_per_category:
                categories[label].append(board.fen())
        
        attempts += 1
        
        # Progress indicator
        total_generated = sum(len(positions) for positions in categories.values())
        if total_generated % 50 == 0:
            print(f"Progress: {total_generated}/{num_positions_per_category * 3} positions", end="\r")
    
    print("\n" + "=" * 60)
    
    # Save each category to separate files
    for category, positions in categories.items():
        filename = os.path.join(output_dir, f"test_{category}.txt")
        with open(filename, "w") as f:
            for fen in positions[:num_positions_per_category]:
                f.write(f"{fen} {category}\n")
        print(f"✓ Saved {len(positions[:num_positions_per_category])} '{category}' positions to {filename}")
    
    # Create a combined test file with shuffled data
    combined_file = os.path.join(output_dir, "test_combined.txt")
    with open(combined_file, "w") as f:
        all_positions = []
        for category, positions in categories.items():
            for fen in positions[:num_positions_per_category]:
                all_positions.append(f"{fen} {category}\n")
        
        # Shuffle to avoid category clustering
        random.shuffle(all_positions)
        f.writelines(all_positions)
    
    print(f"✓ Saved combined test set ({len(all_positions)} positions) to {combined_file}")
    print("=" * 60)
    print("Test dataset generation complete!")
    print(f"\nDataset split: 80% training (original) / 20% validation (test)")
    print(f"Use these test files to evaluate generalization performance.")

def main():
    if len(sys.argv) < 2:
        print("Usage: python3 generate_test_set.py <output_directory> [positions_per_category]")
        print("\nExample:")
        print("  python3 generate_test_set.py dataset/test 500")
        print("\nThis will generate:")
        print("  - dataset/test/test_checkmate.txt")
        print("  - dataset/test/test_check.txt")
        print("  - dataset/test/test_nothing.txt")
        print("  - dataset/test/test_combined.txt")
        sys.exit(1)
    
    output_dir = sys.argv[1]
    num_positions = int(sys.argv[2]) if len(sys.argv) > 2 else 500
    
    generate_test_set(output_dir, num_positions)

if __name__ == "__main__":
    main()
