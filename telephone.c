#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SIZE 10

typedef struct {
    char name[30];
    long long phone;
} Client;

Client hashTable[SIZE];

void initHash() {
    for (int i = 0; i < SIZE; i++)
        strcpy(hashTable[i].name, "NULL");
}

int hashFunction(char *name) {
    int sum = 0;
    for (int i = 0; name[i] != '\0'; i++)
        sum += name[i];
    return sum % SIZE;
}

int hash2(char *name) {
    int sum = 0;
    for (int i = 0; name[i] != '\0'; i++)
        sum += name[i];
    return 7 - (sum % 7);
}

void insertLinear(char *name, long long phone) {
    int key = hashFunction(name);
    int i = 0;

    while (strcmp(hashTable[(key + i) % SIZE].name, "NULL") != 0 && i < SIZE)
        i++;

    if (i == SIZE)
        printf("Hash table full (Linear Probing)\n");
    else {
        strcpy(hashTable[(key + i) % SIZE].name, name);
        hashTable[(key + i) % SIZE].phone = phone;
    }
}

void insertQuadratic(char *name, long long phone) {
    int key = hashFunction(name);
    int i = 0;

    while (strcmp(hashTable[(key + i * i) % SIZE].name, "NULL") != 0 && i < SIZE)
        i++;

    if (i == SIZE)
        printf("Hash table full (Quadratic Probing)\n");
    else {
        strcpy(hashTable[(key + i * i) % SIZE].name, name);
        hashTable[(key + i * i) % SIZE].phone = phone;
    }
}

void insertDouble(char *name, long long phone) {
    int key1 = hashFunction(name);
    int key2 = hash2(name);
    int i = 0;

    while (strcmp(hashTable[(key1 + i * key2) % SIZE].name, "NULL") != 0 && i < SIZE)
        i++;

    if (i == SIZE)
        printf("Hash table full (Double Hashing)\n");
    else {
        strcpy(hashTable[(key1 + i * key2) % SIZE].name, name);
        hashTable[(key1 + i * key2) % SIZE].phone = phone;
    }
}

void search(char *name) {
    int found = 0;
    for (int i = 0; i < SIZE; i++) {
        if (strcmp(hashTable[i].name, name) == 0) {
            printf("Client: %s, Phone: %lld found at index %d\n", hashTable[i].name, hashTable[i].phone, i);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Client not found\n");
}

void display() {
    printf("\nIndex\tName\t\tPhone\n");
    printf("--------------------------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d\t%s\t\t%lld\n", i, hashTable[i].name, hashTable[i].phone);
    }
}

int main() {
    int choice, n;
    char name[30];
    long long phone;

    printf("---- Telephone Book Hash Table ----\n");
    printf("1. Linear Probing\n2. Quadratic Probing\n3. Double Hashing\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    initHash();

    printf("Enter number of clients: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nEnter name: ");
        scanf("%s", name);
        printf("Enter phone number: ");
        scanf("%lld", &phone);

        if (choice == 1)
            insertLinear(name, phone);
        else if (choice == 2)
            insertQuadratic(name, phone);
        else if (choice == 3)
            insertDouble(name, phone);
        else {
            printf("Invalid choice!\n");
            return 0;
        }
    }

    display();

    printf("\nEnter name to search: ");
    scanf("%s", name);
    search(name);

    return 0;
}
