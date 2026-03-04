#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

// ============================================================================
// 1. BASIC RECURSION - COUNTDOWN
// ============================================================================
void countdown(int n)
{
    if (n == 0)  // Base case
    {
        cout << "Blastoff!\n";
        return;
    }
    cout << n << " ";
    countdown(n - 1);  // Recursive call
}

// ============================================================================
// 2. FACTORIAL - O(n) Time, O(n) Space (call stack)
// ============================================================================
int factorial(int n)
{
    if (n <= 1)
        return 1;  // Base case
    return n * factorial(n - 1);  // Recursive case
}

// ============================================================================
// 3. FIBONACCI - O(2^n) Time (exponential), O(n) Space
// ============================================================================
int fibonacci(int n)
{
    if (n <= 1)
        return n;  // Base case: fib(0)=0, fib(1)=1
    return fibonacci(n - 1) + fibonacci(n - 2);  // Recursive case
}

// ============================================================================
// 4. FIBONACCI WITH MEMOIZATION - O(n) Time, O(n) Space
// ============================================================================
int fibMemo[50] = {0};

int fibonacciMemo(int n)
{
    if (n <= 1)
        return n;
    
    if (fibMemo[n] != 0)
        return fibMemo[n];  // Return cached result
    
    fibMemo[n] = fibonacciMemo(n - 1) + fibonacciMemo(n - 2);
    return fibMemo[n];
}

// ============================================================================
// 5. POWER FUNCTION - O(n) Time, O(n) Space
// ============================================================================
int power(int base, int exponent)
{
    if (exponent == 0)
        return 1;  // Base case: anything^0 = 1
    return base * power(base, exponent - 1);
}

// ============================================================================
// 6. POWER WITH OPTIMIZATION - O(log n) Time, O(log n) Space
// ============================================================================
int powerOptimized(int base, int exponent)
{
    if (exponent == 0)
        return 1;
    
    int halfPower = powerOptimized(base, exponent / 2);
    
    if (exponent % 2 == 0)
        return halfPower * halfPower;
    else
        return base * halfPower * halfPower;
}

// ============================================================================
// 7. SUM OF ARRAY - O(n) Time, O(n) Space
// ============================================================================
int sumArray(int arr[], int n)
{
    if (n <= 0)
        return 0;  // Base case: empty array
    return arr[n - 1] + sumArray(arr, n - 1);  // Last element + sum of rest
}

// ============================================================================
// 8. LINEAR SEARCH - O(n) Time, O(n) Space
// ============================================================================
int linearSearch(int arr[], int n, int target, int index = 0)
{
    if (index == n)
        return -1;  // Base case: not found
    
    if (arr[index] == target)
        return index;  // Base case: found
    
    return linearSearch(arr, n, target, index + 1);  // Search rest
}

// ============================================================================
// 9. BINARY SEARCH (ON SORTED ARRAY) - O(log n) Time, O(log n) Space
// ============================================================================
int binarySearchRec(int arr[], int left, int right, int target)
{
    if (left > right)
        return -1;  // Base case: not found
    
    int mid = left + (right - left) / 2;
    
    if (arr[mid] == target)
        return mid;  // Base case: found
    
    if (arr[mid] < target)
        return binarySearchRec(arr, mid + 1, right, target);  // Search right
    
    return binarySearchRec(arr, left, mid - 1, target);  // Search left
}

// ============================================================================
// 10. PALINDROME CHECK - O(n) Time, O(n) Space
// ============================================================================
bool isPalindrome(string s, int left = 0, int right = -1)
{
    if (right == -1)
        right = s.length() - 1;
    
    if (left >= right)
        return true;  // Base case: fully checked
    
    if (s[left] != s[right])
        return false;  // Not palindrome
    
    return isPalindrome(s, left + 1, right - 1);  // Check rest
}

// ============================================================================
// 11. STRING REVERSAL - O(n) Time, O(n) Space
// ============================================================================
string reverseString(string s, int index = 0)
{
    if (index == s.length())
        return "";  // Base case: end of string
    
    return reverseString(s, index + 1) + s[index];  // Reverse rest + current char
}

