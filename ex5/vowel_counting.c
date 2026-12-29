/* vowel_counting_original.c */
/* 123456789 Israel Israeli */

#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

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
    int hammingScore = 0;


    // Check every possible starting position in buffer
    for (int i = 0; i <= size - piLength; i++) {
        hammingScore = 0;

        //checks every pie digit in the sequence
        if (buf[i + 0] == '3') hammingScore++;
        if (buf[i + 1] == '1') hammingScore++;
        if (buf[i + 2] == '4') hammingScore++;
        if (buf[i + 3] == '1') hammingScore++;
        if (buf[i + 4] == '5') hammingScore++;
        if (buf[i + 5] == '9') hammingScore++;
        if (buf[i + 6] == '2') hammingScore++;
        if (buf[i + 7] == '6') hammingScore++;
        if (buf[i + 8] == '5') hammingScore++;
        if (buf[i + 9] == '3') hammingScore++;
        if (buf[i + 10] == '5') hammingScore++;
        if (buf[i + 11] == '8') hammingScore++;
        if (buf[i + 12] == '9') hammingScore++;
        if (buf[i + 13] == '7') hammingScore++;
        if (buf[i + 14] == '9') hammingScore++;
        if (buf[i + 15] == '3') hammingScore++;
        if (buf[i + 16] == '2') hammingScore++;
        if (buf[i + 17] == '3') hammingScore++;
        if (buf[i + 18] == '8') hammingScore++;
        if (buf[i + 19] == '4') hammingScore++;
        if (buf[i + 20] == '6') hammingScore++;
        if (buf[i + 21] == '2') hammingScore++;
        if (buf[i + 22] == '6') hammingScore++;
        if (buf[i + 23] == '4') hammingScore++;
        if (buf[i + 24] == '3') hammingScore++;
        if (buf[i + 25] == '3') hammingScore++;
        if (buf[i + 26] == '8') hammingScore++;
        if (buf[i + 27] == '3') hammingScore++;
        if (buf[i + 28] == '2') hammingScore++;
        if (buf[i + 29] == '7') hammingScore++;
        if (buf[i + 30] == '9') hammingScore++;
        if (buf[i + 31] == '5') hammingScore++;
        if (buf[i + 32] == '0') hammingScore++;
        if (buf[i + 33] == '2') hammingScore++;
        if (buf[i + 34] == '8') hammingScore++;
        if (buf[i + 35] == '8') hammingScore++;
        if (buf[i + 36] == '4') hammingScore++;
        if (buf[i + 37] == '1') hammingScore++;
        if (buf[i + 38] == '9') hammingScore++;
        if (buf[i + 39] == '7') hammingScore++;
        if (buf[i + 40] == '1') hammingScore++;
        if (buf[i + 41] == '6') hammingScore++;
        if (buf[i + 42] == '9') hammingScore++;
        if (buf[i + 43] == '3') hammingScore++;
        if (buf[i + 44] == '9') hammingScore++;
        if (buf[i + 45] == '9') hammingScore++;
        if (buf[i + 46] == '3') hammingScore++;
        if (buf[i + 47] == '7') hammingScore++;
        if (buf[i + 48] == '5') hammingScore++;
        if (buf[i + 49] == '1') hammingScore++;
        if (buf[i + 50] == '0') hammingScore++;
        if (buf[i + 51] == '5') hammingScore++;
        if (buf[i + 52] == '8') hammingScore++;
        if (buf[i + 53] == '2') hammingScore++;
        if (buf[i + 54] == '0') hammingScore++;
        if (buf[i + 55] == '9') hammingScore++;
        if (buf[i + 56] == '7') hammingScore++;
        if (buf[i + 57] == '4') hammingScore++;
        if (buf[i + 58] == '9') hammingScore++;
        if (buf[i + 59] == '4') hammingScore++;
        if (buf[i + 60] == '4') hammingScore++;
        if (buf[i + 61] == '5') hammingScore++;
        if (buf[i + 62] == '9') hammingScore++;
        if (buf[i + 63] == '2') hammingScore++;
        if (buf[i + 64] == '3') hammingScore++;
        if (buf[i + 65] == '0') hammingScore++;
        if (buf[i + 66] == '7') hammingScore++;
        if (buf[i + 67] == '8') hammingScore++;
        if (buf[i + 68] == '1') hammingScore++;
        if (buf[i + 69] == '6') hammingScore++;
        if (buf[i + 70] == '4') hammingScore++;
        if (buf[i + 71] == '0') hammingScore++;
        if (buf[i + 72] == '6') hammingScore++;
        if (buf[i + 73] == '2') hammingScore++;
        if (buf[i + 74] == '8') hammingScore++;
        if (buf[i + 75] == '6') hammingScore++;
        if (buf[i + 76] == '2') hammingScore++;
        if (buf[i + 77] == '0') hammingScore++;
        if (buf[i + 78] == '8') hammingScore++;
        if (buf[i + 79] == '9') hammingScore++;
        if (buf[i + 80] == '9') hammingScore++;
        if (buf[i + 81] == '8') hammingScore++;
        if (buf[i + 82] == '6') hammingScore++;
        if (buf[i + 83] == '2') hammingScore++;
        if (buf[i + 84] == '8') hammingScore++;
        if (buf[i + 85] == '0') hammingScore++;
        if (buf[i + 86] == '3') hammingScore++;
        if (buf[i + 87] == '4') hammingScore++;
        if (buf[i + 88] == '8') hammingScore++;
        if (buf[i + 89] == '2') hammingScore++;
        if (buf[i + 90] == '5') hammingScore++;
        if (buf[i + 91] == '3') hammingScore++;
        if (buf[i + 92] == '4') hammingScore++;
        if (buf[i + 93] == '2') hammingScore++;
        if (buf[i + 94] == '1') hammingScore++;
        if (buf[i + 95] == '1') hammingScore++;
        if (buf[i + 96] == '7') hammingScore++;
        if (buf[i + 97] == '0') hammingScore++;
        if (buf[i + 98] == '6') hammingScore++;
        if (buf[i + 99] == '7') hammingScore++;
        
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
        printf("Pi:  %s\n", piDigits);
        
        printf("Buf: ");
        printf("%c", buf[bestIndex + 0]);
        printf("%c", buf[bestIndex + 1]);
        printf("%c", buf[bestIndex + 2]);
        printf("%c", buf[bestIndex + 3]);
        printf("%c", buf[bestIndex + 4]);
        printf("%c", buf[bestIndex + 5]);
        printf("%c", buf[bestIndex + 6]);
        printf("%c", buf[bestIndex + 7]);
        printf("%c", buf[bestIndex + 8]);
        printf("%c", buf[bestIndex + 9]);
        printf("%c", buf[bestIndex + 10]);
        printf("%c", buf[bestIndex + 11]);
        printf("%c", buf[bestIndex + 12]);
        printf("%c", buf[bestIndex + 13]);
        printf("%c", buf[bestIndex + 14]);
        printf("%c", buf[bestIndex + 15]);
        printf("%c", buf[bestIndex + 16]);
        printf("%c", buf[bestIndex + 17]);
        printf("%c", buf[bestIndex + 18]);
        printf("%c", buf[bestIndex + 19]);
        printf("%c", buf[bestIndex + 20]);
        printf("%c", buf[bestIndex + 21]);
        printf("%c", buf[bestIndex + 22]);
        printf("%c", buf[bestIndex + 23]);
        printf("%c", buf[bestIndex + 24]);
        printf("%c", buf[bestIndex + 25]);
        printf("%c", buf[bestIndex + 26]);
        printf("%c", buf[bestIndex + 27]);
        printf("%c", buf[bestIndex + 28]);
        printf("%c", buf[bestIndex + 29]);
        printf("%c", buf[bestIndex + 30]);
        printf("%c", buf[bestIndex + 31]);
        printf("%c", buf[bestIndex + 32]);
        printf("%c", buf[bestIndex + 33]);
        printf("%c", buf[bestIndex + 34]);
        printf("%c", buf[bestIndex + 35]);
        printf("%c", buf[bestIndex + 36]);
        printf("%c", buf[bestIndex + 37]);
        printf("%c", buf[bestIndex + 38]);
        printf("%c", buf[bestIndex + 39]);
        printf("%c", buf[bestIndex + 40]);
        printf("%c", buf[bestIndex + 41]);
        printf("%c", buf[bestIndex + 42]);
        printf("%c", buf[bestIndex + 43]);
        printf("%c", buf[bestIndex + 44]);
        printf("%c", buf[bestIndex + 45]);
        printf("%c", buf[bestIndex + 46]);
        printf("%c", buf[bestIndex + 47]);
        printf("%c", buf[bestIndex + 48]);
        printf("%c", buf[bestIndex + 49]);
        printf("%c", buf[bestIndex + 50]);
        printf("%c", buf[bestIndex + 51]);
        printf("%c", buf[bestIndex + 52]);
        printf("%c", buf[bestIndex + 53]);
        printf("%c", buf[bestIndex + 54]);
        printf("%c", buf[bestIndex + 55]);
        printf("%c", buf[bestIndex + 56]);
        printf("%c", buf[bestIndex + 57]);
        printf("%c", buf[bestIndex + 58]);
        printf("%c", buf[bestIndex + 59]);
        printf("%c", buf[bestIndex + 60]);
        printf("%c", buf[bestIndex + 61]);
        printf("%c", buf[bestIndex + 62]);
        printf("%c", buf[bestIndex + 63]);
        printf("%c", buf[bestIndex + 64]);
        printf("%c", buf[bestIndex + 65]);
        printf("%c", buf[bestIndex + 66]);
        printf("%c", buf[bestIndex + 67]);
        printf("%c", buf[bestIndex + 68]);
        printf("%c", buf[bestIndex + 69]);
        printf("%c", buf[bestIndex + 70]);
        printf("%c", buf[bestIndex + 71]);
        printf("%c", buf[bestIndex + 72]);
        printf("%c", buf[bestIndex + 73]);
        printf("%c", buf[bestIndex + 74]);
        printf("%c", buf[bestIndex + 75]);
        printf("%c", buf[bestIndex + 76]);
        printf("%c", buf[bestIndex + 77]);
        printf("%c", buf[bestIndex + 78]);
        printf("%c", buf[bestIndex + 79]);
        printf("%c", buf[bestIndex + 80]);
        printf("%c", buf[bestIndex + 81]);
        printf("%c", buf[bestIndex + 82]);
        printf("%c", buf[bestIndex + 83]);
        printf("%c", buf[bestIndex + 84]);
        printf("%c", buf[bestIndex + 85]);
        printf("%c", buf[bestIndex + 86]);
        printf("%c", buf[bestIndex + 87]);
        printf("%c", buf[bestIndex + 88]);
        printf("%c", buf[bestIndex + 89]);
        printf("%c", buf[bestIndex + 90]);
        printf("%c", buf[bestIndex + 91]);
        printf("%c", buf[bestIndex + 92]);
        printf("%c", buf[bestIndex + 93]);
        printf("%c", buf[bestIndex + 94]);
        printf("%c", buf[bestIndex + 95]);
        printf("%c", buf[bestIndex + 96]);
        printf("%c", buf[bestIndex + 97]);
        printf("%c", buf[bestIndex + 98]);
        printf("%c", buf[bestIndex + 99]);
        printf("\n");
        
        printf("     ");
        if (buf[bestIndex + 0] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 1] == '1') printf("^"); else printf(" ");
        if (buf[bestIndex + 2] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 3] == '1') printf("^"); else printf(" ");
        if (buf[bestIndex + 4] == '5') printf("^"); else printf(" ");
        if (buf[bestIndex + 5] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 6] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 7] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 8] == '5') printf("^"); else printf(" ");
        if (buf[bestIndex + 9] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 10] == '5') printf("^"); else printf(" ");
        if (buf[bestIndex + 11] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 12] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 13] == '7') printf("^"); else printf(" ");
        if (buf[bestIndex + 14] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 15] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 16] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 17] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 18] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 19] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 20] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 21] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 22] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 23] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 24] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 25] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 26] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 27] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 28] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 29] == '7') printf("^"); else printf(" ");
        if (buf[bestIndex + 30] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 31] == '5') printf("^"); else printf(" ");
        if (buf[bestIndex + 32] == '0') printf("^"); else printf(" ");
        if (buf[bestIndex + 33] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 34] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 35] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 36] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 37] == '1') printf("^"); else printf(" ");
        if (buf[bestIndex + 38] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 39] == '7') printf("^"); else printf(" ");
        if (buf[bestIndex + 40] == '1') printf("^"); else printf(" ");
        if (buf[bestIndex + 41] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 42] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 43] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 44] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 45] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 46] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 47] == '7') printf("^"); else printf(" ");
        if (buf[bestIndex + 48] == '5') printf("^"); else printf(" ");
        if (buf[bestIndex + 49] == '1') printf("^"); else printf(" ");
        if (buf[bestIndex + 50] == '0') printf("^"); else printf(" ");
        if (buf[bestIndex + 51] == '5') printf("^"); else printf(" ");
        if (buf[bestIndex + 52] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 53] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 54] == '0') printf("^"); else printf(" ");
        if (buf[bestIndex + 55] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 56] == '7') printf("^"); else printf(" ");
        if (buf[bestIndex + 57] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 58] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 59] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 60] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 61] == '5') printf("^"); else printf(" ");
        if (buf[bestIndex + 62] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 63] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 64] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 65] == '0') printf("^"); else printf(" ");
        if (buf[bestIndex + 66] == '7') printf("^"); else printf(" ");
        if (buf[bestIndex + 67] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 68] == '1') printf("^"); else printf(" ");
        if (buf[bestIndex + 69] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 70] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 71] == '0') printf("^"); else printf(" ");
        if (buf[bestIndex + 72] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 73] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 74] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 75] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 76] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 77] == '0') printf("^"); else printf(" ");
        if (buf[bestIndex + 78] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 79] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 80] == '9') printf("^"); else printf(" ");
        if (buf[bestIndex + 81] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 82] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 83] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 84] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 85] == '0') printf("^"); else printf(" ");
        if (buf[bestIndex + 86] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 87] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 88] == '8') printf("^"); else printf(" ");
        if (buf[bestIndex + 89] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 90] == '5') printf("^"); else printf(" ");
        if (buf[bestIndex + 91] == '3') printf("^"); else printf(" ");
        if (buf[bestIndex + 92] == '4') printf("^"); else printf(" ");
        if (buf[bestIndex + 93] == '2') printf("^"); else printf(" ");
        if (buf[bestIndex + 94] == '1') printf("^"); else printf(" ");
        if (buf[bestIndex + 95] == '1') printf("^"); else printf(" ");
        if (buf[bestIndex + 96] == '7') printf("^"); else printf(" ");
        if (buf[bestIndex + 97] == '0') printf("^"); else printf(" ");
        if (buf[bestIndex + 98] == '6') printf("^"); else printf(" ");
        if (buf[bestIndex + 99] == '7') printf("^"); else printf(" ");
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
    letterCounts[0] = 0;
    letterCounts[1] = 0;
    letterCounts[2] = 0;
    letterCounts[3] = 0;
    letterCounts[4] = 0;
    letterCounts[5] = 0;
    letterCounts[6] = 0;
    letterCounts[7] = 0;
    letterCounts[8] = 0;
    letterCounts[9] = 0;
    letterCounts[10] = 0;
    letterCounts[11] = 0;
    letterCounts[12] = 0;
    letterCounts[13] = 0;
    letterCounts[14] = 0;
    letterCounts[15] = 0;
    letterCounts[16] = 0;
    letterCounts[17] = 0;
    letterCounts[18] = 0;
    letterCounts[19] = 0;
    letterCounts[20] = 0;
    letterCounts[21] = 0;
    letterCounts[22] = 0;
    letterCounts[23] = 0;
    letterCounts[24] = 0;
    letterCounts[25] = 0;
    digitCounts[0] = 0;
    digitCounts[1] = 0;
    digitCounts[2] = 0;
    digitCounts[3] = 0;
    digitCounts[4] = 0;
    digitCounts[5] = 0;
    digitCounts[6] = 0;
    digitCounts[7] = 0;
    digitCounts[8] = 0;
    digitCounts[9] = 0;
    
    int vowelCount = 0;
    int status;




    /*
    
        forking to four independent processes, each process does its own separate function,
        completely independet from other processes variables,
        and after ward wait for its child to terminate and exits.
    */
    
    
    int pid1 = fork();
