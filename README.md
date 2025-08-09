# Catalog Placements Assignment Solution

This repository contains a C solution for the Catalog Placements Assignment. The program reads polynomial roots from JSON files, decodes the y values, and finds the secret c using Lagrange interpolation.

## Files
- `main.c` - Main C source code
- `cJSON.c`, `cJSON.h` - cJSON library for JSON parsing
- `testcase1.json`, `testcase2.json` - Provided test cases

## How to Build and Run

1. **Clone or download this repository.**
2. **Make sure you have GCC installed.**
3. **Compile:**
   ```sh
   gcc main.c cJSON.c -o solver -lm -std=c99
   ```
4. **Run:**
   ```sh
   ./solver
   # or on Windows
   .\solver.exe
   ```

## Sample Output
```
--- Catalog Placements Assignment Solution (in C) ---
Secret (c) for testcase1.json: 3
Secret (c) for testcase2.json: 79836264049858
```

## Notes
- The code works for arbitrary x values as keys in the JSON.
- Make sure all files are in the same directory.
- Uses the [cJSON library](https://github.com/DaveGamble/cJSON) (MIT License).
