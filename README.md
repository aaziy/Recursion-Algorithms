# Recursion Algorithms - Complete Implementation

## Overview

This project implements **20 comprehensive recursion algorithms** demonstrating fundamental recursive techniques from basic recursion to advanced algorithms like backtracking, divide-and-conquer, and tree traversal.

Recursion is a powerful programming technique where a function calls itself to solve smaller instances of the same problem. This project covers:
- **Basic Recursion:** Countdown, factorial, power
- **Dynamic Programming:** Fibonacci with memoization
- **Divide and Conquer:** Merge sort, quick sort, binary search
- **Backtracking:** N-Queens problem
- **Tree Algorithms:** Inorder, preorder, postorder traversal
- **Advanced Techniques:** Permutations, subsets, GCD

---

## Quick Start

### Compilation (macOS/Linux)
```bash
g++ -std=c++11 -o recursion Source.cpp
./recursion
```

### Compilation (Windows with MinGW)
```bash
g++ -std=c++11 -o recursion.exe Source.cpp
recursion.exe
```

### Expected Output
The program demonstrates all 20 recursion algorithms with examples and complexity details.

---

## Project Structure

```
Recursion_Clean/
├── Source.cpp          # Complete implementation (600+ lines)
├── README.md           # This file
└── .gitignore         # Git configuration for C++
```

---

## What is Recursion?

### Definition
**Recursion** is a programming technique where a function calls itself directly or indirectly to solve a problem. Every recursive solution must have:

1. **Base Case:** Condition that stops recursion
2. **Recursive Case:** Function calls itself with simpler input
3. **Progress:** Each call moves closer to base case

### Visual Representation

```
factorial(5)
  |
  +-- 5 * factorial(4)
       |
       +-- 4 * factorial(3)
            |
            +-- 3 * factorial(2)
                 |
                 +-- 2 * factorial(1)
                      |
                      +-- 1 (BASE CASE)

Result: 5! = 120
```

---

## Call Stack

Recursion uses the **call stack** to manage function calls:

```
Stack grows upward
┌─────────────────┐
│ factorial(1)    │ ← Base case reached, returns 1
├─────────────────┤
│ factorial(2)    │ ← Waiting for factorial(1)
├─────────────────┤
│ factorial(3)    │ ← Waiting for factorial(2)
├─────────────────┤
│ factorial(4)    │ ← Waiting for factorial(3)
├─────────────────┤
│ factorial(5)    │ ← Initial call
├─────────────────┤
│ main()          │ ← Entry point
└─────────────────┘
```

---

## 20 Recursion Algorithms

### 1. Countdown - Basic Recursion
**Complexity:** O(n) Time, O(n) Space

```cpp
void countdown(int n) {
    if (n == 0)          // Base case
        return;
    cout << n << " ";
    countdown(n - 1);    // Recursive case
}

countdown(5);  // Output: 5 4 3 2 1
```

**Pattern:** Simple numeric countdown demonstrating basic recursion structure.

---

### 2. Factorial - O(n) Time, O(n) Space
**Definition:** n! = n × (n-1) × (n-2) × ... × 1

```cpp
int factorial(int n) {
    if (n <= 1)              // Base case
        return 1;
    return n * factorial(n - 1);  // Recursive case
}

factorial(5) = 5! = 120
```

**How it works:**
```
factorial(5)
= 5 * factorial(4)
= 5 * (4 * factorial(3))
= 5 * 4 * (3 * factorial(2))
= 5 * 4 * 3 * (2 * factorial(1))
= 5 * 4 * 3 * 2 * 1
= 120
```

**Key Points:**
- Base case: n ≤ 1 returns 1
- Recursive case: n × factorial(n-1)
- Each call reduces n by 1 until base case
- O(n) space due to call stack depth

---

### 3. Fibonacci - Naive Recursion - O(2^n) Time
**Definition:** fib(n) = fib(n-1) + fib(n-2)

```cpp
int fibonacci(int n) {
    if (n <= 1)
        return n;  // Base case: fib(0)=0, fib(1)=1
    return fibonacci(n - 1) + fibonacci(n - 2);
}

fibonacci(6) = 8
```

