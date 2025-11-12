#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 512

// Function Prototypes
void caesarCipher(char *text, int shift);
void clearInputBuffer();

int main() {
    char text[MAX_LEN];
    int shift, choice;

    printf("--- Caesar Cipher Tool ---\n");
    printf("1. Encrypt a message\n");
    printf("2. Decrypt a message\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Invalid choice. Please run again and enter 1 or 2.\n");
        return 1;
    }
    clearInputBuffer(); // Consume the rest of the line

    printf("Enter the message (up to %d characters):\n", MAX_LEN - 1);
    fgets(text, MAX_LEN, stdin);
    text[strcspn(text, "\n")] = 0; // Remove trailing newline

    printf("Enter the shift key (1-25): ");
    if (scanf("%d", &shift) != 1 || shift < 1 || shift > 25) {
        printf("Invalid shift key. Please enter a number between 1 and 25.\n");
        return 1;
    }

    // For decryption, we simply shift in the opposite direction
    if (choice == 2) {
        shift = -shift;
    }

    caesarCipher(text, shift);

    printf("\n--- Result ---\n");
    printf("%s\n", text);
    printf("--------------\n");

    return 0;
}

// Clears the standard input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Encrypts or decrypts the text in-place
void caesarCipher(char *text, int shift) {
    for (int i = 0; text[i] != '\0'; i++) {
        char ch = text[i];

        // Process only alphabetic characters
        if (isalpha(ch)) {
            char base = isupper(ch) ? 'A' : 'a';
            // The magic formula:
            // 1. Convert char to 0-25 range (ch - base)
            // 2. Add the shift
            // 3. Add 26 and take modulo 26 to handle negative shifts (for decryption)
            // 4. Convert back to ASCII character by adding the base
            text[i] = (ch - base + shift + 26) % 26 + base;
        }
        // Non-alphabetic characters are left unchanged
    }
}