/*
 * Railway Reservation and Waiting List System
 * Language : C (console based, no GUI)
 * DSA used : Queue (booking requests), Linked List (confirmed tickets),
 *            Circular Queue (waiting list)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEATS 5      /* total confirmed seats in the train   */
#define MAX_WAITING 5    /* total places in the waiting list     */
#define NAME_LEN 50

/* ---------- Passenger data ---------- */
typedef struct {
    int pnr;
    char name[NAME_LEN];
    int age;
} Passenger;

/* ---------- 1. Linked list: confirmed tickets ---------- */
typedef struct Node {
    Passenger p;
    struct Node *next;
} Node;

Node *confirmedHead = NULL;
int confirmedCount = 0;

/* ---------- 2. Simple queue (linked): pending booking requests ---------- */
typedef struct QNode {
    Passenger p;
    struct QNode *next;
} QNode;

QNode *reqFront = NULL, *reqRear = NULL;
int reqCount = 0;

/* ---------- 3. Circular queue (array): waiting list ---------- */
Passenger waitQ[MAX_WAITING];
int wFront = 0, wRear = -1, wCount = 0;

int nextPNR = 1001;

/* ================= helper functions ================= */

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int readInt(const char *msg) {
    int x;
    printf("%s", msg);
    while (scanf("%d", &x) != 1) {
        clearInput();
        printf("Invalid input. Enter a number: ");
    }
    clearInput();
    return x;
}

void printLine(void) {
    printf("--------------------------------------------------\n");
}

/* ================= Linked list operations ================= */

void addConfirmed(Passenger p) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (n == NULL) {
        printf("Memory error!\n");
        return;
    }
    n->p = p;
    n->next = NULL;
    if (confirmedHead == NULL) {
        confirmedHead = n;
    } else {
        Node *t = confirmedHead;
        while (t->next != NULL) t = t->next;
        t->next = n;
    }
    confirmedCount++;
}