**Problem:** Exponential time complexity!

```
fibonacci(5) calls fibonacci(4) and fibonacci(3)
fibonacci(4) calls fibonacci(3) and fibonacci(2)
fibonacci(3) calls fibonacci(2) and fibonacci(1)
...
MANY REDUNDANT CALCULATIONS!

Time to compute fib(40): ~10+ seconds (very slow)
```

**Call tree for fib(5):**
```
                 fib(5)
               /        \
            fib(4)       fib(3)
           /      \      /     \
        fib(3)   fib(2) fib(2) fib(1)
       /    \    /  \    / \
    fib(2) fib(1) fib(1) fib(0) ...
```

---

### 4. Fibonacci with Memoization - O(n) Time, O(n) Space
**Optimization:** Cache results to avoid recomputation

```cpp
int fibMemo[50] = {0};

int fibonacciMemo(int n) {
    if (n <= 1)
        return n;
    
    if (fibMemo[n] != 0)
        return fibMemo[n];  // Return cached result
    
    fibMemo[n] = fibonacciMemo(n - 1) + fibonacciMemo(n - 2);
    return fibMemo[n];
}

fibonacciMemo(40) computed instantly!
```

**Comparison:**
- Naive: fib(40) takes 10+ seconds
- Memoized: fib(40) takes microseconds
- **Speedup: 1,000,000x faster!**

**Key Insight:** Trade space (O(n)) for time (O(n) vs O(2^n))

---

### 5. Power Function - O(n) Time, O(n) Space

```cpp
int power(int base, int exponent) {
    if (exponent == 0)
        return 1;  // Base case: anything^0 = 1
    return base * power(base, exponent - 1);
}

power(2, 5) = 32
power(3, 4) = 81
```

**How it works:**
```
power(2, 5)
= 2 * power(2, 4)
= 2 * 2 * power(2, 3)
= 2 * 2 * 2 * power(2, 2)
= 2 * 2 * 2 * 2 * power(2, 1)
= 2 * 2 * 2 * 2 * 2 * power(2, 0)
= 2 * 2 * 2 * 2 * 2 * 1
= 32
```

---

### 6. Power Function - Optimized - O(log n) Time
**Optimization:** Divide and conquer approach

```cpp
int powerOptimized(int base, int exponent) {
    if (exponent == 0)
        return 1;
    
    int halfPower = powerOptimized(base, exponent / 2);
    
    if (exponent % 2 == 0)
        return halfPower * halfPower;
    else
        return base * halfPower * halfPower;
}

powerOptimized(2, 10) = 1024 (O(log 10) ≈ 4 operations instead of 10)
```

**Why O(log n)?**
```
power(2, 16)
= power(2, 8) * power(2, 8)      (divide by 2)
= [power(2, 4) * power(2, 4)] * [power(2, 4) * power(2, 4)]  (divide by 2)
= ... (divide by 2)

Number of divisions = log₂(16) = 4 ✓
```

**Speedup:** Much faster for large exponents (e.g., 2^1000)

---

### 7. Sum of Array - O(n) Time, O(n) Space

```cpp
int sumArray(int arr[], int n) {
    if (n <= 0)
        return 0;  // Base case: empty array
    return arr[n - 1] + sumArray(arr, n - 1);
}

arr = {1, 2, 3, 4, 5}
sumArray(arr, 5) = 15
```

**How it works:**
```
sumArray({1,2,3,4,5}, 5)
= 5 + sumArray({1,2,3,4,5}, 4)
= 5 + 4 + sumArray({1,2,3,4,5}, 3)
= 5 + 4 + 3 + sumArray({1,2,3,4,5}, 2)
= 5 + 4 + 3 + 2 + sumArray({1,2,3,4,5}, 1)
= 5 + 4 + 3 + 2 + 1 + sumArray({1,2,3,4,5}, 0)
= 5 + 4 + 3 + 2 + 1 + 0
= 15
```

---

### 8. Linear Search - O(n) Time, O(n) Space

