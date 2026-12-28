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
    int piLength = 100;
    int longestMatch = 0;
    int currentMatch;

    // search - check every position that is 3 for longest match
    for (int i = 0; i < size; i++) {
        currentMatch = 0;
        if (buf[i] != '3' || (size - i) <= longestMatch) continue;

        int currentMatch = 1;

        // If fewer than 100 characters remain, use a regular loop
        // to avoid accessing memory outside the buffer.
        if (size - i >= 100) {

            // Unrolled comparisons (positions 1-99)

            if (buf[i + 1] != piDigits[1]) goto match_done; currentMatch++;
            if (buf[i + 2] != piDigits[2]) goto match_done; currentMatch++;
            if (buf[i + 3] != piDigits[3]) goto match_done; currentMatch++;
            if (buf[i + 4] != piDigits[4]) goto match_done; currentMatch++;
            if (buf[i + 5] != piDigits[5]) goto match_done; currentMatch++;
            if (buf[i + 6] != piDigits[6]) goto match_done; currentMatch++;
            if (buf[i + 7] != piDigits[7]) goto match_done; currentMatch++;
            if (buf[i + 8] != piDigits[8]) goto match_done; currentMatch++;
            if (buf[i + 9] != piDigits[9]) goto match_done; currentMatch++;
            if (buf[i + 10] != piDigits[10]) goto match_done; currentMatch++;
            if (buf[i + 11] != piDigits[11]) goto match_done; currentMatch++;
            if (buf[i + 12] != piDigits[12]) goto match_done; currentMatch++;
            if (buf[i + 13] != piDigits[13]) goto match_done; currentMatch++;
            if (buf[i + 14] != piDigits[14]) goto match_done; currentMatch++;
            if (buf[i + 15] != piDigits[15]) goto match_done; currentMatch++;
            if (buf[i + 16] != piDigits[16]) goto match_done; currentMatch++;
            if (buf[i + 17] != piDigits[17]) goto match_done; currentMatch++;
            if (buf[i + 18] != piDigits[18]) goto match_done; currentMatch++;
            if (buf[i + 19] != piDigits[19]) goto match_done; currentMatch++;
            if (buf[i + 20] != piDigits[20]) goto match_done; currentMatch++;
            if (buf[i + 21] != piDigits[21]) goto match_done; currentMatch++;
            if (buf[i + 22] != piDigits[22]) goto match_done; currentMatch++;
            if (buf[i + 23] != piDigits[23]) goto match_done; currentMatch++;
            if (buf[i + 24] != piDigits[24]) goto match_done; currentMatch++;
            if (buf[i + 25] != piDigits[25]) goto match_done; currentMatch++;
            if (buf[i + 26] != piDigits[26]) goto match_done; currentMatch++;
            if (buf[i + 27] != piDigits[27]) goto match_done; currentMatch++;
            if (buf[i + 28] != piDigits[28]) goto match_done; currentMatch++;
            if (buf[i + 29] != piDigits[29]) goto match_done; currentMatch++;
            if (buf[i + 30] != piDigits[30]) goto match_done; currentMatch++;
            if (buf[i + 31] != piDigits[31]) goto match_done; currentMatch++;
            if (buf[i + 32] != piDigits[32]) goto match_done; currentMatch++;
            if (buf[i + 33] != piDigits[33]) goto match_done; currentMatch++;
            if (buf[i + 34] != piDigits[34]) goto match_done; currentMatch++;
            if (buf[i + 35] != piDigits[35]) goto match_done; currentMatch++;
            if (buf[i + 36] != piDigits[36]) goto match_done; currentMatch++;
            if (buf[i + 37] != piDigits[37]) goto match_done; currentMatch++;
            if (buf[i + 38] != piDigits[38]) goto match_done; currentMatch++;
            if (buf[i + 39] != piDigits[39]) goto match_done; currentMatch++;
            if (buf[i + 40] != piDigits[40]) goto match_done; currentMatch++;
            if (buf[i + 41] != piDigits[41]) goto match_done; currentMatch++;
            if (buf[i + 42] != piDigits[42]) goto match_done; currentMatch++;
            if (buf[i + 43] != piDigits[43]) goto match_done; currentMatch++;
            if (buf[i + 44] != piDigits[44]) goto match_done; currentMatch++;
            if (buf[i + 45] != piDigits[45]) goto match_done; currentMatch++;
            if (buf[i + 46] != piDigits[46]) goto match_done; currentMatch++;
            if (buf[i + 47] != piDigits[47]) goto match_done; currentMatch++;
            if (buf[i + 48] != piDigits[48]) goto match_done; currentMatch++;
            if (buf[i + 49] != piDigits[49]) goto match_done; currentMatch++;
            if (buf[i + 50] != piDigits[50]) goto match_done; currentMatch++;
            if (buf[i + 51] != piDigits[51]) goto match_done; currentMatch++;
            if (buf[i + 52] != piDigits[52]) goto match_done; currentMatch++;
            if (buf[i + 53] != piDigits[53]) goto match_done; currentMatch++;
            if (buf[i + 54] != piDigits[54]) goto match_done; currentMatch++;
            if (buf[i + 55] != piDigits[55]) goto match_done; currentMatch++;
            if (buf[i + 56] != piDigits[56]) goto match_done; currentMatch++;
            if (buf[i + 57] != piDigits[57]) goto match_done; currentMatch++;
            if (buf[i + 58] != piDigits[58]) goto match_done; currentMatch++;
            if (buf[i + 59] != piDigits[59]) goto match_done; currentMatch++;
            if (buf[i + 60] != piDigits[60]) goto match_done; currentMatch++;
            if (buf[i + 61] != piDigits[61]) goto match_done; currentMatch++;
            if (buf[i + 62] != piDigits[62]) goto match_done; currentMatch++;
            if (buf[i + 63] != piDigits[63]) goto match_done; currentMatch++;
            if (buf[i + 64] != piDigits[64]) goto match_done; currentMatch++;
            if (buf[i + 65] != piDigits[65]) goto match_done; currentMatch++;
            if (buf[i + 66] != piDigits[66]) goto match_done; currentMatch++;
            if (buf[i + 67] != piDigits[67]) goto match_done; currentMatch++;
            if (buf[i + 68] != piDigits[68]) goto match_done; currentMatch++;
            if (buf[i + 69] != piDigits[69]) goto match_done; currentMatch++;
            if (buf[i + 70] != piDigits[70]) goto match_done; currentMatch++;
            if (buf[i + 71] != piDigits[71]) goto match_done; currentMatch++;
            if (buf[i + 72] != piDigits[72]) goto match_done; currentMatch++;
            if (buf[i + 73] != piDigits[73]) goto match_done; currentMatch++;
            if (buf[i + 74] != piDigits[74]) goto match_done; currentMatch++;
            if (buf[i + 75] != piDigits[75]) goto match_done; currentMatch++;
            if (buf[i + 76] != piDigits[76]) goto match_done; currentMatch++;
            if (buf[i + 77] != piDigits[77]) goto match_done; currentMatch++;
            if (buf[i + 78] != piDigits[78]) goto match_done; currentMatch++;
            if (buf[i + 79] != piDigits[79]) goto match_done; currentMatch++;
            if (buf[i + 80] != piDigits[80]) goto match_done; currentMatch++;
            if (buf[i + 81] != piDigits[81]) goto match_done; currentMatch++;
            if (buf[i + 82] != piDigits[82]) goto match_done; currentMatch++;
            if (buf[i + 83] != piDigits[83]) goto match_done; currentMatch++;
            if (buf[i + 84] != piDigits[84]) goto match_done; currentMatch++;
            if (buf[i + 85] != piDigits[85]) goto match_done; currentMatch++;
            if (buf[i + 86] != piDigits[86]) goto match_done; currentMatch++;
            if (buf[i + 87] != piDigits[87]) goto match_done; currentMatch++;
            if (buf[i + 88] != piDigits[88]) goto match_done; currentMatch++;
            if (buf[i + 89] != piDigits[89]) goto match_done; currentMatch++;
            if (buf[i + 90] != piDigits[90]) goto match_done; currentMatch++;
            if (buf[i + 91] != piDigits[91]) goto match_done; currentMatch++;
            if (buf[i + 92] != piDigits[92]) goto match_done; currentMatch++;
            if (buf[i + 93] != piDigits[93]) goto match_done; currentMatch++;
            if (buf[i + 94] != piDigits[94]) goto match_done; currentMatch++;
            if (buf[i + 95] != piDigits[95]) goto match_done; currentMatch++;
            if (buf[i + 96] != piDigits[96]) goto match_done; currentMatch++;
            if (buf[i + 97] != piDigits[97]) goto match_done; currentMatch++;
            if (buf[i + 98] != piDigits[98]) goto match_done; currentMatch++;
            if (buf[i + 99] != piDigits[99]) goto match_done; currentMatch++;

        } else {

            // Handle the last positions where fewer than 100
            // characters remain in the buffer.
            for (int j = 1; j < size - i; j++) {
                if (buf[i + j] != piDigits[j]) {
                    break;
                }
                currentMatch++;
            }
        }

match_done:

        if (currentMatch > longestMatch) {
            longestMatch = currentMatch;
        }
    }

    return longestMatch;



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
