#include "ProblemBank.h"
#include "../ds/StringPtrArray.h"
#include <ctime>
#include <cstdlib>

struct ProblemSeed {
  int id;
  const char *title;
  int difficulty;
  const char *funcSig;
  const char *returnType;
  const char *description;
  int testCaseCount;
  const char *testInputs[5];
  const char *testExpected[5];
};

static const ProblemSeed seeds[50] = {
  // D1 — Easy: brief description + example + constraints
  {1,"Sum Two Numbers",1,"int solve(int a, int b)","int",
   "Given two integers a and b, return their sum.\n\nExample:\n  Input: 3 4\n  Output: 7\n  Explanation: 3 + 4 = 7\n\nConstraints:\n  -10^9 <= a, b <= 10^9\n  Result fits in a 32-bit integer.",
   5,{"3 4","0 0","-5 5","-10 -20","1000000000 1000000000"},
   {"7","0","0","-30","2000000000"}},

  {2,"Even or Odd",1,"int solve(int n)","int",
   "Given an integer N, return 1 if N is even, 0 if N is odd.\n\nExample:\n  Input: 4\n  Output: 1\n  Explanation: 4 is divisible by 2, so it is even.\n\n  Input: 7\n  Output: 0\n\nConstraints:\n  -10^9 <= N <= 10^9\n  Note: 0 is even. Negative even numbers should return 1.",
   5,{"4","7","0","-3","-100"},{"1","0","1","0","1"}},

  {3,"Maximum of Two",1,"int solve(int a, int b)","int",
   "Given two integers a and b, return the larger one. If they are equal, return either.\n\nExample:\n  Input: 3 7\n  Output: 7\n\nConstraints:\n  -10^9 <= a, b <= 10^9",
   4,{"3 7","10 5","-1 -2","5 5"},{"7","10","-1","5"}},

  {4,"Absolute Value",1,"int solve(int n)","int",
   "Return the absolute value of the integer N.\n\nExample:\n  Input: -5\n  Output: 5\n\n  Input: 0\n  Output: 0\n\nConstraints:\n  -10^6 <= N <= 10^6",
   4,{"5","-5","0","-1000000"},{"5","5","0","1000000"}},

  {5,"Count Digits",1,"int solve(int n)","int",
   "Return the number of digits in a non-negative integer N.\n\nExample:\n  Input: 1234\n  Output: 4\n\n  Input: 0\n  Output: 1 (0 has exactly one digit)\n\nConstraints:\n  0 <= N <= 10^7",
   5,{"0","7","1234","999999","1000000"},{"1","1","4","6","7"}},

  {6,"Factorial",1,"long long solve(int n)","long long",
   "Return N! (N factorial), which is the product of all positive integers up to N.\n\nExample:\n  Input: 5\n  Output: 120\n  Explanation: 5! = 5 * 4 * 3 * 2 * 1 = 120\n\n  Input: 0\n  Output: 1 (by definition, 0! = 1)\n\nConstraints:\n  0 <= N <= 20\n  Use long long to avoid overflow.",
   5,{"0","1","5","10","20"},{"1","1","120","3628800","2432902008176640000"}},

  {7,"Power of Two Check",1,"bool solve(int n)","bool",
   "Return true if N is a positive power of two (1, 2, 4, 8, 16, ...), false otherwise.\n\nExample:\n  Input: 8\n  Output: true (8 = 2^3)\n\n  Input: 12\n  Output: false\n\n  Input: 0\n  Output: false\n\nConstraints:\n  -10^9 <= N <= 10^9\n  Hint: A power of two in binary has exactly one bit set.",
   5,{"1","8","12","0","1024"},{"true","true","false","false","true"}},

  {8,"Sum of Array",1,"int solve(int n, int arr[])","int",
   "Given an array of N integers, return the sum of all elements.\n\nInput format: First line is N, second line has N space-separated integers.\n\nExample:\n  Input:\n    3\n    1 2 3\n  Output: 6\n\nConstraints:\n  1 <= N <= 1000\n  -10^6 <= arr[i] <= 10^6",
   4,{"3\n1 2 3","5\n10 20 30 40 50","1\n42","4\n-1 -2 -3 -4"},
   {"6","150","42","-10"}},

  {9,"Minimum of Array",1,"int solve(int n, int arr[])","int",
   "Given an array of N integers, return the smallest element.\n\nExample:\n  Input:\n    3\n    5 2 8\n  Output: 2\n\nConstraints:\n  1 <= N <= 1000\n  -10^6 <= arr[i] <= 10^6",
   4,{"3\n5 2 8","1\n100","5\n-1 -2 -3 -4 -5","4\n10 20 30 40"},
   {"2","100","-5","10"}},

  {10,"Reverse a Number",1,"int solve(int n)","int",
   "Reverse the digits of a non-negative integer. Drop leading zeros in the result.\n\nExample:\n  Input: 1234\n  Output: 4321\n\n  Input: 100\n  Output: 1 (leading zeros dropped)\n\nConstraints:\n  0 <= N <= 10^7",
   5,{"1234","100","7","0","9999"},{"4321","1","7","0","9999"}},

  // D2 — Beginner: description + example + explanation + constraints + edge cases
  {11,"Palindrome Check",2,"bool solve(int n)","bool",
   "Return true if the digits of N read the same forwards and backwards.\nNegative numbers are never palindromes.\n\nExample:\n  Input: 121\n  Output: true (reads 121 both ways)\n\n  Input: 123\n  Output: false\n\n  Input: -121\n  Output: false (negative numbers are not palindromes)\n\nConstraints:\n  -10^9 <= N <= 10^9\n\nHint: You can reverse the number and compare, or check digits from both ends.",
   5,{"121","123","7","1221","-121"},{"true","false","true","true","false"}},

  {12,"Count Vowels",2,"int solve(char* s)","int",
   "Count the number of vowels in a string. Vowels are: a, e, i, o, u (both uppercase and lowercase).\n\nExample:\n  Input: hello\n  Output: 2 (e and o)\n\n  Input: AEIOU\n  Output: 5\n\nConstraints:\n  0 <= length(s) <= 1000\n  String may contain letters, spaces, and punctuation.\n\nEdge case: Empty string returns 0.",
   5,{"hello","xyz","AEIOU","programming","the quick brown fox"},
   {"2","0","5","3","5"}},

  {13,"Fibonacci Nth Term",2,"long long solve(int n)","long long",
   "Return the N-th Fibonacci number using 0-based indexing.\n\nThe sequence: F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2)\nSo: 0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, ...\n\nExample:\n  Input: 10\n  Output: 55\n\nConstraints:\n  0 <= N <= 50\n  Use long long (F(50) = 12586269025)\n\nHint: Use iterative approach to avoid exponential time.",
   4,{"0","1","10","50"},{"0","1","55","12586269025"}},

  {14,"Prime Check",2,"bool solve(int n)","bool",
   "Return true if N is a prime number, false otherwise.\nA prime number is greater than 1 and divisible only by 1 and itself.\n\nExample:\n  Input: 7\n  Output: true\n\n  Input: 100\n  Output: false (divisible by 2, 5, etc.)\n\nConstraints:\n  -10^9 <= N <= 10^9\n  Numbers <= 1 are NOT prime.\n\nHint: Only check divisors up to sqrt(N).",
   5,{"7","1","2","100","9973"},{"true","false","true","false","true"}},

  {15,"Digit Sum",2,"int solve(int n)","int",
   "Return the sum of all digits of a non-negative integer N.\n\nExample:\n  Input: 1234\n  Output: 10 (1+2+3+4)\n\n  Input: 99999\n  Output: 45\n\nConstraints:\n  0 <= N <= 10^7\n\nHint: Repeatedly take N%10 and N/10.",
   5,{"1234","0","9","1000000","99999"},{"10","0","9","1","45"}},

  {16,"String Length",2,"int solve(char* s)","int",
   "Return the length of string s without using the strlen library function.\n\nExample:\n  Input: hello\n  Output: 5\n\n  Input: (empty string)\n  Output: 0\n\nConstraints:\n  0 <= length <= 1000\n\nHint: Count characters until you hit the null terminator '\\0'.",
   4,{"hello","","a","the quick brown fox"},{"5","0","1","19"}},

  {17,"Find Missing Number",2,"int solve(int n, int arr[])","int",
   "You are given N-1 distinct integers from the range [1, N]. One number is missing. Find it.\n\nInput format: First line is N, second line has N-1 integers.\n\nExample:\n  Input:\n    5\n    1 2 4 5\n  Output: 3\n\nConstraints:\n  2 <= N <= 10000\n  All given numbers are distinct and in [1,N].\n\nHint: Sum of 1..N minus sum of array = missing number.",
   4,{"5\n1 2 4 5","3\n2 3","4\n1 2 3","6\n1 2 3 4 6"},
   {"3","1","4","5"}},

  {18,"Count Occurrences",2,"int solve(int n, int arr[], int target)","int",
   "Count how many times the target value appears in the array.\n\nInput format: First line is N, second line has N integers, third line is target.\n\nExample:\n  Input:\n    5\n    1 2 3 2 1\n    2\n  Output: 2\n\nConstraints:\n  1 <= N <= 10000\n  -10^6 <= arr[i], target <= 10^6\n  If target not found, return 0.",
   4,{"5\n1 2 3 2 1\n2","4\n5 5 5 5\n5","3\n1 2 3\n7","1\n42\n42"},
   {"2","4","0","1"}},

  {19,"Maximum of Array",2,"int solve(int n, int arr[])","int",
   "Given an array of N integers, return the largest element.\n\nExample:\n  Input:\n    5\n    1 2 3 4 5\n  Output: 5\n\n  Input:\n    3\n    -10 -5 -1\n  Output: -1\n\nConstraints:\n  1 <= N <= 10000\n  -10^6 <= arr[i] <= 10^6",
   4,{"5\n1 2 3 4 5","3\n-10 -5 -1","1\n0","4\n7 7 7 7"},
   {"5","-1","0","7"}},

  {20,"Reverse Array",2,"int solve(int n, int arr[], int out[])","int",
   "Reverse the array and store the result in out[]. Return N (the count).\n\nThe output will be printed as space-separated values.\n\nExample:\n  Input:\n    5\n    1 2 3 4 5\n  Output: 5 4 3 2 1\n\nConstraints:\n  1 <= N <= 10000\n  -10^6 <= arr[i] <= 10^6\n\nHint: out[i] = arr[N-1-i]",
   4,{"5\n1 2 3 4 5","1\n42","3\n-1 -2 -3","4\n10 20 30 40"},
   {"5 4 3 2 1","42","-3 -2 -1","40 30 20 10"}},

  // D3 — Intermediate: thorough description + approach hints + examples + complexity note
  {21,"Binary Search",3,"int solve(int n, int arr[], int target)","int",
   "Given a sorted array of N integers and a target value, find the 0-based index of the target using binary search. Return -1 if not found.\n\nInput format: First line is N, second line has N sorted integers, third line is target.\n\nExample:\n  Input:\n    5\n    1 3 5 7 9\n    5\n  Output: 2 (arr[2] = 5)\n\n  Input:\n    5\n    1 3 5 7 9\n    10\n  Output: -1 (not found)\n\nConstraints:\n  1 <= N <= 100000\n  Array is sorted in ascending order.\n  -10^9 <= arr[i], target <= 10^9\n\nApproach: Maintain low and high pointers. Check mid = (low+high)/2.\nExpected complexity: O(log N)",
   5,{"5\n1 3 5 7 9\n5","5\n1 3 5 7 9\n10","1\n42\n42","6\n2 4 6 8 10 12\n12","4\n10 20 30 40\n5"},
   {"2","-1","0","5","-1"}},

  {22,"Bubble Sort",3,"int solve(int n, int arr[], int out[])","int",
   "Sort the array in ascending order using the Bubble Sort algorithm. Store result in out[]. Return N.\n\nBubble Sort repeatedly steps through the list, compares adjacent elements, and swaps them if they are in the wrong order.\n\nExample:\n  Input:\n    5\n    5 2 4 1 3\n  Output: 1 2 3 4 5\n\nConstraints:\n  1 <= N <= 1000\n  -10^6 <= arr[i] <= 10^6\n  Duplicate values are allowed.\n\nComplexity: O(N^2) time, O(1) extra space (sort in-place then copy to out).",
   4,{"5\n5 2 4 1 3","1\n42","4\n3 1 4 1","5\n5 4 3 2 1"},
   {"1 2 3 4 5","42","1 1 3 4","1 2 3 4 5"}},

  {23,"Second Largest",3,"int solve(int n, int arr[])","int",
   "Find the second largest DISTINCT element in the array. If fewer than 2 distinct values exist, return -1.\n\nExample:\n  Input:\n    5\n    10 5 8 12 3\n  Output: 10 (largest=12, second=10)\n\n  Input:\n    4\n    7 7 7 7\n  Output: -1 (only one distinct value)\n\nConstraints:\n  1 <= N <= 10000\n  -10^6 <= arr[i] <= 10^6\n\nApproach: Track the two largest distinct values in one pass.",
   4,{"5\n10 5 8 12 3","4\n7 7 7 7","2\n5 10","5\n1 2 3 4 5"},
   {"10","-1","5","4"}},

  {24,"Remove Duplicates",3,"int solve(int n, int arr[], int out[])","int",
   "Given a SORTED array, copy only unique values into out[]. Return the count of unique elements.\n\nThe output will be printed as space-separated values.\n\nExample:\n  Input:\n    5\n    1 1 2 2 3\n  Output: 1 2 3 (3 unique elements)\n\n  Input:\n    4\n    5 5 5 5\n  Output: 5 (1 unique element)\n\nConstraints:\n  1 <= N <= 10000\n  Array is sorted in non-decreasing order.\n\nApproach: Since array is sorted, duplicates are adjacent. Skip if arr[i] == arr[i-1].",
   4,{"5\n1 1 2 2 3","4\n5 5 5 5","5\n1 2 3 4 5","7\n1 1 2 3 3 4 5"},
   {"1 2 3","5","1 2 3 4 5","1 2 3 4 5"}},

  {25,"Caesar Cipher",3,"int solve(char* s, int shift, char* out)","int",
   "Encrypt a string using the Caesar cipher with the given shift value. Write the result to out[]. Return the length.\n\nRules:\n- Shift only letters (a-z, A-Z) by 'shift' positions forward in the alphabet.\n- Wrap around: 'z' shifted by 1 becomes 'a'.\n- Preserve case: uppercase stays uppercase.\n- Non-letter characters (spaces, punctuation) remain unchanged.\n\nInput format: First line is the string, second line is the shift value.\n\nExample:\n  Input:\n    hello\n    3\n  Output: khoor\n\n  Input:\n    Hello, World!\n    1\n  Output: Ifmmp, Xpsme!\n\nConstraints:\n  0 <= length(s) <= 1000\n  0 <= shift <= 25",
   4,{"hello\n3","abc xyz\n2","HELLO\n13","Hello, World!\n1"},
   {"khoor","cde zab","URYYB","Ifmmp, Xpsme!"}},

  {26,"GCD",3,"int solve(int a, int b)","int",
   "Return the Greatest Common Divisor (GCD) of two non-negative integers using the Euclidean algorithm.\n\nSpecial case: gcd(0, X) = X for any X.\n\nExample:\n  Input: 12 18\n  Output: 6\n  Explanation: Factors of 12: {1,2,3,4,6,12}. Factors of 18: {1,2,3,6,9,18}. Largest common: 6.\n\nConstraints:\n  0 <= a, b <= 10^9\n\nApproach: Euclidean algorithm — gcd(a,b) = gcd(b, a%b), base case gcd(a,0) = a.\nComplexity: O(log(min(a,b)))",
   4,{"12 18","7 5","0 8","100 75"},{"6","1","8","25"}},

  {27,"LCM",3,"long long solve(int a, int b)","long long",
   "Return the Least Common Multiple (LCM) of two positive integers.\n\nFormula: LCM(a,b) = (a / GCD(a,b)) * b\n\nExample:\n  Input: 4 6\n  Output: 12\n  Explanation: Multiples of 4: 4,8,12,16... Multiples of 6: 6,12,18... Smallest common: 12.\n\nConstraints:\n  1 <= a, b <= 10^6\n  Use long long for the result to avoid overflow.\n\nApproach: First compute GCD using Euclidean algorithm, then apply the formula.",
   4,{"4 6","7 5","1 1","100 75"},{"12","35","1","300"}},

  {28,"Merge Sorted Arrays",3,"int solve(int n, int a[], int m, int b[], int out[])","int",
   "Merge two sorted arrays a[] (size N) and b[] (size M) into a single sorted array out[]. Return N+M.\n\nInput format: First line is N, second line has N sorted integers, third line is M, fourth line has M sorted integers.\n\nExample:\n  Input:\n    3\n    1 3 5\n    3\n    2 4 6\n  Output: 1 2 3 4 5 6\n\nConstraints:\n  0 <= N, M <= 10000\n  Both arrays are sorted in ascending order.\n\nApproach: Two-pointer technique. Compare elements from both arrays, pick the smaller one.\nComplexity: O(N+M)",
   4,{"3\n1 3 5\n3\n2 4 6","2\n1 2\n3\n3 4 5","1\n7\n1\n3","0\n\n3\n1 2 3"},
   {"1 2 3 4 5 6","1 2 3 4 5","3 7","1 2 3"}},

  {29,"Anagram Check",3,"bool solve(char* a, char* b)","bool",
   "Two strings are anagrams if they contain exactly the same characters with the same frequencies.\n\nReturn true if strings a and b are anagrams, false otherwise.\n\nInput format: First line is string a, second line is string b.\n\nExample:\n  Input:\n    listen\n    silent\n  Output: true (same letters rearranged)\n\n  Input:\n    hello\n    world\n  Output: false\n\nConstraints:\n  0 <= length <= 1000\n  Comparison is case-sensitive ('A' != 'a').\n\nApproach: Count character frequencies in both strings and compare. Use an array of size 256 for ASCII.",
   4,{"listen\nsilent","hello\nworld","abc\ncba","aaa\naab"},
   {"true","false","true","false"}},

  {30,"Word Count",3,"int solve(char* s)","int",
   "Count the number of words in a string. A word is a maximal sequence of non-whitespace characters.\n\nExample:\n  Input: hello world\n  Output: 2\n\n  Input: \"   leading and trailing   \"\n  Output: 3\n\n  Input: \"   \" (only spaces)\n  Output: 0\n\nConstraints:\n  0 <= length(s) <= 1000\n  Whitespace = space character only.\n\nEdge cases: Empty string, only spaces, leading/trailing spaces.\nApproach: Iterate and count transitions from space to non-space.",
   5,{"hello world","the quick brown fox","   ","single","   leading and trailing   "},
   {"2","4","0","1","3"}},

  // D4 — Advanced: full problem statement + input/output format + examples + approach discussion + complexity
  {31,"Matrix Transpose",4,"int solve(int rows, int cols, int mat[], int out[])","int",
   "Given a matrix stored in row-major order as a 1D array, compute its transpose and store in out[]. Return rows*cols.\n\nA transpose swaps rows and columns: element at position (i,j) moves to (j,i).\n\nInput format: First line has rows and cols. Second line has rows*cols integers (row-major).\n\nExample:\n  Input:\n    2 3\n    1 2 3 4 5 6\n  This is the 2x3 matrix:\n    1 2 3\n    4 5 6\n  Transpose (3x2):\n    1 4\n    2 5\n    3 6\n  Output: 1 4 2 5 3 6\n\nConstraints:\n  1 <= rows, cols <= 100\n  -10^6 <= mat[i] <= 10^6\n\nFormula: out[j * rows + i] = mat[i * cols + j]",
   4,{"2 3\n1 2 3 4 5 6","1 1\n7","3 2\n1 2 3 4 5 6","2 2\n1 2 3 4"},
   {"1 4 2 5 3 6","7","1 3 5 2 4 6","1 3 2 4"}},

  {32,"Selection Sort",4,"int solve(int n, int arr[], int out[])","int",
   "Sort the array in ascending order using the Selection Sort algorithm. Store result in out[]. Return N.\n\nSelection Sort works by:\n1. Find the minimum element in the unsorted portion.\n2. Swap it with the first unsorted element.\n3. Repeat for the remaining unsorted portion.\n\nExample:\n  Input:\n    5\n    5 2 4 1 3\n  Steps: [1,2,4,5,3] -> [1,2,4,5,3] -> [1,2,3,5,4] -> [1,2,3,4,5]\n  Output: 1 2 3 4 5\n\nConstraints:\n  1 <= N <= 1000\n  -10^6 <= arr[i] <= 10^6\n\nComplexity: O(N^2) time, O(1) extra space.\nNote: Duplicates are allowed.",
   4,{"5\n5 2 4 1 3","4\n3 1 4 1","1\n42","6\n9 8 7 6 5 4"},
   {"1 2 3 4 5","1 1 3 4","42","4 5 6 7 8 9"}},

  {33,"Prime Factorization",4,"int solve(int n, int out[])","int",
   "Decompose a positive integer N into its prime factors in non-decreasing order. Store factors in out[]. Return the count.\n\nExample:\n  Input: 60\n  Output: 2 2 3 5\n  Explanation: 60 = 2 * 2 * 3 * 5\n\n  Input: 7\n  Output: 7 (7 is prime)\n\n  Input: 1\n  Output: (empty, 0 factors)\n\nConstraints:\n  1 <= N <= 10^6\n\nApproach:\n- Divide by 2 while divisible, then by odd numbers from 3 up to sqrt(N).\n- If N > 1 after the loop, N itself is a prime factor.\n\nComplexity: O(sqrt(N))",
   5,{"60","7","100","1","997"},{"2 2 3 5","7","2 2 5 5","","997"}},

  {34,"Balanced Parentheses",4,"bool solve(char* s)","bool",
   "Determine if a string containing only brackets ()[]\\{\\} is properly balanced.\n\nA string is balanced if:\n- Every opening bracket has a corresponding closing bracket of the same type.\n- Brackets are closed in the correct order.\n\nExample:\n  Input: {[()]}\n  Output: true\n\n  Input: ([)]\n  Output: false (mismatched nesting)\n\n  Input: (((\n  Output: false (unclosed brackets)\n\n  Input: (empty string)\n  Output: true\n\nConstraints:\n  0 <= length(s) <= 10000\n\nApproach: Use a stack. Push opening brackets, pop and match on closing brackets.\nComplexity: O(N) time, O(N) space.",
   5,{"(())","([)]","{[()]}","(((",""},
   {"true","false","true","false","true"}},

  {35,"Spiral Matrix Traversal",4,"int solve(int rows, int cols, int mat[], int out[])","int",
   "Traverse a matrix in clockwise spiral order and store the elements in out[]. Return rows*cols.\n\nSpiral order: start at top-left, go right along top row, then down right column, then left along bottom row, then up left column, then repeat for inner layers.\n\nInput format: First line has rows and cols. Second line has rows*cols integers (row-major).\n\nExample:\n  Input:\n    3 3\n    1 2 3 4 5 6 7 8 9\n  Matrix:\n    1 2 3\n    4 5 6\n    7 8 9\n  Spiral: 1 2 3 6 9 8 7 4 5\n  Output: 1 2 3 6 9 8 7 4 5\n\nConstraints:\n  1 <= rows, cols <= 100\n\nApproach: Maintain top, bottom, left, right boundaries. Shrink after each layer.\nComplexity: O(rows * cols)",
   4,{"3 3\n1 2 3 4 5 6 7 8 9","2 4\n1 2 3 4 5 6 7 8","1 1\n42","3 1\n1 2 3"},
   {"1 2 3 6 9 8 7 4 5","1 2 3 4 8 7 6 5","42","1 2 3"}},

  {36,"KMP Substring Search",4,"int solve(char* haystack, char* needle)","int",
   "Find the first occurrence of 'needle' in 'haystack'. Return the 0-based starting index, or -1 if not found.\n\nInput format: First line is haystack, second line is needle.\n\nExample:\n  Input:\n    hello world\n    world\n  Output: 6\n\n  Input:\n    abcdefg\n    cde\n  Output: 2\n\n  Input:\n    aaa\n    b\n  Output: -1\n\nEdge case: Empty needle returns 0.\n\nConstraints:\n  0 <= |haystack|, |needle| <= 100000\n\nApproach: KMP algorithm builds a prefix/failure table for the pattern, enabling O(N+M) search.\nSimpler approach: O(N*M) brute force also accepted for these constraints.",
   5,{"abcdefg\ncde","aaa\nb","hello world\nworld","abcabcabc\nabc","xy\n"},
   {"2","-1","6","0","0"}},

  {37,"Dutch National Flag",4,"int solve(int n, int arr[], int out[])","int",
   "Given an array containing only 0s, 1s, and 2s, sort it and store in out[]. Return N.\n\nThis is the Dutch National Flag problem proposed by Dijkstra.\n\nExample:\n  Input:\n    5\n    2 0 1 0 2\n  Output: 0 0 1 2 2\n\nConstraints:\n  1 <= N <= 100000\n  arr[i] is always 0, 1, or 2.\n\nApproach: Three-way partition using three pointers (low, mid, high).\n- low tracks where next 0 goes\n- high tracks where next 2 goes\n- mid scans through the array\n\nComplexity: O(N) time, single pass.",
   4,{"5\n2 0 1 0 2","4\n1 1 1 1","6\n2 2 2 0 0 0","3\n0 1 2"},
   {"0 0 1 2 2","1 1 1 1","0 0 0 2 2 2","0 1 2"}},

  {38,"Maximum Stock Profit",4,"int solve(int n, int prices[])","int",
   "Given daily stock prices, find the maximum profit from buying on one day and selling on a later day. You must buy before selling. If no profit is possible, return 0.\n\nExample:\n  Input:\n    6\n    7 1 5 3 6 4\n  Output: 5\n  Explanation: Buy at price 1 (day 2), sell at price 6 (day 5). Profit = 6-1 = 5.\n\n  Input:\n    5\n    7 6 4 3 1\n  Output: 0 (prices only decrease, no profit possible)\n\nConstraints:\n  1 <= N <= 100000\n  0 <= prices[i] <= 10^6\n\nApproach: Track minimum price seen so far. At each day, check if selling today gives better profit.\nComplexity: O(N) time, O(1) space.",
   4,{"6\n7 1 5 3 6 4","5\n7 6 4 3 1","1\n10","3\n1 2 3"},
   {"5","0","0","2"}},

  {39,"Longest Consecutive Sequence",4,"int solve(int n, int arr[])","int",
   "Find the length of the longest sequence of consecutive integers in the array. The sequence need not be contiguous in the array. Duplicates count as one.\n\nExample:\n  Input:\n    7\n    100 4 200 1 3 2 5\n  Output: 5\n  Explanation: The consecutive sequence is [1,2,3,4,5], length 5.\n\n  Input:\n    4\n    100 4 200 1\n  Output: 1 (no two consecutive numbers)\n\nConstraints:\n  1 <= N <= 100000\n  -10^6 <= arr[i] <= 10^6\n\nApproach: Sort the array, then scan for longest run of consecutive values (skip duplicates).\nOptimal: Use a hash set for O(N) average time.\nFor this problem, O(N log N) sorting approach is sufficient.",
   4,{"4\n100 4 200 1","7\n100 4 200 1 3 2 5","1\n7","5\n1 2 2 3 4"},
   {"1","5","1","4"}},

  {40,"Power Set Count",4,"long long solve(int n)","long long",
   "Given N, return 2^N (the number of subsets of a set with N elements).\n\nExample:\n  Input: 3\n  Output: 8\n  Explanation: A set of 3 elements has 2^3 = 8 subsets.\n\n  Input: 0\n  Output: 1 (empty set has one subset: itself)\n\nConstraints:\n  0 <= N <= 60\n  Use long long (2^60 fits in long long).\n\nApproach: Use bit shifting (1LL << N) or iterative multiplication.\nDo NOT use pow() from math.h as it returns a double with precision issues.",
   4,{"0","3","10","60"},{"1","8","1024","1152921504606846976"}},

  // D5 — Hard: full algorithmic problem + detailed explanation + DP/graph theory + complexity analysis
  {41,"0/1 Knapsack",5,"int solve(int n, int capacity, int weights[], int values[])","int",
   "Classic 0/1 Knapsack problem. You have N items, each with a weight and value. Find the maximum total value you can carry in a knapsack of given capacity. Each item can be used at most once.\n\nInput format:\n  Line 1: N (number of items)\n  Line 2: capacity (max weight)\n  Line 3: N weights\n  Line 4: N values\n\nExample:\n  Input:\n    3\n    50\n    10 20 30\n    60 100 120\n  Output: 220\n  Explanation: Take items 2 and 3 (weight 20+30=50, value 100+120=220)\n\nConstraints:\n  1 <= N <= 100\n  1 <= capacity <= 10000\n  1 <= weights[i], values[i] <= 1000\n\nApproach: Dynamic Programming\n  dp[i][w] = max value using first i items with capacity w\n  dp[i][w] = max(dp[i-1][w], dp[i-1][w-weight[i]] + value[i])\n  Can optimize to 1D array iterating capacity backwards.\n\nComplexity: O(N * capacity) time and space.",
   4,{"3\n50\n10 20 30\n60 100 120","1\n10\n5\n42","2\n5\n6 7\n100 200","4\n10\n2 3 4 5\n3 4 5 6"},
   {"220","42","0","12"}},

  {42,"Longest Increasing Subsequence",5,"int solve(int n, int arr[])","int",
   "Find the length of the longest strictly increasing subsequence (LIS). A subsequence is formed by deleting some (or no) elements without changing the order.\n\nExample:\n  Input:\n    8\n    10 22 9 33 21 50 41 60\n  Output: 5\n  Explanation: One LIS is [10, 22, 33, 50, 60]\n\n  Input:\n    5\n    5 4 3 2 1\n  Output: 1 (strictly decreasing, so LIS is any single element)\n\nConstraints:\n  1 <= N <= 1000\n  -10^9 <= arr[i] <= 10^9\n\nApproach 1 (O(N^2) DP):\n  dp[i] = length of LIS ending at index i\n  dp[i] = max(dp[j] + 1) for all j < i where arr[j] < arr[i]\n  Answer = max of all dp[i]\n\nApproach 2 (O(N log N)):\n  Maintain a 'tails' array. Binary search for position to insert each element.\n\nEither approach accepted for N <= 1000.",
   4,{"8\n10 22 9 33 21 50 41 60","5\n5 4 3 2 1","4\n1 2 3 4","1\n42"},
   {"5","1","4","1"}},

  {43,"Edit Distance",5,"int solve(char* a, char* b)","int",
   "Compute the minimum edit distance (Levenshtein distance) between two strings. Allowed operations (each costs 1):\n  - Insert a character\n  - Delete a character\n  - Replace a character\n\nInput format: First line is string a, second line is string b.\n\nExample:\n  Input:\n    kitten\n    sitting\n  Output: 3\n  Explanation:\n    kitten -> sitten (replace k with s)\n    sitten -> sittin (replace e with i)\n    sittin -> sitting (insert g)\n\nConstraints:\n  0 <= |a|, |b| <= 1000\n\nApproach: 2D DP table.\n  dp[i][j] = edit distance between a[0..i-1] and b[0..j-1]\n  If a[i-1] == b[j-1]: dp[i][j] = dp[i-1][j-1]\n  Else: dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])\n  Base: dp[i][0] = i, dp[0][j] = j\n\nComplexity: O(|a| * |b|) time and space.",
   4,{"kitten\nsitting","\nabc","same\nsame","abc\nyabd"},
   {"3","3","0","2"}},

  {44,"Matrix Chain Multiplication",5,"long long solve(int n, int dims[])","long long",
   "Given N matrices where matrix i has dimensions dims[i] x dims[i+1], find the minimum number of scalar multiplications needed to compute their product.\n\nInput format: First line is N (number of matrices). Second line has N+1 dimension values.\n\nExample:\n  Input:\n    3\n    10 30 5 60\n  Matrices: A(10x30), B(30x5), C(5x60)\n  Output: 4500\n  Explanation:\n    (AB)C = 10*30*5 + 10*5*60 = 1500 + 3000 = 4500\n    A(BC) = 30*5*60 + 10*30*60 = 9000 + 18000 = 27000\n    Optimal: (AB)C = 4500\n\nConstraints:\n  1 <= N <= 100\n  1 <= dims[i] <= 500\n\nApproach: Interval DP.\n  dp[i][j] = min cost to multiply matrices i through j\n  dp[i][j] = min over k of (dp[i][k] + dp[k+1][j] + dims[i]*dims[k+1]*dims[j+1])\n  Base: dp[i][i] = 0\n  Fill diagonally by increasing chain length.\n\nComplexity: O(N^3) time, O(N^2) space.",
   4,{"3\n10 30 5 60","1\n10 20","4\n5 4 6 2 7","2\n10 20 30"},
   {"4500","0","158","6000"}},

  {45,"Generate All Permutations (Count)",5,"long long solve(int n)","long long",
   "Return the total number of permutations of N distinct elements, which equals N! (N factorial).\n\nThis is the counting version of the permutation generation problem. In the full version you would generate all N! arrangements, but here just return the count.\n\nExample:\n  Input: 5\n  Output: 120 (5! = 120 permutations)\n\nConstraints:\n  0 <= N <= 20\n  Use long long (20! = 2432902008176640000).\n\nNote: This is mathematically equivalent to the Factorial problem, but in the context of combinatorics and backtracking algorithms.",
   4,{"0","1","5","10"},{"1","1","120","3628800"}},

  {46,"Tower of Hanoi (Move Count)",5,"long long solve(int n)","long long",
   "The Tower of Hanoi puzzle has N disks on one peg. The goal is to move all disks to another peg, one at a time, never placing a larger disk on a smaller one.\n\nReturn the minimum number of moves required, which equals 2^N - 1.\n\nExample:\n  Input: 5\n  Output: 31\n  Explanation: 2^5 - 1 = 31 moves\n\n  Input: 0\n  Output: 0 (no disks, no moves needed)\n\nConstraints:\n  0 <= N <= 60\n  Use long long and bit shifting (1LL << N) - 1.\n\nRecurrence: T(N) = 2*T(N-1) + 1, T(0) = 0\nClosed form: T(N) = 2^N - 1",
   4,{"0","1","5","10"},{"0","1","31","1023"}},

  {47,"BFS Shortest Path Length",5,"int solve(int n, int adj[], int start, int target)","int",
   "Given an unweighted undirected graph represented as an N x N adjacency matrix, find the shortest path length (number of edges) from 'start' to 'target'. Return -1 if no path exists. Return 0 if start == target.\n\nInput format:\n  Line 1: N (number of vertices, 0-indexed)\n  Line 2: N*N integers (adjacency matrix, row-major). adj[i*N+j]=1 means edge between i and j.\n  Line 3: start vertex\n  Line 4: target vertex\n\nExample:\n  Input:\n    4\n    0 1 0 0 1 0 1 0 0 1 0 1 0 0 1 0\n    0\n    3\n  Graph: 0-1, 1-2, 2-3\n  Output: 3 (path: 0->1->2->3)\n\nConstraints:\n  1 <= N <= 100\n  0 <= start, target < N\n\nApproach: BFS from start node. Use a queue and visited array. BFS guarantees shortest path in unweighted graphs.\nComplexity: O(N^2) for adjacency matrix.",
   4,{"4\n0 1 0 0 1 0 1 0 0 1 0 1 0 0 1 0\n0\n3",
      "3\n0 0 0 0 0 0 0 0 0\n0\n2","1\n0\n0\n0",
      "5\n0 1 0 0 0 1 0 1 0 0 0 1 0 1 0 0 0 1 0 1 0 0 0 1 0\n0\n4"},
   {"3","-1","0","4"}},

  {48,"Dijkstra Shortest Path Cost",5,"int solve(int n, int adj[], int start, int target)","int",
   "Given a weighted undirected graph as an N x N adjacency matrix, find the minimum cost path from 'start' to 'target'. adj[i*N+j] = weight of edge (0 means no edge). Return -1 if unreachable. Return 0 if start == target.\n\nInput format:\n  Line 1: N\n  Line 2: N*N integers (weighted adjacency matrix)\n  Line 3: start vertex\n  Line 4: target vertex\n\nExample:\n  Input:\n    4\n    0 1 4 0 1 0 2 5 4 2 0 1 0 5 1 0\n    0\n    3\n  Edges: 0-1(1), 0-2(4), 1-2(2), 1-3(5), 2-3(1)\n  Output: 4 (path: 0->1->2->3, cost 1+2+1=4)\n\nConstraints:\n  1 <= N <= 100\n  0 <= weights <= 10000\n  Weights are non-negative (Dijkstra is valid).\n\nApproach: Dijkstra's algorithm.\n  Maintain dist[] array initialized to infinity.\n  Use a priority queue (or simple O(N^2) scan) to pick minimum unvisited vertex.\n  Relax all neighbors.\n\nComplexity: O(N^2) with adjacency matrix.",
   4,{"4\n0 1 4 0 1 0 2 5 4 2 0 1 0 5 1 0\n0\n3",
      "3\n0 0 0 0 0 0 0 0 0\n0\n2","1\n0\n0\n0",
      "5\n0 10 0 0 5 10 0 1 0 0 0 1 0 4 0 0 0 4 0 2 5 0 0 2 0\n0\n3"},
   {"4","-1","0","9"}},

  {49,"N-Queens (Count)",5,"int solve(int n)","int",
   "Count the number of distinct solutions to the N-Queens problem: place N queens on an N x N chessboard such that no two queens attack each other (no shared row, column, or diagonal).\n\nExample:\n  Input: 4\n  Output: 2\n  The two solutions for 4-Queens:\n    . Q . .    . . Q .\n    . . . Q    Q . . .\n    Q . . .    . . . Q\n    . . Q .    . Q . .\n\n  Input: 8\n  Output: 92\n\nConstraints:\n  1 <= N <= 12\n\nApproach: Backtracking.\n  Place queens row by row. For each row, try each column.\n  Check if placement is safe (no conflicts in column, main diagonal, anti-diagonal).\n  Use arrays to track occupied columns and diagonals for O(1) conflict checks.\n\nComplexity: Exponential, but pruning makes it fast for N <= 12.",
   4,{"1","4","8","10"},{"1","2","92","724"}},

  {50,"Word Break",5,"bool solve(char* s, int dictCount, char dict[])","bool",
   "Determine if string s can be segmented into one or more dictionary words.\n\nInput format:\n  Line 1: string s\n  Line 2: dictCount (number of words in dictionary)\n  Line 3: dictionary words separated by '|'\n\nExample:\n  Input:\n    applepenapple\n    2\n    apple|pen\n  Output: true\n  Explanation: \"applepenapple\" = \"apple\" + \"pen\" + \"apple\"\n\n  Input:\n    catsandog\n    5\n    cats|dog|sand|and|cat\n  Output: false\n  Explanation: Cannot fully segment (\"catsand\" + \"og\" fails, etc.)\n\nConstraints:\n  0 <= |s| <= 1000\n  1 <= dictCount <= 100\n  1 <= |word| <= 100\n\nApproach: Dynamic Programming.\n  dp[i] = true if s[0..i-1] can be segmented.\n  dp[i] = true if there exists j < i where dp[j] is true AND s[j..i-1] is in dictionary.\n  Base: dp[0] = true (empty prefix).\n\nComplexity: O(|s|^2 * dictCount) worst case.",
   5,{"applepenapple\n2\napple|pen","catsandog\n5\ncats|dog|sand|and|cat",
      "leetcode\n2\nleet|code","\n1\nany","abc\n2\nab|cd"},
   {"true","false","true","true","false"}}
};

