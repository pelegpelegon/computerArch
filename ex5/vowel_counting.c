/* vowel_counting_original.c */
/* 123456789 Israel Israeli */

#include <stdbool.h>
#include <stdio.h>

// Simple, unoptimized vowel counting
// This is the baseline implementation

// Count array for each character
int letterCounts[26];  // a-z counts
int digitCounts[10];   // 0-9 counts

bool isLowerVowel(char c) {
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') return true;
    return false;
}

bool isUpperVowel(char c) {
    if (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') return true;
    return false;
}

bool isVowel(char c) {
    return isLowerVowel(c) || isUpperVowel(c);
}

bool isLowerLetter(char c) {
    if (c >= 'a' && c <= 'z') return true;
    return false;
}

bool isUpperLetter(char c) {
    if (c >= 'A' && c <= 'Z') return true;
    return false;
}

bool isDigit(char c) {
    if (c >= '0' && c <= '9') return true;
    return false;
}

char toLower(char c) {
    if (isUpperLetter(c)) {
        return c + ('a' - 'A');
    }
    return c;
}

void countCharacter(char c) {
    // Count lowercase letters - inefficient individual checks
    if (isLowerLetter(c)) letterCounts[c - 'a']++;
    
    // Count uppercase letters - inefficient individual checks
    if (isUpperLetter(c)) letterCounts[c - 'A']++;
    
    // Count digits - inefficient individual checks
    if (isDigit(c)) digitCounts[c - '0']++;
}

// function to find longest string that matches pi digits
int findLongestPiMatch(char* buf, int size) {
    // First 100 digits of pi: 3141592653589793238462643383279502884197169399375105820974944592307816406286208998628034825342117067
    char piDigits[] = "3141592653589793238462643383279502884197169399375105820974944592307816406286208998628034825342117067";
    const int piLength = 100;
    int longestMatch = 0;
    bool match;
    int currentMatch;

    // search - check every position that is 3 for longest match
    for (int i = 0; i < size; i++) {
        currentMatch = 0;
        match = true;
        if (buf[i] != '3' || (size - i) <= longestMatch) continue;
        int j = 0;
        for (; j + 3 < piLength && (i + j + 3) < size; j += 4) {

            if (buf[i + j] == piDigits[j]) {
                currentMatch++;
            }
            else {
                match = false;
                break;
            }

            if (buf[i + j + 1] == piDigits[j + 1]) {
                currentMatch++;
            }
            else {
                match = false;
                break;
            }

            if (buf[i + j + 2] == piDigits[j + 2]) {
                currentMatch++;
            }
            else {
                match = false;
                break;
            }

            if (buf[i + j + 3] == piDigits[j + 3]) {
                currentMatch++;
            }
            else {
                match = false;
                break;
            }
        }
        // Handle the remaining 0-3 characters
        if (match) {
            for (; j < piLength && (i + j) < size; j++) {

                if (buf[i + j] != piDigits[j]) {
                    break;
                }

                currentMatch++;
            }
        }


        /*
        // Check how many consecutive pi digits match starting at position i which is a three
        for (int j = 0; j < piLength && (i + j) < size; j++) {
            if (buf[i + j] == piDigits[j]) {
                currentMatch++;
            }
            else {
                break;
            }
        }
        */
        
        // Update longest match found so far
        if (currentMatch > longestMatch) {
            longestMatch = currentMatch;
        }        
    }
    return longestMatch;
}

// Find the position with highest Hamming match to 100 digits of pi
// Hamming match = count of positions where characters match (ignores mismatches in between)
void findBestHammingMatch(char* buf, int size) {
    char piDigits[] = "3141592653589793238462643383279502884197169399375105820974944592307816406286208998628034825342117067";
    int piLength = 100;
    
    int bestIndex = -1;
    int bestHammingScore = 0;
    
    // Check every possible starting position in buffer
    for (int i = 0; i <= size - piLength; i++) {
        int hammingScore = 0;
        if (buf[i] != '3' || (size - i) <= bestHammingScore) continue;
        // Count matching characters at each position (Hamming similarity)
        for (int j = 0; j < piLength; j++) {
            if (buf[i + j] == piDigits[j]) {
                hammingScore++;
            }
        }
        
        // Track the best match
        if (hammingScore > bestHammingScore) {
            bestHammingScore = hammingScore;
            bestIndex = i;
        }
    }
    
    // Print results
    printf("=== Best Hamming Match to Pi (100 digits) ===\n");
    printf("Best index: %d\n", bestIndex);
    printf("Hamming score: %d/100 matches\n", bestHammingScore);
    
    if (bestIndex >= 0) {
        // Print character-by-character comparison
        printf("Character-by-character comparison:\n");
        printf("Pi:  ");
        for (int j = 0; j < piLength; j++) {
            printf("%c", piDigits[j]);
        }
        printf("\n");
        
        printf("Buf: ");
        for (int j = 0; j < piLength; j++) {
            printf("%c", buf[bestIndex + j]);
        }
        printf("\n");
        
        printf("     ");
        for (int j = 0; j < piLength; j++) {
            if (buf[bestIndex + j] == piDigits[j]) {
                printf("^");  // Match
            } else {
                printf(" ");  // Mismatch
            }
        }
        printf("\n");
    }
}

// Counts characters at addresses divisible by 1000 (huge stride = cache miss every access)
void analyzeAtSparseAddresses(char* buf, int size) {
    int count3 = 0;        // How many times '3' appears at index % 1000 == 0
    int vowelCount = 0;    // Vowels at those positions
    int digitCount = 0;    // Digits at those positions
    int positionsChecked = 0;
    
    // Jump by 1000 each time - this is TERRIBLE for cache!
    // Each access is ~1000 bytes apart, far exceeding cache line size (64 bytes)
    // Every single access will likely be a cache miss
    for (int i = 0; i < size; i += 1000) {
        char c = buf[i];
        positionsChecked++;
        
        // Count '3' at these sparse positions
        if (c == '3') {
            count3++;
        }
        
        // Also count vowels and digits for comparison
        if (isVowel(c)) {
            vowelCount++;
        }
        if (isDigit(c)) {
            digitCount++;
        }
    }
    
    printf("Positions checked: %d\n", positionsChecked);
    printf("Count of '3' at addresses divisible by 1000: %d\n", count3);
    printf("Vowels at sparse addresses: %d\n", vowelCount);
    printf("Digits at sparse addresses: %d\n", digitCount);
}

int countVowels(char* buf, int size) {
    // Reset counts
    for (int i = 0; i < 26; i++) {
        letterCounts[i] = 0;
    }
    for (int i = 0; i < 10; i++) {
        digitCounts[i] = 0;
    }
    
    int vowelCount = 0;
    
    // pi digits check - find longest matching substring
    int longestPiMatch = findLongestPiMatch(buf, size);
    printf("Longest pi digit match found: %d characters\n", longestPiMatch);
    
    // Find best Hamming match to pi digits
    findBestHammingMatch(buf, size);
    
    // analysis - counts '3' at sparse addresses
    analyzeAtSparseAddresses(buf, size);
    
    for (int i = 0; i < size; i++) {
        char c = buf[i];
        
        // Count this character
        countCharacter(c);
        
        // Check if vowel
        if (isVowel(c)) {
            vowelCount++;
        }
    }
    
    return vowelCount;
}

// Getter functions for statistics

int* getLetterCounts() {
    return letterCounts;
}

int* getDigitCounts() {
    return digitCounts;
}

void printAllStats(int vowelCount) {
    printf("Vowel count: %d, Letters: [", vowelCount);
    
    bool first = true;
    for (int i = 0; i < 26; i++) {
        if (letterCounts[i] > 0) {
            if (!first) printf(", ");
            printf("(%c,%d)", 'a' + i, letterCounts[i]);
            first = false;
        }
    }
    
    printf("], Digits: [");
    first = true;
    for (int i = 0; i < 10; i++) {
        if (digitCounts[i] > 0) {
            if (!first) printf(", ");
            printf("(%d,%d)", i, digitCounts[i]);
            first = false;
        }
    }
    printf("]\n");
}