/* removes passenger with given PNR; returns 1 if removed */
int removeConfirmed(int pnr) {
    Node *cur = confirmedHead, *prev = NULL;
    while (cur != NULL) {
        if (cur->p.pnr == pnr) {
            if (prev == NULL) confirmedHead = cur->next;
            else prev->next = cur->next;
            free(cur);
            confirmedCount--;
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

Node *findConfirmed(int pnr) {
    Node *t = confirmedHead;
    while (t != NULL) {
        if (t->p.pnr == pnr) return t;
        t = t->next;
    }
    return NULL;
}

void viewConfirmed(void) {
    printLine();
    printf("CONFIRMED TICKETS (%d/%d seats)\n", confirmedCount, MAX_SEATS);
    printLine();
    if (confirmedHead == NULL) {
        printf("No confirmed tickets.\n");
        return;
    }
    printf("%-6s %-20s %-4s\n", "PNR", "Name", "Age");
    Node *t = confirmedHead;
    while (t != NULL) {
        printf("%-6d %-20s %-4d\n", t->p.pnr, t->p.name, t->p.age);
        t = t->next;
    }
}

/* ================= Request queue operations ================= */

void enqueueRequest(Passenger p) {
    QNode *n = (QNode *)malloc(sizeof(QNode));
    if (n == NULL) {
        printf("Memory error!\n");
        return;
    }
    n->p = p;
    n->next = NULL;
    if (reqRear == NULL) {
        reqFront = reqRear = n;
    } else {
        reqRear->next = n;
        reqRear = n;
    }
    reqCount++;
}

int dequeueRequest(Passenger *out) {
    if (reqFront == NULL) return 0;
    QNode *t = reqFront;
    *out = t->p;
    reqFront = reqFront->next;
    if (reqFront == NULL) reqRear = NULL;
    free(t);
    reqCount--;
    return 1;
}

void viewRequests(void) {
    printLine();
    printf("PENDING BOOKING REQUESTS (%d)\n", reqCount);
    printLine();
    if (reqFront == NULL) {
        printf("No pending requests.\n");
        return;
    }
    printf("%-6s %-20s %-4s\n", "PNR", "Name", "Age");
    QNode *t = reqFront;
    while (t != NULL) {
        printf("%-6d %-20s %-4d\n", t->p.pnr, t->p.name, t->p.age);
        t = t->next;
    }
}

/* ================= Circular queue operations ================= */

int waitIsFull(void)  { return wCount == MAX_WAITING; }
int waitIsEmpty(void) { return wCount == 0; }

void enqueueWaiting(Passenger p) {
    wRear = (wRear + 1) % MAX_WAITING;
    waitQ[wRear] = p;
    wCount++;
}

Passenger dequeueWaiting(void) {
    Passenger p = waitQ[wFront];
    wFront = (wFront + 1) % MAX_WAITING;
    wCount--;
    return p;
}

/* removes a passenger from the middle of the waiting list;
   returns 1 if found and removed */
int removeWaiting(int pnr) {
    int i, idx, found = 0;
    for (i = 0; i < wCount; i++) {
        idx = (wFront + i) % MAX_WAITING;
        if (waitQ[idx].pnr == pnr) { found = 1; break; }
    }
    if (!found) return 0;

    /* shift later passengers one step forward */
    for (; i < wCount - 1; i++) {
        int cur = (wFront + i) % MAX_WAITING;
        int nxt = (wFront + i + 1) % MAX_WAITING;
        waitQ[cur] = waitQ[nxt];
    }
    wRear = (wRear - 1 + MAX_WAITING) % MAX_WAITING;
    wCount--;
    return 1;
}

int findWaiting(int pnr) {
    int i;
    for (i = 0; i < wCount; i++) {
        int idx = (wFront + i) % MAX_WAITING;
        if (waitQ[idx].pnr == pnr) return i + 1; /* waiting position */
    }
    return 0;
}

void viewWaiting(void) {
    int i;
    printLine();
    printf("WAITING LIST (%d/%d places)\n", wCount, MAX_WAITING);
    printLine();
    if (waitIsEmpty()) {
        printf("Waiting list is empty.\n");
        return;
    }
    printf("%-4s %-6s %-20s %-4s\n", "No.", "PNR", "Name", "Age");
    for (i = 0; i < wCount; i++) {
        int idx = (wFront + i) % MAX_WAITING;
        printf("%-4d %-6d %-20s %-4d\n", i + 1, waitQ[idx].pnr,
               waitQ[idx].name, waitQ[idx].age);
    }
}

/* ================= Main features ================= */

void addBookingRequest(void) {
    Passenger p;
    printLine();
    printf("NEW BOOKING REQUEST\n");
    printLine();
    printf("Enter passenger name: ");
    fgets(p.name, NAME_LEN, stdin);
    p.name[strcspn(p.name, "\n")] = '\0';
    if (strlen(p.name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }
    p.age = readInt("Enter age: ");
    if (p.age <= 0 || p.age > 120) {
        printf("Invalid age.\n");
        return;
    }
    p.pnr = nextPNR++;
    enqueueRequest(p);
    printf("Request added. Your PNR is %d. Use 'Process next request' to book.\n", p.pnr);
}

void processRequest(void) {
    Passenger p;
    printLine();
    if (!dequeueRequest(&p)) {
        printf("No pending requests to process.\n");
        return;
    }
    if (confirmedCount < MAX_SEATS) {
        addConfirmed(p);
        printf("PNR %d (%s): TICKET CONFIRMED.\n", p.pnr, p.name);
    } else if (!waitIsFull()) {
        enqueueWaiting(p);
        printf("PNR %d (%s): Train full. Added to WAITING LIST at position %d.\n",
               p.pnr, p.name, wCount);
    } else {
        printf("PNR %d (%s): Train and waiting list are both full. Request REJECTED.\n",
               p.pnr, p.name);
    }
}

void cancelTicket(void) {
    int pnr = readInt("Enter PNR to cancel: ");
    printLine();

    if (findConfirmed(pnr) != NULL) {
        removeConfirmed(pnr);
        printf("PNR %d cancelled.\n", pnr);
        if (!waitIsEmpty()) {
            Passenger p = dequeueWaiting();
            addConfirmed(p);
            printf("Waiting passenger PNR %d (%s) is now CONFIRMED.\n", p.pnr, p.name);
        }
    } else if (removeWaiting(pnr)) {
        printf("PNR %d removed from the waiting list.\n", pnr);
    } else {
        printf("PNR %d not found.\n", pnr);
    }
}

void searchPNR(void) {
    int pnr = readInt("Enter PNR to search: ");
    Node *n = findConfirmed(pnr);
    int pos;
    printLine();
    if (n != NULL) {
        printf("PNR %d: %s, age %d -> CONFIRMED\n", n->p.pnr, n->p.name, n->p.age);
        return;
    }
    pos = findWaiting(pnr);
    if (pos > 0) {
        printf("PNR %d is on the WAITING LIST at position %d.\n", pnr, pos);
        return;
    }
    QNode *q = reqFront;
    while (q != NULL) {
        if (q->p.pnr == pnr) {
            printf("PNR %d (%s) is a PENDING request, not processed yet.\n", pnr, q->p.name);
            return;
        }
        q = q->next;
    }
    printf("PNR %d not found.\n", pnr);
}

void freeAll(void) {
    Node *n;
    QNode *q;
    while (confirmedHead != NULL) {
        n = confirmedHead;
        confirmedHead = confirmedHead->next;
        free(n);
    }
    while (reqFront != NULL) {
        q = reqFront;
        reqFront = reqFront->next;
        free(q);
    }
}

void showMenu(void) {
    printf("\n==================================================\n");
    printf("   RAILWAY RESERVATION AND WAITING LIST SYSTEM\n");
    printf("==================================================\n");
    printf(" 1. Add booking request\n");
    printf(" 2. Process next request\n");
    printf(" 3. Cancel ticket\n");
    printf(" 4. View confirmed tickets\n");
    printf(" 5. View waiting list\n");
    printf(" 6. View pending requests\n");
    printf(" 7. Search by PNR\n");
    printf(" 0. Exit\n");
    printf("--------------------------------------------------\n");
}

int main(void) {
    int choice;
    do {
        showMenu();
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: addBookingRequest(); break;
            case 2: processRequest();    break;
            case 3: cancelTicket();      break;
            case 4: viewConfirmed();     break;
            case 5: viewWaiting();       break;
            case 6: viewRequests();      break;
            case 7: searchPNR();         break;
            case 0: printf("Thank you. Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    freeAll();
    return 0;
}