```cpp
int linearSearch(int arr[], int n, int target, int index = 0) {
    if (index == n)
        return -1;  // Not found
    if (arr[index] == target)
        return index;  // Found
    return linearSearch(arr, n, target, index + 1);
}

arr = {10, 20, 30, 40, 50}
linearSearch(arr, 5, 30) = 2
```

---

### 9. Binary Search - O(log n) Time, O(log n) Space

```cpp
int binarySearchRec(int arr[], int left, int right, int target) {
    if (left > right)
        return -1;  // Not found
    
    int mid = left + (right - left) / 2;
    
    if (arr[mid] == target)
        return mid;  // Found
    
    if (arr[mid] < target)
        return binarySearchRec(arr, mid + 1, right, target);
    
    return binarySearchRec(arr, left, mid - 1, target);
}

arr = {1, 3, 5, 7, 9, 11, 13, 15}
binarySearchRec(arr, 0, 7, 9) = 4
```

**Speed:** Binary search 1,000,000 elements in ~20 comparisons vs linear's 500,000 average!

---

### 10. Palindrome Check - O(n) Time, O(n) Space

```cpp
bool isPalindrome(string s, int left = 0, int right = -1) {
    if (right == -1)
        right = s.length() - 1;
    
    if (left >= right)
        return true;  // Fully checked
    
    if (s[left] != s[right])
        return false;  // Not palindrome
    
    return isPalindrome(s, left + 1, right - 1);
}

isPalindrome("racecar") = true
isPalindrome("hello") = false
```

---

### 11. String Reversal - O(n) Time, O(n) Space

```cpp
string reverseString(string s, int index = 0) {
    if (index == s.length())
        return "";  // Base case
    return reverseString(s, index + 1) + s[index];
}

reverseString("hello") = "olleh"
```

---

### 12. Find Maximum in Array - O(n) Time, O(n) Space

```cpp
int findMax(int arr[], int n) {
    if (n == 1)
        return arr[0];  // Single element
    
    int maxOfRest = findMax(arr, n - 1);
    return max(arr[n - 1], maxOfRest);
}

arr = {5, 2, 8, 1, 9, 3}
findMax(arr, 6) = 9
```

---

### 13. Combinations C(n,r) - Pascal's Triangle
**Formula:** C(n,r) = C(n-1,r-1) + C(n-1,r)

```cpp
int combination(int n, int r) {
    if (r == 0 || r == n)
        return 1;  // Base case
    return combination(n - 1, r - 1) + combination(n - 1, r);
}

C(5, 2) = 10  (ways to choose 2 items from 5)
C(6, 3) = 20
```

---

### 14. Generate All Subsets (Power Set) - O(2^n)
**Problem:** Find all subsets of a set

```cpp
void generateSubsets(vector<int>& arr, int index, vector<int>& current, vector<vector<int>>& result) {
    if (index == arr.size()) {
        result.push_back(current);
        return;
    }
    
    // Include current element
    current.push_back(arr[index]);
    generateSubsets(arr, index + 1, current, result);
    
    // Exclude current element
    current.pop_back();
    generateSubsets(arr, index + 1, current, result);
}

Input: {1, 2, 3}
Output: {}, {1}, {2}, {3}, {1,2}, {1,3}, {2,3}, {1,2,3}
Total: 2³ = 8 subsets
```

**Decision Tree:**
```
                    Include?
                   /        \
                 Yes         No
                /             \
              Include 2?     Include 2?
             /       \       /       \
           Yes      No    Yes       No
          ...      ...   ...        ...
```

---

### 15. Permutations - O(n × n!)
**Problem:** Generate all arrangements of elements

```cpp
void generatePermutations(string s, int left, int right, vector<string>& result) {
    if (left == right) {
        result.push_back(s);
        return;
    }
    
    for (int i = left; i <= right; i++) {
        swap(s[left], s[i]);
        generatePermutations(s, left + 1, right, result);
        swap(s[left], s[i]);  // Backtrack
    }
}

Input: "ABC"
Output: ABC, ACB, BAC, BCA, CAB, CBA
Total: 3! = 6 permutations
```

---

### 16. N-Queens Problem - Backtracking
**Problem:** Place n queens on n×n chessboard safely