// ============================================================================
// 12. FIND MAX IN ARRAY - O(n) Time, O(n) Space
// ============================================================================
int findMax(int arr[], int n)
{
    if (n == 1)
        return arr[0];  // Base case: single element
    
    int maxOfRest = findMax(arr, n - 1);
    return max(arr[n - 1], maxOfRest);  // Compare last with max of rest
}

// ============================================================================
// 13. COMBINATION C(n,r) - Pascal's Triangle
// ============================================================================
int combination(int n, int r)
{
    if (r == 0 || r == n)
        return 1;  // Base case: C(n,0) = C(n,n) = 1
    
    return combination(n - 1, r - 1) + combination(n - 1, r);
}

// ============================================================================
// 14. GENERATE ALL SUBSETS (POWER SET) - O(n*2^n) Space
// ============================================================================
void generateSubsets(vector<int>& arr, int index, vector<int>& current, vector<vector<int>>& result)
{
    if (index == arr.size())
    {
        result.push_back(current);  // Add current subset
        return;
    }
    
    // Include current element
    current.push_back(arr[index]);
    generateSubsets(arr, index + 1, current, result);
    
    // Exclude current element
    current.pop_back();
    generateSubsets(arr, index + 1, current, result);
}

// ============================================================================
// 15. PERMUTATIONS - O(n*n!) Space
// ============================================================================
void generatePermutations(string s, int left, int right, vector<string>& result)
{
    if (left == right)
    {
        result.push_back(s);
        return;
    }
    
    for (int i = left; i <= right; i++)
    {
        swap(s[left], s[i]);
        generatePermutations(s, left + 1, right, result);
        swap(s[left], s[i]);  // Backtrack
    }
}

// ============================================================================
// 16. N-QUEENS PROBLEM - Backtracking
// ============================================================================
bool isSafe(vector<int>& board, int row, int col)
{
    for (int i = 0; i < row; i++)
    {
        int prevCol = board[i];
        // Check column and diagonals
        if (prevCol == col || abs(i - row) == abs(prevCol - col))
            return false;
    }
    return true;
}

int solveNQueens(vector<int>& board, int row, int n)
{
    if (row == n)
        return 1;  // Found valid configuration
    
    int count = 0;
    for (int col = 0; col < n; col++)
    {
        if (isSafe(board, row, col))
        {
            board[row] = col;
            count += solveNQueens(board, row + 1, n);
            board[row] = -1;  // Backtrack
        }
    }
    return count;
}

// ============================================================================
// 17. GCD (GREATEST COMMON DIVISOR) - Euclidean Algorithm - O(log min(a,b))
// ============================================================================
int gcd(int a, int b)
{
    if (b == 0)
        return a;  // Base case
    return gcd(b, a % b);  // Euclid's algorithm
}

