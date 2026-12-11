# Railway Reservation and Waiting List System

A console-based (no GUI) menu-driven project in **C** that simulates train ticket booking, cancellation and a waiting list.
Made for a Data Structures and Algorithms (DSA) assignment.

**Author:** Prince Bhardwaj
**Roll No:** 25eaccs233

## Data structures used

| Data structure | Where it is used | Why |
|---|---|---|
| **Queue** (linked list based) | Pending booking requests | Requests are served in first-come-first-served order |
| **Linked list** | Confirmed tickets | Tickets are added at the end and can be removed from anywhere when cancelled |
| **Circular queue** (array based) | Waiting list | Fixed-size waiting list that reuses freed space without shifting everything |

## Features

1. Add booking request (name, age, auto-generated PNR)
2. Process next request: the ticket is confirmed if a seat is free, goes to the waiting list if the train is full, and is rejected if the waiting list is also full
3. Cancel ticket by PNR: if a confirmed ticket is cancelled, the first waiting passenger is confirmed automatically
4. View confirmed tickets
5. View waiting list
6. View pending requests
7. Search by PNR (shows confirmed, waiting position or pending)

Limits are set in `main.c` with `MAX_SEATS` (5) and `MAX_WAITING` (5). They are small so it is easy to test.

## How to compile and run

Requires the GCC compiler.

```
gcc main.c -o railway
./railway        (on Windows: .\railway)
```

## Sample flow

1. Add and process 6 requests. The first 5 are confirmed and the 6th goes to the waiting list at position 1.
2. Cancel PNR 1002. Passenger PNR 1006 moves from the waiting list to confirmed automatically.
3. Add and process more requests. When 5 seats and 5 waiting places are full, new requests are rejected.

## Project structure

```
railway-reservation-system/
├── main.c
├── README.md
└── .gitignore
```
