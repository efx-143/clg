/*
 * A C program to perform various mathematical operations on a given number.
 *
 * This program demonstrates:
 * 1. Squaring a number
 * 2. Cubing a number
 * 3. Calculating the factorial
 * 4. Checking if a number is even or odd
 * 5. Checking if a number is prime
 * 6. Calculating the square root
 * 7. Printing the Fibonacci series up to 'n' terms
 *
 * --- How to Compile ---
 * Because this program uses the 'sqrt' function from the math library (math.h),
 * you must link the math library during compilation.
 *
 * Example (using gcc):
 * gcc math_operations.c -o math_helper -lm
 *
 * The '-lm' flag tells the linker to include the math library.
 */

#include <stdio.h>
#include <math.h> // Required for sqrt()

/**
 * @brief Calculates the factorial of a non-negative integer.
 * @param n The number.
 * @return The factorial of n. Returns 1 for n=0.
 */
long long factorial(int n) {
    // Factorial of 0 is 1
    if (n == 0) {
        return 1;
    }
    
    long long fact = 1;
    // Use a loop to calculate the factorial
    for (int i = 1; i <= n; i++) {
        fact *= i;
    }
    return fact;
}

/**
 * @brief Checks if a number is prime.
 * @param n The number to check.
 * @return 1 (true) if the number is prime, 0 (false) otherwise.
 */
int isPrime(int n) {
    // 0 and 1 are not prime numbers
    if (n <= 1) {
        return 0;
    }
    
    // Check for divisors from 2 up to the square root of n
    // This is an optimization: if n has a divisor larger than its
    // square root, it must also have one smaller.
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            // Found a divisor, so it's not prime
            return 0;
        }
    }
    
    // No divisors found, so it is prime
    return 1;
}

/**
 * @brief Prints the Fibonacci series up to n terms.
 * @param n The number of terms to print.
 */
void printFibonacci(int n) {
    if (n <= 0) {
        printf("  (Please enter a positive number of terms)\n");
        return;
    }

    // Use long long as Fibonacci numbers grow very quickly
    long long t1 = 0, t2 = 1;
    long long nextTerm;

    printf("  "); // Indent for clarity
    
    if (n == 1) {
        printf("%lld\n", t1);
        return;
    }

    // Print the first two terms
    printf("%lld, %lld", t1, t2);

    // Generate and print the remaining terms
    for (int i = 3; i <= n; i++) {
        nextTerm = t1 + t2;
        printf(", %lld", nextTerm);
        // Update terms for the next iteration
        t1 = t2;
        t2 = nextTerm;
    }
    printf("\n"); // Add a final newline
}

/**
 * @brief Main function to drive the program.
 */
int main() {
    int num;

    // Get user input
    printf("Enter a positive integer: ");
    scanf("%d", &num);

    // --- Input Validation ---
    if (num < 0) {
        printf("Error: Please enter a non-negative number.\n");
        return 1; // Exit with an error code
    }

    printf("\n--- Results for %d ---\n\n", num);

    // 1. Square
    // We use (long long) to prevent potential overflow if num * num
    // is larger than a regular int can hold.
    long long square = (long long)num * num;
    printf("1. Square:         %lld\n", square);

    // 2. Cube
    long long cube = (long long)num * num * num;
    printf("2. Cube:           %lld\n", cube);

    // 3. Factorial
    // Factorial grows extremely fast. long long overflows after 20!
    if (num > 20) {
        printf("3. Factorial:      (Number too large to calculate in 64-bit int)\n");
    } else {
        printf("3. Factorial:      %lld\n", factorial(num));
    }
    
    // 4. Even or Odd
    // Use the ternary operator for a concise check
    printf("4. Even or Odd:    %s\n", (num % 2 == 0) ? "Even" : "Odd");

    // 5. Prime Number Check
    printf("5. Prime Check:    %s\n", isPrime(num) ? "Prime" : "Not Prime");

    // 6. Square Root
    // sqrt() takes a double and returns a double
    double sqRoot = sqrt((double)num);
    printf("6. Square Root:    %lf\n", sqRoot);

    // 7. Fibonacci Series
    printf("7. Fibonacci (%d terms):\n", num);
    printFibonacci(num);

    printf("\n-----------------------\n");

    return 0; // Exit successfully
}