```cpp
bool isSafe(vector<int>& board, int row, int col) {
    for (int i = 0; i < row; i++) {
        int prevCol = board[i];
        if (prevCol == col || abs(i - row) == abs(prevCol - col))
            return false;
    }
    return true;
}

int solveNQueens(vector<int>& board, int row, int n) {
    if (row == n)
        return 1;  // Valid configuration
    
    int count = 0;
    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col)) {
            board[row] = col;
            count += solveNQueens(board, row + 1, n);
            board[row] = -1;  // Backtrack
        }
    }
    return count;
}

4 Queens: 2 solutions
8 Queens: 92 solutions
```

**Backtracking Strategy:**
```
Try place queen at each position
  ├─ Place Q at (0,0) → Try row 1 → ...
  │                       ├─ Place Q at (1,2) → Try row 2 → ... ✓ Solution found!
  │                       ├─ Place Q at (1,3) → Try row 2 → ... ✗ No solution
  │                       └─ Backtrack
  ├─ Place Q at (0,1) → Try row 1 → ... ✗ No solution
  │                       └─ Backtrack
  ├─ Place Q at (0,2) → Try row 1 → ... ✗ No solution
  └─ ...
```

---

### 17. GCD (Greatest Common Divisor) - O(log min(a,b))
**Algorithm:** Euclidean Algorithm

```cpp
int gcd(int a, int b) {
    if (b == 0)
        return a;  // Base case
    return gcd(b, a % b);  // Euclid's algorithm
}

gcd(48, 18) = 6
gcd(100, 50) = 50

How it works:
gcd(48, 18)
= gcd(18, 48 % 18) = gcd(18, 12)
= gcd(12, 18 % 12) = gcd(12, 6)
= gcd(6, 12 % 6) = gcd(6, 0)
= 6  ✓
```

**Why fast?** Numbers shrink rapidly with modulo operation.

---

### 18. Tree Traversals - O(n) Time

**Inorder (Left-Root-Right):** Left subtree → Root → Right subtree
```
Tree:     1
         / \
        2   3
       / \
      4  5

Inorder: 4 2 5 1 3
```

**Preorder (Root-Left-Right):** Root → Left subtree → Right subtree
```
Preorder: 1 2 4 5 3
```

**Postorder (Left-Right-Root):** Left subtree → Right subtree → Root
```
Postorder: 4 5 2 3 1
```

```cpp
void inorderTraversal(Node* root) {
    if (root == nullptr) return;
    inorderTraversal(root->left);
    cout << root->data << " ";
    inorderTraversal(root->right);
}
```

---

### 19. Merge Sort - O(n log n) Time, O(n) Space
**Divide and Conquer Algorithm**

```cpp
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);        // Sort left half
        mergeSort(arr, mid + 1, right);   // Sort right half
        merge(arr, left, mid, right);     // Merge sorted halves
    }
}

Input:  [64, 34, 25, 12, 22, 11, 90]
Output: [11, 12, 22, 25, 34, 64, 90]
```

**How it works:**
```
[64, 34, 25, 12, 22, 11, 90]
    ↓ Split
[64, 34, 25] [12, 22, 11, 90]
    ↓ Split
[64] [34, 25] [12, 22] [11, 90]
    ↓ Split
[64] [34] [25] [12] [22] [11] [90]
    ↓ Merge
[34, 64] [25] [12, 22] [11, 90]
    ↓ Merge
[25, 34, 64] [11, 12, 22, 90]
    ↓ Merge
[11, 12, 22, 25, 34, 64, 90]  ✓
```

**Guarantees:** Always O(n log n), stable sort, but needs O(n) extra space.

---

### 20. Quick Sort - O(n log n) Average, O(n²) Worst
**Divide and Conquer with In-Place Partitioning**

```cpp
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);    // Sort left
        quickSort(arr, pi + 1, high);   // Sort right
    }
}

Input:  [64, 34, 25, 12, 22, 11, 90]
Output: [11, 12, 22, 25, 34, 64, 90]
```