ProblemBank::ProblemBank(Volume *vol, PersistenceManager *pm)
    : persistence(pm) {
  (void)vol;
  for (int d = 0; d < 5; d++)
    byDifficulty.push(new IntArray());
}

ProblemBank::~ProblemBank() {
  for (int i = 0; i < problemsById.size(); i++)
    delete problemsById.get(i);
  for (int i = 0; i < byDifficulty.size(); i++)
    delete byDifficulty.get(i);
}

int ProblemBank::nextRng() {
  return rand();
}

// write all seed problems to VFS
void ProblemBank::seedToVfs() {
  User *su = persistence->getSuperUser();
  Permission perm(true, true, true, true, false, true, true, false, true);

  for (int i = 0; i < 50; i++) {
    const ProblemSeed &s = seeds[i];

    int diff = s.difficulty;
    char dDir[16];
    dDir[0] = '/'; dDir[1] = 'p'; dDir[2] = 'r'; dDir[3] = 'o';
    dDir[4] = 'b'; dDir[5] = 'l'; dDir[6] = 'e'; dDir[7] = 'm';
    dDir[8] = 's'; dDir[9] = '/'; dDir[10] = 'd';
    dDir[11] = '0' + diff; dDir[12] = '\0';

    char pid[8];
    pid[0] = 'p';
    pid[1] = '0' + (s.id / 100) % 10;
    pid[2] = '0' + (s.id / 10) % 10;
    pid[3] = '0' + s.id % 10;
    pid[4] = '\0';

    MyString probDir(dDir);
    probDir.appendChar('/');
    probDir.append(pid);

    persistence->createDirectory(probDir.cstr(), su);

    MyString metaPath(probDir);
    metaPath.append("/meta.txt");
    MyString meta;
    meta.append("ID:");
    meta.append(pid + 1);
    meta.appendChar('\n');
    meta.append("TITLE:");
    meta.append(s.title);
    meta.appendChar('\n');
    meta.append("DIFFICULTY:");
    meta.appendInt(s.difficulty);
    meta.appendChar('\n');
    meta.append("FUNC_SIG:");
    meta.append(s.funcSig);
    meta.appendChar('\n');
    meta.append("RETURN_TYPE:");
    meta.append(s.returnType);
    meta.appendChar('\n');
    persistence->writeFile(metaPath.cstr(), meta.cstr(), su);

    MyString descPath(probDir);
    descPath.append("/desc.txt");
    persistence->writeFile(descPath.cstr(), s.description, su);

    MyString tcDir(probDir);
    tcDir.append("/tc");
    persistence->createDirectory(tcDir.cstr(), su);

    for (int t = 0; t < s.testCaseCount; t++) {
      char num[4];
      num[0] = '0' + ((t + 1) / 10);
      num[1] = '0' + ((t + 1) % 10);
      num[2] = '\0';

      MyString inPath(tcDir);
      inPath.appendChar('/');
      inPath.append(num);
      inPath.append("_in.txt");
      persistence->writeFile(inPath.cstr(), s.testInputs[t], su);

      MyString expPath(tcDir);
      expPath.appendChar('/');
      expPath.append(num);
      expPath.append("_exp.txt");
      persistence->writeFile(expPath.cstr(), s.testExpected[t], su);
    }
  }
}

