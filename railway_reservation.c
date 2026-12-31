#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEATS 10
#define MAX_WAITING 100
#define NAME_LEN 50
#define JOURNEY_LEN 80

typedef struct {
    int passengerId;
    int bookingId;
    char name[NAME_LEN];
    char journey[JOURNEY_LEN];
} Passenger;

typedef struct {
    int occupied;
    Passenger passenger;
} Seat;

typedef struct WaitNode {
    Passenger passenger;
    struct WaitNode *next;
} WaitNode;

Seat seats[MAX_SEATS];
WaitNode *front = NULL, *rear = NULL;
int nextBookingId = 1001;
int waitingCount = 0;

int findVacantSeat(void) {
    int i;
    for (i = 0; i < MAX_SEATS; i++) {
        if (seats[i].occupied == 0)
            return i;
    }
    return -1;
}

int passengerExists(int id) {
    int i;
    WaitNode *temp;

    for (i = 0; i < MAX_SEATS; i++) {
        if (seats[i].occupied && seats[i].passenger.passengerId == id)
            return 1;
    }

    temp = front;
    while (temp != NULL) {
        if (temp->passenger.passengerId == id)
            return 1;
        temp = temp->next;
    }
    return 0;
}

void enqueue(Passenger p) {
    WaitNode *newNode;

    if (waitingCount >= MAX_WAITING) {
        printf("Waiting list is full.\n");
        return;
    }

    newNode = (WaitNode *)malloc(sizeof(WaitNode));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->passenger = p;
    newNode->next = NULL;

    if (rear == NULL)
        front = rear = newNode;
    else {
        rear->next = newNode;
        rear = newNode;
    }
    waitingCount++;
}

int dequeue(Passenger *p) {
    WaitNode *temp;

    if (front == NULL)
        return 0;

    temp = front;
    *p = temp->passenger;
    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(temp);
    waitingCount--;
    return 1;
}

void bookTicket(void) {
    Passenger p;
    int seatIndex;

    printf("Enter Passenger ID: ");
    scanf("%d", &p.passengerId);

    if (passengerExists(p.passengerId)) {
        printf("Passenger ID already exists.\n");
        return;
    }

    printf("Enter passenger name: ");
    scanf(" %49[^\n]", p.name);
    printf("Enter journey details: ");
    scanf(" %79[^\n]", p.journey);

    p.bookingId = nextBookingId++;
    seatIndex = findVacantSeat();

    if (seatIndex != -1) {
        seats[seatIndex].occupied = 1;
        seats[seatIndex].passenger = p;
        printf("Booking confirmed! Booking ID: %d\n", p.bookingId);
        printf("Allocated seat number: %d\n", seatIndex + 1);
    } else if (waitingCount < MAX_WAITING) {
        enqueue(p);
        printf("No seat available. Added to waiting list.\n");
        printf("Waiting-list position: %d\n", waitingCount);
        printf("Booking reference: %d\n", p.bookingId);
    } else {
        printf("No seats and waiting list is full.\n");
    }
}

void cancelTicket(void) {
    int id, i, found = 0;
    Passenger promoted;

    printf("Enter Passenger ID to cancel: ");
    scanf("%d", &id);

    for (i = 0; i < MAX_SEATS; i++) {
        if (seats[i].occupied && seats[i].passenger.passengerId == id) {
            found = 1;
            seats[i].occupied = 0;
            printf("Booking %d cancelled.\n", seats[i].passenger.bookingId);

            if (dequeue(&promoted)) {
                seats[i].occupied = 1;
                seats[i].passenger = promoted;
                printf("Waiting passenger %s (ID %d) has been confirmed.\n",
                       promoted.name, promoted.passengerId);
                printf("Allocated seat number: %d\n", i + 1);
            } else {
                printf("Seat number %d is now vacant.\n", i + 1);
            }
            break;
        }
    }

    if (!found)
        printf("Invalid ID: no confirmed booking found.\n");
}

void displayConfirmed(void) {
    int i, count = 0;

    printf("\n--- CONFIRMED PASSENGERS ---\n");
    for (i = 0; i < MAX_SEATS; i++) {
        if (seats[i].occupied) {
            Passenger p = seats[i].passenger;
            printf("Seat: %d | Passenger ID: %d | Booking ID: %d | Name: %s | Journey: %s\n",
                   i + 1, p.passengerId, p.bookingId, p.name, p.journey);
            count++;
        }
    }
    if (count == 0)
        printf("No confirmed passengers.\n");
}

void displayVacantSeats(void) {
    int i, count = 0;

    printf("\n--- VACANT SEATS ---\n");
    for (i = 0; i < MAX_SEATS; i++) {
        if (!seats[i].occupied) {
            printf("%d ", i + 1);
            count++;
        }
    }
    if (count == 0)
        printf("No vacant seats");
    printf("\nTotal vacant seats: %d\n", count);
}

void displayWaiting(void) {
    WaitNode *temp = front;
    int position = 1;

    printf("\n--- WAITING LIST (FIFO) ---\n");
    if (temp == NULL) {
        printf("Waiting list is empty.\n");
        return;
    }

    while (temp != NULL) {
        Passenger p = temp->passenger;
        printf("%d. Passenger ID: %d | Booking ID: %d | Name: %s | Journey: %s\n",
               position++, p.passengerId, p.bookingId, p.name, p.journey);
        temp = temp->next;
    }
}

void displayAll(void) {
    displayConfirmed();
    displayVacantSeats();
    displayWaiting();
}

void initialize(void) {
    int i;
    for (i = 0; i < MAX_SEATS; i++)
        seats[i].occupied = 0;
}

void freeWaitingList(void) {
    Passenger unused;
    while (dequeue(&unused)) {
        /* Release all dynamically allocated queue nodes. */
    }
}

int main(void) {
    int choice;
    initialize();

    do {
        printf("\n===== RAILWAY RESERVATION SYSTEM =====\n");
        printf("1. Book ticket\n");
        printf("2. Cancel ticket\n");
        printf("3. Display all details\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: bookTicket(); break;
            case 2: cancelTicket(); break;
            case 3: displayAll(); break;
            case 4:
                freeWaitingList();
                printf("Thank you. Program terminated.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}