**Partitioning:**
```
Pivot = 90 (last element)
[64, 34, 25, 12, 22, 11, 90]

Elements < 90: [64, 34, 25, 12, 22, 11]
Pivot: 90

Result: [64, 34, 25, 12, 22, 11] | 90
```

**Advantages:**
- O(1) extra space (in-place)
- V fast average case O(n log n)
- Cache-friendly

**Disadvantages:**
- O(n²) worst case (bad pivot)
- Not stable sort

---

## Recursion vs. Iteration

| Aspect | Recursion | Iteration |
|--------|-----------|-----------|
| Readability | Often clearer for tree/graph | More verbose for trees |
| Space | O(depth) call stack | O(1) usually |
| Speed | Function call overhead | Faster raw execution |
| Risk | Stack overflow for deep calls | No stack risk |
| Natural Fit | Trees, graphs, backtracking | Simple loops |

**Rule of Thumb:**
- Use recursion for: Trees, graphs, backtracking, divide & conquer
- Use iteration for: Simple counting, array processing where depth unknown

---

## Common Pitfalls

### 1. Missing Base Case
```cpp
// ❌ WRONG - Infinite recursion!
int bad(int n) {
    return n * bad(n - 1);
}

// ✓ CORRECT
int good(int n) {
    if (n <= 1) return 1;  // Base case!
    return n * good(n - 1);
}
```

### 2. Stack Overflow
```cpp
// ❌ DANGER - Deep recursion
fibonacci(1000)  // Call stack too deep!

// ✓ SAFER - Use iteration or memoization
```

### 3. Inefficient Recursion
```cpp
// ❌ SLOW - O(2^n)
fibonacci(40)  // Takes 10+ seconds

// ✓ FAST - O(n) with memoization
fibonacciMemo(40)  // Instant
```

---

## Interview Questions

### Q1: Implement factorial
```cpp
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}
```

### Q2: Check if array is sorted
```cpp
bool isSorted(int arr[], int n, int i = 0) {
    if (i == n - 1) return true;
    if (arr[i] > arr[i + 1]) return false;
    return isSorted(arr, n, i + 1);
}
```

### Q3: Print array in reverse (recursively)
```cpp
void printReverse(int arr[], int n) {
    if (n == 0) return;
    cout << arr[n - 1] << " ";
    printReverse(arr, n - 1);
}
```

### Q4: Find position of element
```cpp
int findPosition(int arr[], int n, int target, int i = 0) {
    if (i == n) return -1;
    if (arr[i] == target) return i;
    return findPosition(arr, n, target, i + 1);
}
```

### Q5: Count occurrences recursively
```cpp
int countOccurrences(int arr[], int n, int target, int i = 0) {
    if (i == n) return 0;
    return (arr[i] == target ? 1 : 0) + countOccurrences(arr, n, target, i + 1);
}
```

---

## Complexity Analysis Summary

| Algorithm | Time | Space | Notes |
|-----------|------|-------|-------|
| Countdown | O(n) | O(n) | Basic recursion |
| Factorial | O(n) | O(n) | Linear recursion |
| Fibonacci (naive) | O(2^n) | O(n) | Exponential! |
| Fibonacci (memo) | O(n) | O(n) | Dynamic programming |
| Power | O(n) | O(n) | Linear |
| Power (optimized) | O(log n) | O(log n) | Divide & conquer |
| Sum Array | O(n) | O(n) | Linear |
| Linear Search | O(n) | O(n) | Worst case |
| Binary Search | O(log n) | O(log n) | Divide & conquer |
| Palindrome | O(n) | O(n) | String |
| Reverse String | O(n) | O(n) | String |
| Find Max | O(n) | O(n) | Simple |
| Combination | O(n,r) | O(min(n,r)) | Pascal's triangle |
| Subsets | O(2^n) | O(2^n) | Power set |
| Permutations | O(n!) | O(n!) | All arrangements |
| N-Queens | O(n!) worst | O(n) | Backtracking |
| GCD | O(log min(a,b)) | O(log min(a,b)) | Euclidean |
| Tree Traversal | O(n) | O(h) h=height | DFS |
| Merge Sort | O(n log n) | O(n) | Guaranteed |
| Quick Sort | O(n log n) avg | O(log n) | In-place |

