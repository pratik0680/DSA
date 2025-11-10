#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int prn;
    char name[50];
    struct Node *next;
};

struct Node* createNode(int prn, char name[]) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->prn = prn;
    strcpy(newNode->name, name);
    newNode->next = NULL;
    return newNode;
}

struct Node* addPresident(struct Node* head, int prn, char name[]) {
    struct Node* newNode = createNode(prn, name);
    newNode->next = head;
    printf("President added successfully.\n");
    return newNode;
}

struct Node* addSecretary(struct Node* head, int prn, char name[]) {
    struct Node* newNode = createNode(prn, name);
    if (head == NULL)
        return newNode;

    struct Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    printf("Secretary added successfully.\n");
    return head;
}

struct Node* addMember(struct Node* head, int prn, char name[]) {
    struct Node* newNode = createNode(prn, name);

    if (head == NULL) {
        printf("Please add President first.\n");
        return head;
    }

    struct Node* temp = head;
    while (temp->next != NULL && temp->next->next != NULL)
        temp = temp->next;

    newNode->next = temp->next;
    temp->next = newNode;
    printf("Member added successfully.\n");
    return head;
}

struct Node* deletePresident(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return head;
    }
    struct Node* temp = head;
    head = head->next;
    free(temp);
    printf("President removed.\n");
    return head;
}

struct Node* deleteSecretary(struct Node* head) {
    if (head == NULL || head->next == NULL) {
        printf("Not enough members to remove secretary.\n");
        return head;
    }

    struct Node* temp = head;
    while (temp->next->next != NULL)
        temp = temp->next;

    free(temp->next);
    temp->next = NULL;
    printf("Secretary removed.\n");
    return head;
}

struct Node* deleteMember(struct Node* head, int prn) {
    if (head == NULL) {
        printf("List is empty.\n");
        return head;
    }

    struct Node* temp = head;
    struct Node* prev = NULL;

    while (temp != NULL && temp->prn != prn) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Member not found.\n");
        return head;
    }

    if (prev != NULL) {
        prev->next = temp->next;
        free(temp);
        printf("Member deleted successfully.\n");
    }
    return head;
}

void display(struct Node* head) {
    struct Node* temp = head;
    if (head == NULL) {
        printf("No members in the club.\n");
        return;
    }

    printf("\n---- Pinnacle Club Members ----\n");
    while (temp != NULL) {
        printf("PRN: %d\tName: %s\n", temp->prn, temp->name);
        temp = temp->next;
    }
}

int countMembers(struct Node* head) {
    int count = 0;
    struct Node* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

struct Node* concatenate(struct Node* divA, struct Node* divB) {
    if (divA == NULL) return divB;
    struct Node* temp = divA;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = divB;
    return divA;
}

int main() {
    struct Node *divA = NULL, *divB = NULL;
    int choice, prn;
    char name[50];

    printf("---- Pinnacle Club Management ----\n");

    while (1) {
        printf("\n1. Add President\n2. Add Member\n3. Add Secretary\n4. Delete President\n5. Delete Member\n6. Delete Secretary\n7. Display Members\n8. Count Members\n9. Concatenate Division B\n10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter PRN and Name: ");
                scanf("%d %s", &prn, name);
                divA = addPresident(divA, prn, name);
                break;

            case 2:
                printf("Enter PRN and Name: ");
                scanf("%d %s", &prn, name);
                divA = addMember(divA, prn, name);
                break;

            case 3:
                printf("Enter PRN and Name: ");
                scanf("%d %s", &prn, name);
                divA = addSecretary(divA, prn, name);
                break;

            case 4:
                divA = deletePresident(divA);
                break;

            case 5:
                printf("Enter PRN to delete: ");
                scanf("%d", &prn);
                divA = deleteMember(divA, prn);
                break;

            case 6:
                divA = deleteSecretary(divA);
                break;

            case 7:
                display(divA);
                break;

            case 8:
                printf("Total Members: %d\n", countMembers(divA));
                break;

            case 9:
                printf("\nEnter members of Division B to concatenate (Enter -1 to stop):\n");
                while (1) {
                    printf("Enter PRN (or -1 to stop): ");
                    scanf("%d", &prn);
                    if (prn == -1) break;
                    printf("Enter Name: ");
                    scanf("%s", name);
                    divB = addMember(divB, prn, name);
                }
                divA = concatenate(divA, divB);
                printf("Divisions concatenated successfully.\n");
                break;

            case 10:
                printf("Exiting program.\n");
                exit(0);
                break;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}