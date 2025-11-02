#include <stdio.h>
#include <string.h>

void reverseString(char str[]) {
    int i = 0, j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void charToBinary(int n, int bin[]) {
    int i;
    for (i = 7; i >= 0; i--) {
        bin[i] = n % 2;
        n = n / 2;
    }
}

int binaryToChar(int bin[]) {
    int i, value = 0, power = 1;
    for (i = 7; i >= 0; i--) {
        value = value + (bin[i] * power);
        power = power * 2;
    }
    return value;
}

void toggleBitsManual(char str[]) {
    int i, bin[8];
    for (i = 0; str[i] != '\0'; i++) {
        charToBinary(str[i], bin);
        if (bin[6] == 0) bin[6] = 1; else bin[6] = 0;
        if (bin[3] == 0) bin[3] = 1; else bin[3] = 0;
        str[i] = binaryToChar(bin);
    }
}

void encodeMessage(char message[]) {
    reverseString(message);
    toggleBitsManual(message);
    printf("Encoded message: %s\n", message);
}

void decodeMessage(char message[]) {
    toggleBitsManual(message);
    reverseString(message);
    printf("Decoded message: %s\n", message);
}

int main() {
    char message[200];
    int choice;

    while (1) {
        printf("\n--- Message Encoder/Decoder ---\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Enter message to encode: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = '\0';
            encodeMessage(message);
        }
        else if (choice == 2) {
            printf("Enter message to decode: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = '\0';
            decodeMessage(message);
        }
        else if (choice == 3) {
            break;
        }
        else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
