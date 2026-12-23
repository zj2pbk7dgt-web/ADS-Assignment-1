# Assignment 1 · Recursion

Build with GCC or Clang using C++17.

```sh
g++ -std=c++17 -Wall -Wextra Recursion.cpp -o recursion
./recursion
```

Choose a task, press Enter and provide the input below. Restart for each case.

| Task | Input example | Expected result |
| --- | --- | --- |
| 1. Digit sum | `24 2` | 2 |
| 2. Maximum | `6 3 -7 12 5 12 0` | 12 |
| 3. Modular power | `3 24 1000` | 481, with 25 and 6 calls |
| 4. Generalized Fibonacci | `2 5 20` | 42187, with 21891 calls |
| 5. Hand trace | No additional input | Reminder only. Trace mystery on paper. |
| 6. Hanoi | `4` | 15 moves, 31 calls |
| 7. Permutations | `abc` on a separate line | 6 outputs, 41 calls across both functions |

Counters include the initial call and base cases. Task 7 prints each distinct permutation once. Inputs are signed 64-bit integers except the task selector and the ASCII string. The modulus is positive and at most 2147483647. The linear power function is skipped beyond 10000, and the program limits the sequence index to 40, disk count to 20 and string length to 10.