int ProblemBank::loadFromVfs() {
  for (int i = 0; i < problemsById.size(); i++)
    delete problemsById.get(i);
  problemsById.clear();
  for (int d = 0; d < 5; d++)
    byDifficulty.get(d)->clear();

  for (int d = 1; d <= 5; d++) {
    MyString dDir("/problems/d");
    dDir.appendInt(d);

    StringPtrArray pDirs;
    persistence->listChildren(dDir.cstr(), pDirs);

    for (int p = 0; p < pDirs.size(); p++) {
      MyString probPath(dDir);
      probPath.appendChar('/');
      probPath.append(*pDirs.get(p));

      MyString metaPath(probPath);
      metaPath.append("/meta.txt");
      MyString metaContent;
      if (!persistence->readFile(metaPath.cstr(), metaContent)) {
        delete pDirs.get(p);
        continue;
      }

      Problem *prob = new Problem(0, "", "", 1, "int solve()", "int");
      prob->deserialize(metaContent.cstr());

      MyString descPath(probPath);
      descPath.append("/desc.txt");
      MyString descContent;
      if (persistence->readFile(descPath.cstr(), descContent))
        prob->setDescription(descContent.cstr());

      MyString tcDir(probPath);
      tcDir.append("/tc");
      StringPtrArray tcFiles;
      persistence->listChildren(tcDir.cstr(), tcFiles);

      int tcCount = 0;
      for (int f = 0; f < tcFiles.size(); f++) {
        if (tcFiles.get(f)->endsWith("_in.txt")) tcCount++;
        delete tcFiles.get(f);
      }

      for (int t = 1; t <= tcCount; t++) {
        char num[4];
        num[0] = '0' + (t / 10);
        num[1] = '0' + (t % 10);
        num[2] = '\0';

        MyString inPath(tcDir);
        inPath.appendChar('/');
        inPath.append(num);
        inPath.append("_in.txt");
        MyString inContent;
        persistence->readFile(inPath.cstr(), inContent);

        MyString expPath(tcDir);
        expPath.appendChar('/');
        expPath.append(num);
        expPath.append("_exp.txt");
        MyString expContent;
        persistence->readFile(expPath.cstr(), expContent);

        prob->addTestCase(new TestCase(t, inContent.cstr(), expContent.cstr()));
      }

      // pad with nulls if ids arent sequential
      while (problemsById.size() < prob->getId() - 1)
        problemsById.push((Problem *)0);
      if (problemsById.size() == prob->getId() - 1)
        problemsById.push(prob);
      else
        problemsById.set(prob->getId() - 1, prob);

      int di = prob->getDifficulty();
      if (di >= 1 && di <= 5)
        byDifficulty.get(di - 1)->push(prob->getId());

      delete pDirs.get(p);
    }
  }
  return problemsById.size();
}

