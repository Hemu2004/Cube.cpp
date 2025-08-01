# Rubik's Cube Solver (A* Search Algorithm)

## 📌 Overview
This project implements a **Rubik's Cube solver** in C++ using the **A\*** search algorithm with a **heuristic function** based on sticker distances.  
The solver takes user-provided scramble moves, applies them to the cube, and computes the optimal sequence of moves to solve it.  

---

## ✨ Features
- Interactive **user input** for scramble moves.
- Solves cube using **A\*** with heuristic guidance.
- Displays:
  - ✅ **Solution move sequence**
  - ✅ **Number of moves taken**
  - ✅ **Execution time (ms)**
- Modular design with clear separation of:
  - Piece localization
  - Heuristic computation
  - Optimal move generation

---

## 🔧 How It Works
1. **State Representation**:
   - The cube is represented as a 6x9 array (`faces[6][9]`).
2. **Heuristic Function**:
   - Calculates the **Manhattan distance** of each sticker from its solved position.
3. **A* Search**:
   - Explores cube states by applying moves (U, R, F and their variants).
   - Selects states with the lowest `cost + heuristic`.
4. **Solution Extraction**:
   - Returns the sequence of moves leading to the solved state.

---

## 🚀 Usage
### 1️⃣ **Compile and Run**
```bash
g++ main.cpp -o rubiks_solver
./rubiks_solver
