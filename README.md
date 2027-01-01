<div align="center">
  <img src="docs/banner.svg" alt="Railway Reservation System" width="100%" />
  <br/><br/>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-34D399?style=flat-square&labelColor=0F172A" alt="MIT License"/></a> <img src="https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white&labelColor=0F172A" alt="C"/>
</div>


A menu-driven **C** program demonstrating train seat reservation and FIFO waiting-list management using an array of structures and a singly linked-list queue.

---

## Features

- Book tickets with a unique Passenger ID and auto-generated Booking ID
- Allocate vacant seats automatically from a fixed-capacity train (`MAX_SEATS = 10`)
- Queue excess booking requests in First-In-First-Out (FIFO) order (`MAX_WAITING = 100`)
- Cancel confirmed tickets and automatically promote the front waiting-list passenger
- Display confirmed passengers, vacant seats, and waiting-list records

---

## Project Structure

```text
├── railway_reservation.c    # Main C source file (reservation & FIFO queue logic)
├── output.txt               # Sample program execution transcript
└── README.md
```

---

## Build & Run

### Prerequisites

- **GCC** (or any C99-compatible compiler)

### Compile & Execute

```bash
gcc railway_reservation.c -o railway_reservation
./railway_reservation
```

> On Windows (MinGW): `gcc railway_reservation.c -o railway_reservation.exe && .\railway_reservation.exe`

---

## Author

- **H Vishal** (`1AM25AI047`) — Department of AI & ML, AMC Engineering College

## License

This project is licensed under the [MIT License](LICENSE).
