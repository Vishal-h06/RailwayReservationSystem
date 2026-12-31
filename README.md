# Railway Reservation and Waiting List System (25BCSL307A)

A menu-driven C program demonstrating seat reservation and FIFO waiting-list management using an array of structures and a singly linked-list queue.

## Features

- Book tickets with unique Passenger ID and auto-generated Booking ID
- Allocate vacant seats automatically from a fixed-capacity train (`MAX_SEATS = 10`)
- Queue excess requests in First-In-First-Out (FIFO) order (`MAX_WAITING = 100`)
- Cancel confirmed tickets and automatically promote the front waiting passenger
- Display confirmed passengers, vacant seats, and waiting-list records

## How to Run

```bash
gcc railway_reservation.c -o railway_reservation
./railway_reservation
```

## Author

- **H Vishal** (`1AM25AI047`) — Department of AI & ML, AMC Engineering College
