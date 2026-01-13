# ♟️ Console Chess Engine (C++)

A fully functional, command-line based Chess game developed in C++. This project supports multiple game modes, move validation for all chess pieces, and advanced features like Undo/Redo and a basic AI opponent.



[Image of a chess board layout]


## 🚀 Features

* **Game Modes**: 
    * 👤 **Player vs Player**: Local multiplayer on the same machine.
    * 🤖 **Player vs Computer**: Play against a randomized AI logic.
* **Complete Chess Rules**:
    * Validation for all pieces (Pawn, Rook, Knight, Bishop, Queen, King).
    * **Pawn Promotion**: Ability to promote pawns to higher-value pieces upon reaching the 8th rank.
    * **Check & Checkmate Detection**: Automatic detection of king safety and game-over conditions.
    * **Stalemate**: Detection of draw conditions.
* **Advanced Game Controls**:
    * ⏪ **Undo/Redo**: Mistake-friendly gameplay with move history.
    * 💾 **Save/Load**: Persist your game state to a file (`save.txt`) and resume later.
    * 💡 **Move Hints**: Visual highlighting of valid legal moves for a selected piece.
* **Visual Interface**: 
    * Color-coded board using Windows Console attributes.
    * Alternating square colors for better readability.

---

## 🛠️ Technical Details

* **Language**: C++
* **Platform**: Windows (Uses `windows.h` for console colors and screen clearing).
* **Architecture**:
    * The board is represented as an $8 \times 8$ character array.
    * White pieces are denoted by lowercase letters (`p`, `r`, `n`, `b`, `q`, `k`).
    * Black pieces are denoted by uppercase letters (`P`, `R`, `N`, `B`, `Q`, `K`).

---

## 🎮 How to Play

### Prerequisites
* A C++ compiler (e.g., MinGW, GCC, or Visual Studio).
* A Windows environment (required for `windows.h` and system calls).

### Setup
1.  Clone the repository:
    ```bash
    git clone [https://github.com/yourusername/chess-game.git](https://github.com/yourusername/chess-game.git)
    ```
2.  Ensure you have a `board.txt` file in the directory to initialize the starting position:
    ```text
    RNBKQBNR
    PPPPPPPP
    ........
    ........
    ........
    ........
    pppppppp
    rnbkqbnr
    ```
3.  Compile and run:
    ```bash
    g++ main.cpp -o chess_game
    ./chess_game
    ```

### Controls
- **Move Selection**: Enter coordinates in `Row Col` format (e.g., `7 1` to select a piece at Row 7, Column 1).
- **Menu**: Follow the on-screen Action Panel to Save, Undo, or Quit.

---

## 🧠 Logic Flow
The engine follows a standard validation loop:
1.  **Selection**: Ensure the piece belongs to the current player.
2.  **Move Validation**: Check piece-specific pathing and destination rules.
3.  **Check Simulation**: Temporarily execute the move to ensure it doesn't leave the player's own King in check.
4.  **Execution**: Update the board and save state to history.

---

## 📝 Future Improvements
- [ ] Implement En Passant and Castling.
- [ ] Integrate a Minimax algorithm for a smarter AI.
- [ ] Cross-platform support for Linux/macOS.

## 🤝 Credits
Developed by **Abdullah**. 

---