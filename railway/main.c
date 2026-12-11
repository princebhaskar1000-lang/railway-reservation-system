/* Railway Reservation and Waiting List System
 * Linked list    : confirmed passengers (kept sorted by seat number)
 * Queue          : booking requests at the counter (linked list, FIFO)
 * Circular queue : waiting list (fixed size array, FIFO)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_SEATS 5
#define WAIT_SIZE   3
#define NAME_LEN    50

typedef struct {
    int pnr;
    char name[NAME_LEN];
    int age;
} Passenger;

typedef struct Node {
    Passenger p;
    int seat;               /* 0 while still in the request queue */
    struct Node *next;
} Node;

Node *confirmed = NULL;                 /* linked list */
Node *front = NULL, *rear = NULL;       /* request queue */
Passenger waiting[WAIT_SIZE];           /* circular queue */
int wFront = 0, wCount = 0;
int nextPnr = 1001;

/* ---------- input helpers ---------- */
void readLine(char *buf, int size) {
    if (!fgets(buf, size, stdin)) exit(0);
    if (!strchr(buf, '\n')) {           /* discard extra characters */
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(const char *prompt) {
    char buf[32], extra;
    int n;
    while (1) {
        printf("%s", prompt);
        readLine(buf, sizeof buf);
        if (sscanf(buf, "%d %c", &n, &extra) == 1) return n;
        printf("Please enter a number.\n");
    }
}

Node *createNode(Passenger p) {
    Node *n = malloc(sizeof *n);
    if (!n) { printf("Memory allocation failed.\n"); exit(1); }
    n->p = p;
    n->seat = 0;
    n->next = NULL;
    return n;
}

/* ---------- linked list ---------- */
int freeSeat(void) {                    /* list is sorted, so find first gap */
    int seat = 1;
    for (Node *t = confirmed; t && t->seat == seat; t = t->next) seat++;
    return seat <= TOTAL_SEATS ? seat : 0;
}

void insertConfirmed(Passenger p, int seat) {
    Node *n = createNode(p);
    n->seat = seat;
    Node **link = &confirmed;
    while (*link && (*link)->seat < seat) link = &(*link)->next;
    n->next = *link;
    *link = n;
}

/* ---------- 1. request queue: enqueue ---------- */
void addRequest(void) {
    Passenger p;
    do {
        printf("Passenger name: ");
        readLine(p.name, NAME_LEN);
    } while (p.name[0] == '\0');
    do {
        p.age = readInt("Age (1-120): ");
    } while (p.age < 1 || p.age > 120);
    p.pnr = nextPnr++;

    Node *n = createNode(p);
    if (rear) rear->next = n;
    else front = n;
    rear = n;
    printf("Request added to queue. Your PNR is %d.\n", p.pnr);
}

/* ---------- 2. request queue: dequeue ---------- */
void processRequest(void) {
    if (!front) { printf("No pending requests.\n"); return; }

    Node *n = front;
    Passenger p = n->p;
    front = n->next;
    if (!front) rear = NULL;
    free(n);

    int seat = freeSeat();
    if (seat) {
        insertConfirmed(p, seat);
        printf("CONFIRMED: %s (PNR %d), seat %d.\n", p.name, p.pnr, seat);
    } else if (wCount < WAIT_SIZE) {
        waiting[(wFront + wCount) % WAIT_SIZE] = p;
        wCount++;
        printf("WAITING: %s (PNR %d), position WL%d.\n", p.name, p.pnr, wCount);
    } else {
        printf("REGRET: train and waiting list are full. PNR %d rejected.\n", p.pnr);
    }
}

/* ---------- 3. cancel ticket ---------- */
void cancelTicket(void) {
    int pnr = readInt("Enter PNR to cancel: ");

    /* confirmed list */
    for (Node **link = &confirmed; *link; link = &(*link)->next) {
        if ((*link)->p.pnr != pnr) continue;
        Node *dead = *link;
        int seat = dead->seat;
        *link = dead->next;
        free(dead);
        printf("Ticket cancelled. Seat %d is free.\n", seat);
        if (wCount > 0) {               /* promote first waiting passenger */
            Passenger p = waiting[wFront];
            wFront = (wFront + 1) % WAIT_SIZE;
            wCount--;
            insertConfirmed(p, seat);
            printf("%s (PNR %d) moved from waiting list to seat %d.\n",
                   p.name, p.pnr, seat);
        }
        return;
    }

    /* waiting list: remove and shift the ones behind forward */
    for (int i = 0; i < wCount; i++) {
        if (waiting[(wFront + i) % WAIT_SIZE].pnr != pnr) continue;
        for (int j = i; j < wCount - 1; j++)
            waiting[(wFront + j) % WAIT_SIZE] = waiting[(wFront + j + 1) % WAIT_SIZE];
        wCount--;
        printf("Waiting ticket cancelled.\n");
        return;
    }

    /* request queue */
    Node *prev = NULL;
    for (Node *t = front; t; prev = t, t = t->next) {
        if (t->p.pnr != pnr) continue;
        if (prev) prev->next = t->next;
        else front = t->next;
        if (t == rear) rear = prev;
        free(t);
        printf("Pending request cancelled.\n");
        return;
    }
    printf("PNR %d not found.\n", pnr);
}

/* ---------- 4. search ---------- */
void searchPnr(void) {
    int pnr = readInt("Enter PNR: ");
    for (Node *t = confirmed; t; t = t->next)
        if (t->p.pnr == pnr) {
            printf("%s, age %d: CONFIRMED, seat %d\n", t->p.name, t->p.age, t->seat);
            return;
        }
    for (int i = 0; i < wCount; i++) {
        Passenger *p = &waiting[(wFront + i) % WAIT_SIZE];
        if (p->pnr == pnr) {
            printf("%s, age %d: WAITING, WL%d\n", p->name, p->age, i + 1);
            return;
        }
    }
    for (Node *t = front; t; t = t->next)
        if (t->p.pnr == pnr) {
            printf("%s, age %d: PENDING in request queue\n", t->p.name, t->p.age);
            return;
        }
    printf("PNR %d not found.\n", pnr);
}

/* ---------- 5, 6, 7. display ---------- */
void showConfirmed(void) {
    if (!confirmed) { printf("No confirmed passengers.\n"); return; }
    printf("\nSeat  PNR   Age  Name\n");
    for (Node *t = confirmed; t; t = t->next)
        printf("%-5d %-5d %-4d %s\n", t->seat, t->p.pnr, t->p.age, t->p.name);
}

void showWaiting(void) {
    if (wCount == 0) { printf("Waiting list is empty.\n"); return; }
    printf("\nWL    PNR   Age  Name\n");
    for (int i = 0; i < wCount; i++) {
        Passenger *p = &waiting[(wFront + i) % WAIT_SIZE];
        printf("%-5d %-5d %-4d %s\n", i + 1, p->pnr, p->age, p->name);
    }
}

void showRequests(void) {
    if (!front) { printf("No pending requests.\n"); return; }
    printf("\nPNR   Age  Name\n");
    for (Node *t = front; t; t = t->next)
        printf("%-5d %-4d %s\n", t->p.pnr, t->p.age, t->p.name);
}

void freeList(Node *head) {
    while (head) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

int main(void) {
    int choice;
    do {
        printf("\n===== RAILWAY RESERVATION AND WAITING LIST SYSTEM =====\n"
               "1. New booking request\n"
               "2. Process next request\n"
               "3. Cancel ticket\n"
               "4. Search by PNR\n"
               "5. Show confirmed passengers\n"
               "6. Show waiting list\n"
               "7. Show pending requests\n"
               "0. Exit\n");
        choice = readInt("Enter choice: ");
        switch (choice) {
            case 1: addRequest();     break;
            case 2: processRequest(); break;
            case 3: cancelTicket();   break;
            case 4: searchPnr();      break;
            case 5: showConfirmed();  break;
            case 6: showWaiting();    break;
            case 7: showRequests();   break;
            case 0: printf("Thank you!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    freeList(confirmed);
    freeList(front);
    return 0;
}
