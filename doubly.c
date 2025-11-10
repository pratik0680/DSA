#include <stdio.h>
#include <stdlib.h>

#define ROWS 10
#define SEATS 7
 
typedef struct Seat {
    int seatNum;        
    int status;       
    struct Seat *prev; 
    struct Seat *next;  
} Seat;

Seat *rowHeads[ROWS];   
Seat* createSeat(int seatNum, int status) {
    Seat* newSeat = (Seat*)malloc(sizeof(Seat));
    newSeat->seatNum = seatNum;
    newSeat->status = status;
    newSeat->prev = NULL;
    newSeat->next = NULL;
    return newSeat;
}


void insertSeat(int row, int seatNum, int status) {
    Seat* newSeat = createSeat(seatNum, status);
    if (rowHeads[row] == NULL) {
        rowHeads[row] = newSeat; 
    } else {
        Seat* temp = rowHeads[row];
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newSeat;
        newSeat->prev = temp;
    }
}

void initializeSeats() {
    for (int i = 0; i < ROWS; i++) {
        rowHeads[i] = NULL;
        for (int j = 0; j < SEATS; j++) {
            insertSeat(i, j + 1, 0); 
        }
    }
    rowHeads[0]->next->status = 1;                
    rowHeads[2]->next->next->next->status = 1;     
    rowHeads[5]->status = 1;            
    rowHeads[9]->next->next->status = 1;           
}


void displaySeats() {
    printf("\n===== CINEMAX SEAT LAYOUT =====\n");
    printf("0 = Available | 1 = Booked\n\n");

    for (int i = 0; i < ROWS; i++) {
        printf("Row %2d: ", i + 1);
        Seat* temp = rowHeads[i];
        while (temp != NULL) {
            printf("%d ", temp->status);
            temp = temp->next;
        }
        printf("\n");
    }
}

void showAvailableSeats() {
    printf("\n===== AVAILABLE SEATS =====\n");
    for (int i = 0; i < ROWS; i++) {
        printf("Row %2d: ", i + 1);
        Seat* temp = rowHeads[i];
        int found = 0;
        while (temp != NULL) {
            if (temp->status == 0) {
                printf("%d ", temp->seatNum);
                found = 1;
            }
            temp = temp->next;
        }
        if (!found)
            printf("No seats available");
        printf("\n");
    }
}


void bookSeat() {
    int row, seat;
    printf("\nEnter Row Number (1-10): ");
    scanf("%d", &row);
    printf("Enter Seat Number (1-7): ");
    scanf("%d", &seat);

    if (row < 1 || row > ROWS || seat < 1 || seat > SEATS) {
        printf("Invalid input!\n");
        return;
    }

    Seat* temp = rowHeads[row - 1];
    while (temp != NULL && temp->seatNum != seat)
        temp = temp->next;

    if (temp == NULL) {
        printf("Seat not found!\n");
        return;
    }

    if (temp->status == 1)
        printf(" Seat %d in Row %d is already booked.\n", seat, row);
    else {
        temp->status = 1;
        printf("Seat %d in Row %d booked successfully.\n", seat, row);
    }
}


void cancelSeat() {
    int row, seat;
    printf("\nEnter Row Number (1-10): ");
    scanf("%d", &row);
    printf("Enter Seat Number (1-7): ");
    scanf("%d", &seat);

    if (row < 1 || row > ROWS || seat < 1 || seat > SEATS) {
        printf("Invalid input!\n");
        return;
    }

    Seat* temp = rowHeads[row - 1];
    while (temp != NULL && temp->seatNum != seat)
        temp = temp->next;

    if (temp == NULL) {
        printf("Seat not found!\n");
        return;
    }

    if (temp->status == 0)
        printf(" Seat %d in Row %d is not booked.\n", seat, row);
    else {
        temp->status = 0;
        printf(" Booking for Seat %d in Row %d cancelled successfully.\n", seat, row);
    }
}

void cleanup() {
    for (int i = 0; i < ROWS; i++) {
        Seat* temp = rowHeads[i];
        while (temp != NULL) {
            Seat* next = temp->next;
            free(temp);
            temp = next;
        }
        rowHeads[i] = NULL;
    }
}


int main() {
    int choice;
    initializeSeats(); 

    do {
        printf("\n========= CINEMAX BOOKING SYSTEM =========\n");
        printf("1. Show Seat Layout (0/1)\n");
        printf("2. Show Available Seats\n");
        printf("3. Book a Seat\n");
        printf("4. Cancel a Booking\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displaySeats(); break;
            case 2: showAvailableSeats(); break;
            case 3: bookSeat(); break;
            case 4: cancelSeat(); break;
            case 5:
                cleanup();
                printf("Thank you for using Cinemax Booking System!\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 5);
    return 0;
}