---

## Real-World Applications

### 1. File System Navigation
```
Traverse directory tree recursively to find files
```

### 2. HTML/XML Parsing
```
Parse nested tags recursively
```

### 3. Expression Evaluation
```
Parse mathematical expressions with recursion
```

### 4. Compiler Design
```
Parse code syntax trees recursively
```

### 5. Game AI
```
Minimax algorithm for game trees (recursion with pruning)
```

### 6. Mathematics
```
Calculating Fibonacci, factorial, GCD
```

### 7. Searching
```
Binary search, DFS in graphs, tree searches
```

### 8. Backtracking
```
N-Queens, Sudoku solver, maze solving
```

---

## Compilation & Execution

### On macOS/Linux
```bash
g++ -std=c++11 -o recursion Source.cpp
./recursion
```

### On Windows
```bash
g++ -std=c++11 -o recursion.exe Source.cpp
recursion.exe
```

### With Debug Info
```bash
g++ -g -std=c++11 -o recursion Source.cpp
gdb ./recursion
```

---

## Performance Tips

### 1. Use Tail Recursion
```cpp
// Not tail recursive
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);  // Multiplication after call
}

// Tail recursive (compiler can optimize)
int factorialTail(int n, int acc = 1) {
    if (n <= 1) return acc;
    return factorialTail(n - 1, n * acc);  // Nothing after call
}
```

### 2. Memoization
```cpp
// Store results to avoid recomputation
unordered_map<int, long long> cache;

long long fib(int n) {
    if (n <= 1) return n;
    if (cache.find(n) != cache.end())
        return cache[n];
    cache[n] = fib(n - 1) + fib(n - 2);
    return cache[n];
}
```

### 3. Monitor Call Stack
```cpp
// Don't go too deep!
// Default stack limits recursion depth to ~10,000
```

---

## Learning Path

**Phase 1: Understanding (Days 1-2)**
- Understand base case and recursive case
- Trace through simple recursion
- Study call stack

**Phase 2: Implementation (Days 3-4)**
- Implement basic recursion (factorial, countdown)
- Implement search algorithms (linear, binary)
- Practice with arrays and strings

**Phase 3: Advanced (Days 5-7)**
- Learn divide & conquer (merge sort, quick sort)
- Study tree traversals
- Practice backtracking (N-Queens)

**Phase 4: Optimization (Days 8-10)**
- Learn memoization
- Study dynamic programming
- Understand tail recursion

---

## Key Takeaways

1. **Base Case is Critical:** Without it, infinite recursion!
2. **Call Stack Matters:** Deep recursion → stack overflow
3. **Memoization Transforms:** O(2^n) → O(n) (huge speedup!)
4. **Divide & Conquer:** Powerful for sorting and searching
5. **Backtracking:** Essential for combinatorial problems
6. **Trees are Made for Recursion:** Natural fit for recursive traversal
7. **Trade-offs Exist:** Sometimes iteration faster, but recursion cleaner

---

## Future Enhancements

1. **Advanced Sorting**
   - Heap sort
   - Counting sort
   - Radix sort

2. **Dynamic Programming**
   - Longest common subsequence
   - Knapsack problem
   - Coin change

3. **Graph Algorithms**
   - DFS/BFS
   - Topological sort
   - Shortest path

4. **Advanced Backtracking**
   - Sudoku solver
   - Maze solver
   - Knight's tour

5. **Tail Call Optimization**
   - Accumulator patterns
   - Converting recursion to iteration

---

## Author

**Muhammad Aziq Rauf**
- GitHub: [@aaziq](https://github.com/aaziq)
- Email: muhammadaaziq179@gmail.com
- University: FAST-NUCES

---

## License

This project is open source and available for educational and professional use.

---

## References

1. "Introduction to Algorithms" - Cormen, Leiserson, Rivest, Stein
2. "Algorithms" - Sedgewick & Wayne
3. "Competitive Programming" - Halim & Halim
4. GeeksforGeeks Recursion Tutorial
5. LeetCode Recursion Problems

---

*Last Updated: March 5, 2026*
*Version: 1.0.0*
