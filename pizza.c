#include <stdio.h>
#include <stdlib.h>

#define MAX 5

typedef struct {
    int front, rear;
    int orders[MAX];
} Queue;

void initialize(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isFull(Queue *q) {
    return q->rear == MAX - 1;
}

int isEmpty(Queue *q) {
    return q->front == -1 || q->front > q->rear;
}

void addOrder(Queue *q, int orderID) {
    if (isFull(q)) {
        printf("Queue is full. Cannot add order %d\n", orderID);
        return;
    }
    if (q->front == -1) q->front = 0;
    q->rear++;
    q->orders[q->rear] = orderID;
    printf("Order %d added successfully.\n", orderID);
}

void serveOrder(Queue *q) {
    if (isEmpty(q)) {
        printf("No orders to serve.\n");
        return;
    }
    printf("Order %d served.\n", q->orders[q->front]);
    q->front++;
    if (q->front > q->rear)
        q->front = q->rear = -1;
}

void displayOrders(Queue *q) {
    if (isEmpty(q)) {
        printf("No pending orders.\n");
        return;
    }
    printf("Current Orders:\n");
    for (int i = q->front; i <= q->rear; i++)
        printf("Order %d\n", q->orders[i]);
}

int main() {
    Queue q;
    initialize(&q);
    int choice, orderID;
    do {
        printf("\n1. Add New Order\n2. Serve Next Order\n3. Display Pending Orders\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter Order ID: ");
                scanf("%d", &orderID);
                addOrder(&q, orderID);
                break;
            case 2:
                serveOrder(&q);
                break;
            case 3:
                displayOrders(&q);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}