Problem *ProblemBank::getById(int id) const {
  if (id < 1 || id > problemsById.size()) return 0;
  return problemsById.get(id - 1);
}

void ProblemBank::getByDifficulty(int diff, ProblemPtrArray &out) const {
  if (diff < 1 || diff > 5) return;
  IntArray *bucket = byDifficulty.get(diff - 1);
  for (int i = 0; i < bucket->size(); i++) {
    Problem *p = getById(bucket->get(i));
    if (p) out.push(p);
  }
}

void ProblemBank::getAll(ProblemPtrArray &out) const {
  for (int i = 0; i < problemsById.size(); i++)
    if (problemsById.get(i)) out.push(problemsById.get(i));
}

void ProblemBank::getRandomSet(int count, int minDiff, int maxDiff, IntArray &out) {
  IntArray pool;
  for (int d = minDiff; d <= maxDiff; d++) {
    if (d < 1 || d > 5) continue;
    IntArray *bucket = byDifficulty.get(d - 1);
    for (int i = 0; i < bucket->size(); i++)
      pool.push(bucket->get(i));
  }

  // fisher-yates shuffle
  for (int i = pool.size() - 1; i > 0; i--) {
    int j = nextRng() % (i + 1);
    pool.swap(i, j);
  }

  int n = count < pool.size() ? count : pool.size();
  for (int i = 0; i < n; i++)
    out.push(pool.get(i));
}

int ProblemBank::getCount() const { return problemsById.size(); }
