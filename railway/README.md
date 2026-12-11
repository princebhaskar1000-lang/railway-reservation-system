# Railway Reservation and Waiting List System

A menu-driven, console-based DSA project written in C.

## Data structures used
| Structure | Used for | Why |
|---|---|---|
| Queue (linked) | Booking requests | First come, first served |
| Circular queue (array) | Waiting list (3 places) | Fixed size, freed slots are reused |
| Singly linked list | Confirmed passengers (5 seats) | Easy insert and delete, kept sorted by seat |

## Features
- Add and process booking requests
- Automatic PNR and seat allotment
- Waiting list when all seats are full
- Cancellation, with the first waiting passenger moved to the free seat
- Search by PNR and display of all lists

## How to run
Requires GCC (or any C99 compiler).

    gcc main.c -o railway
    ./railway          (Windows: railway.exe)

## Menu
1 New request, 2 Process request, 3 Cancel, 4 Search, 5 Confirmed, 6 Waiting list, 7 Pending requests, 0 Exit

## Sample test
1. Choose 1 then 2 six times. Five passengers are confirmed and the sixth gets WL1.
2. Choose 3 and enter `1001`. The WL1 passenger moves to seat 1.

## Time complexity (n = seats or pending requests, w = waiting list size)
- Add or process request queue: O(1) queue operation, plus O(n) seat allotment
- Add or remove at waiting list front: O(1)
- Cancel or search by PNR: O(n + w)

## Limitations and future scope
Data is lost on exit and there is only one train. File storage and multiple trains can be added.