// ============================================================================
// 18. TREE TRAVERSAL - SIMULATED
// ============================================================================
struct Node
{
    int data;
    Node* left;
    Node* right;
    
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

void inorderTraversal(Node* root)
{
    if (root == nullptr)
        return;  // Base case: empty tree
    
    inorderTraversal(root->left);
    cout << root->data << " ";
    inorderTraversal(root->right);
}

void preorderTraversal(Node* root)
{
    if (root == nullptr)
        return;  // Base case: empty tree
    
    cout << root->data << " ";
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

void postorderTraversal(Node* root)
{
    if (root == nullptr)
        return;  // Base case: empty tree
    
    postorderTraversal(root->left);
    postorderTraversal(root->right);
    cout << root->data << " ";
}

// ============================================================================
// 19. MERGE SORT - O(n log n) Time, O(n) Space
// ============================================================================
void merge(int arr[], int left, int mid, int right)
{
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    
    int* leftArr = new int[leftSize];
    int* rightArr = new int[rightSize];
    
    for (int i = 0; i < leftSize; i++)
        leftArr[i] = arr[left + i];
    for (int i = 0; i < rightSize; i++)
        rightArr[i] = arr[mid + 1 + i];
    
    int i = 0, j = 0, k = left;
    while (i < leftSize && j < rightSize)
    {
        if (leftArr[i] <= rightArr[j])
            arr[k++] = leftArr[i++];
        else
            arr[k++] = rightArr[j++];
    }
    
    while (i < leftSize)
        arr[k++] = leftArr[i++];
    while (j < rightSize)
        arr[k++] = rightArr[j++];
    
    delete[] leftArr;
    delete[] rightArr;
}

void mergeSort(int arr[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// ============================================================================
// 20. QUICK SORT - O(n log n) Average, O(n²) Worst, O(log n) Space
// ============================================================================
int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ============================================================================
// HELPER FUNCTIONS
// ============================================================================
void printArray(int arr[], int size)
{
    cout << "[";
    for (int i = 0; i < size; i++)
    {
        cout << arr[i];
        if (i < size - 1) cout << ", ";
    }
    cout << "]";
}

void printVector(const vector<int>& v)
{
    cout << "[";
    for (int i = 0; i < v.size(); i++)
    {
        cout << v[i];
        if (i < v.size() - 1) cout << ", ";
    }
    cout << "]";
}

void printSubsets(const vector<vector<int>>& subsets)
{
    cout << "{\n";
    for (const auto& subset : subsets)
    {
        cout << "  ";
        printVector(subset);
        cout << "\n";
    }
    cout << "}\n";
}

// ============================================================================
// MAIN FUNCTION - DEMONSTRATIONS & TEST CASES
// ============================================================================
int main()
{
    cout << "═══════════════════════════════════════════════════════════════\n";
    cout << "         RECURSION ALGORITHMS - COMPREHENSIVE GUIDE\n";
    cout << "═══════════════════════════════════════════════════════════════\n\n";
    
    // 1. Countdown
    cout << "1️⃣  COUNTDOWN RECURSION\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "Countdown from 5: ";
    countdown(5);
    cout << "\n\n";
    
    // 2. Factorial
    cout << "2️⃣  FACTORIAL - f(n) = n * f(n-1)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "5! = " << factorial(5) << "\n";
    cout << "6! = " << factorial(6) << "\n";
    cout << "10! = " << factorial(10) << "\n\n";
    
    // 3. Fibonacci
    cout << "3️⃣  FIBONACCI - NAIVE RECURSION - O(2^n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "Computing fib(6) with naive recursion (slow for large n):\n";
    cout << "fib(6) = " << fibonacci(6) << "\n\n";
    
    // 4. Fibonacci with Memoization
    cout << "4️⃣  FIBONACCI - WITH MEMOIZATION - O(n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "Computing fib(20) with memoization (much faster):\n";
    cout << "fib(20) = " << fibonacciMemo(20) << "\n\n";
    
    // 5. Power
    cout << "5️⃣  POWER FUNCTION - O(n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "2^5 = " << power(2, 5) << "\n";
    cout << "3^4 = " << power(3, 4) << "\n\n";
    
    // 6. Power Optimized
    cout << "6️⃣  POWER FUNCTION - OPTIMIZED - O(log n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "2^10 (optimized) = " << powerOptimized(2, 10) << "\n";
    cout << "3^8 (optimized) = " << powerOptimized(3, 8) << "\n\n";
    
    // 7. Sum of Array
    cout << "7️⃣  SUM OF ARRAY - O(n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    int arr1[] = {1, 2, 3, 4, 5};
    cout << "Array: ";
    printArray(arr1, 5);
    cout << "\nSum = " << sumArray(arr1, 5) << "\n\n";
    
    // 8. Linear Search
    cout << "8️⃣  LINEAR SEARCH - O(n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    int arr2[] = {10, 20, 30, 40, 50};
    int target = 30;
    cout << "Array: ";
    printArray(arr2, 5);
    cout << "\nSearching for " << target << ": Index " << linearSearch(arr2, 5, target) << "\n\n";
    
    // 9. Binary Search
    cout << "9️⃣  BINARY SEARCH - O(log n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    int arr3[] = {1, 3, 5, 7, 9, 11, 13, 15};
    cout << "Sorted Array: ";
    printArray(arr3, 8);
    cout << "\nSearching for 9: Index " << binarySearchRec(arr3, 0, 7, 9) << "\n\n";
    
    // 10. Palindrome Check
    cout << "🔟 PALINDROME CHECK - O(n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "\"racecar\" is palindrome: " << (isPalindrome("racecar") ? "YES" : "NO") << "\n";
    cout << "\"hello\" is palindrome: " << (isPalindrome("hello") ? "YES" : "NO") << "\n\n";
    
    // 11. String Reversal
    cout << "1️⃣1️⃣  STRING REVERSAL - O(n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    string str = "hello";
    cout << "Original: " << str << "\n";
    cout << "Reversed: " << reverseString(str) << "\n\n";
    
    // 12. Find Max
    cout << "1️⃣2️⃣  FIND MAXIMUM IN ARRAY - O(n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    int arr4[] = {5, 2, 8, 1, 9, 3};
    cout << "Array: ";
    printArray(arr4, 6);
    cout << "\nMaximum: " << findMax(arr4, 6) << "\n\n";
    
    // 13. Combination
    cout << "1️⃣3️⃣  COMBINATIONS C(n,r)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "C(5,2) = " << combination(5, 2) << "\n";
    cout << "C(6,3) = " << combination(6, 3) << "\n\n";
    
    // 14. Subsets (Power Set)
    cout << "1️⃣4️⃣  GENERATE ALL SUBSETS - O(2^n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    vector<int> setArr = {1, 2, 3};
    vector<vector<int>> subsets;
    vector<int> current;
    generateSubsets(setArr, 0, current, subsets);
    cout << "All subsets of {1, 2, 3}:\n";
    printSubsets(subsets);
    cout << "\n";
    
    // 15. Permutations
    cout << "1️⃣5️⃣  GENERATE PERMUTATIONS - O(n*n!)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    vector<string> perms;
    generatePermutations("ABC", 0, 2, perms);
    cout << "All permutations of \"ABC\":\n";
    for (const auto& p : perms)
        cout << "  " << p << "\n";
    cout << "\n";
    
    // 16. N-Queens
    cout << "1️⃣6️⃣  N-QUEENS PROBLEM - BACKTRACKING\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    int n = 4;
    vector<int> nQueensBoard(n, -1);
    int solutions = solveNQueens(nQueensBoard, 0, n);
    cout << "Number of solutions for " << n << "-Queens: " << solutions << "\n\n";
    
    // 17. GCD
    cout << "1️⃣7️⃣  GCD (GREATEST COMMON DIVISOR) - O(log min(a,b))\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    cout << "GCD(48, 18) = " << gcd(48, 18) << "\n";
    cout << "GCD(100, 50) = " << gcd(100, 50) << "\n\n";
    
    // 18. Tree Traversal
    cout << "1️⃣8️⃣  TREE TRAVERSALS - O(n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    
    cout << "Inorder (Left-Root-Right): ";
    inorderTraversal(root);
    cout << "\n";
    
    cout << "Preorder (Root-Left-Right): ";
    preorderTraversal(root);
    cout << "\n";
    
    cout << "Postorder (Left-Right-Root): ";
    postorderTraversal(root);
    cout << "\n\n";
    
    // 19. Merge Sort
    cout << "1️⃣9️⃣  MERGE SORT - O(n log n)\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    int arr5[] = {64, 34, 25, 12, 22, 11, 90};
    cout << "Before sort: ";
    printArray(arr5, 7);
    mergeSort(arr5, 0, 6);
    cout << "\nAfter merge sort: ";
    printArray(arr5, 7);
    cout << "\n\n";
    
    // 20. Quick Sort
    cout << "2️⃣0️⃣  QUICK SORT - O(n log n) Average\n";
    cout << "────────────────────────────────────────────────────────────────\n";
    int arr6[] = {64, 34, 25, 12, 22, 11, 90};
    cout << "Before sort: ";
    printArray(arr6, 7);
    quickSort(arr6, 0, 6);
    cout << "\nAfter quick sort: ";
    printArray(arr6, 7);
    cout << "\n\n";
    
    cout << "═══════════════════════════════════════════════════════════════\n";
    cout << "               ALL DEMONSTRATIONS COMPLETED\n";
    cout << "═══════════════════════════════════════════════════════════════\n";
    
    return 0;
}
