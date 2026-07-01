# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build & Test

```bash
# Configure (Linux/WSL2)
cmake -B build

# Build library + test
cmake --build build

# Run tests
./build/MatrixTest
```

The project uses C++17 (`CMAKE_CXX_STANDARD 17`). No external dependencies beyond the standard library.

## Architecture

**Single-class linear algebra library** — `Matrix` wraps a `std::vector<std::vector<double>>` (row-major). Everything lives in one header (`Matrix.h`) and one implementation file (`Matrix.cpp`).

### Data representation
- `data[i][j]` = row `i`, column `j`
- Access via `operator()(row, col)` with bounds checking
- Floating-point comparisons use `equalsZero(num)` — tolerance of `1e-10`

### Key internal methods (private)
- `swapRows`, `scaleRow`, `addScaledRow` — elementary row operations used by Gaussian elimination
- `getSolutionVector` — two overloads for extracting particular solution and basis vectors from RREF output during linear system solving

### Core algorithms
- **Gaussian elimination** — `echelonForm()` and `reducedEchelonForm()` are the foundation. `determinant()`, `rank()`, `inverse()`, and `solve()` all build on these.
- **`determinant()`** — converts to upper triangular via elimination, tracking sign flips, then multiplies the diagonal
- **`inverse()`** — augments with identity, computes RREF, extracts right half
- **`solve(b)`** — augments [A|b], computes RREF, then analyzes rank: returns empty matrix for no solution, single column for unique solution, or `[particular | basis vectors...]` for infinite solutions
- **`pow(n)`** — binary exponentiation; negative exponents use `inverse()` then `|n|` iterations

### Static factories
`Matrix::identity(n)`, `Matrix::zeros(r,c)`, `Matrix::ones(r,c)` — not constructors, so they can't throw from an initializer list but still signal invalid dimensions via exceptions.

### Test file (`test.cpp`)
Minimal interactive driver — reads two matrices from `stdin` (format: `rows cols` then values), prints solutions for homogeneous and non-homogeneous systems. Not a proper test suite; useful for manual verification with known inputs (several test cases are commented at the bottom).

### Platform note
The README references `MinGW Makefiles` generator. On WSL2/Linux, use the default Unix Makefiles generator (omit `-G`).