/*
    if (pid1 == 0) {
        // child process 1


        int pid2 = fork();
        if (pid2 == 0) {
            // child process 2


            int pid3 = fork();
            if (pid3 == 0) {
                // child process 3

            // analysis - counts '3' at sparse addresses
            analyzeAtSparseAddresses(buf, size);
            exit(0);




            }

            // Find best Hamming match to pi digits
            findBestHammingMatch(buf, size);
            wait(&status);
            exit(0);
        }





        // pi digits check - find longest matching substring
        int longestPiMatch = findLongestPiMatch(buf, size);
        printf("Longest pi digit match found: %d characters\n", longestPiMatch);
        wait(&status);
        exit(0);








    }*/

    if (pid1 == 0) {
        // child process 1
        

        int pid2 = fork();
        if (pid2 == 0) {
            // child process 2


            int pid3 = fork();
            if (pid3 == 0) {
                // child process 3

                // pi digits check - find longest matching substring
                int longestPiMatch = findLongestPiMatch(buf, size);
                printf("Longest pi digit match found: %d characters\n", longestPiMatch);
                exit(0);
            }

            // Find best Hamming match to pi digits
            findBestHammingMatch(buf, size);
            wait(&status);
            exit(0);
        }


        // analysis - counts '3' at sparse addresses
        analyzeAtSparseAddresses(buf, size);
        wait(&status); 
        exit(0);
        
        /*
        // pi digits check - find longest matching substring
        int longestPiMatch = findLongestPiMatch(buf, size);
        printf("Longest pi digit match found: %d characters\n", longestPiMatch);

        // Find best Hamming match to pi digits
        findBestHammingMatch(buf, size);

        
        // analysis - counts '3' at sparse addresses
        analyzeAtSparseAddresses(buf, size);*/
    }

    char c;
    for (int i = 0; i < size; i++) {
        c = buf[i];
        
        // Count this character
        countCharacter(c);
        
        // Check if vowel
        if (isVowel(c)) {
            vowelCount++;
        }
    }

    wait(&status);
    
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
