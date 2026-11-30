# 🚆 Train Ticket Reservation System

A console-based Train Ticket Reservation System implemented in **C++**, demonstrating core **Data Structures** concepts including Linked Lists, Stacks, and Queues — built as part of a Data Structures & Algorithms course project.

---

## 📌 Table of Contents

- [About the Project](#about-the-project)
- [Data Structures Used](#data-structures-used)
- [Features](#features)
- [Project Structure](#project-structure)
- [Getting Started](#getting-started)
- [How to Use](#how-to-use)
- [Known Limitations](#known-limitations)
- [Author](#author)
- [License](#license)

---

## About the Project

This system simulates a real-world train ticket booking experience through a command-line interface. It supports two types of users — **Admin** and **Passenger** — each with their own set of operations. The project focuses on applying fundamental data structures in a practical, relatable context.

---

## Data Structures Used

| Data Structure | Where It's Used |
|---|---|
| **Singly Linked List** | Stores and manages train records dynamically |
| **Stack** | Tracks each passenger's journey history (LIFO) |
| **Queue** | Manages waitlisted reservation requests (FIFO) |

### Why these structures?

- **Linked List** is ideal for train records since trains are added/removed dynamically — no fixed size needed.
- **Stack** fits journey history perfectly: the most recent trip is always what you check first (LIFO).
- **Queue** models the waitlist fairly — first passenger to request gets served first (FIFO).

---

## Features

### 👤 Passenger
- Register a new account
- Login with username and password
- Reserve a ticket on any available train
- View all available trains
- View personal journey history
- Cancel a reserved ticket

### 🛠️ Admin
- Login with admin credentials
- Add new trains to the system
- Delete existing trains
- View all available trains
- Process waitlisted reservation requests
- Register new passenger accounts

---

## Project Structure

```
train-ticket-reservation-system/
│
├── main.cpp          # Full source code
├── README.md         # Project documentation
├── CONTRIBUTING.md   # Contribution guidelines
└── LICENSE           # MIT License
```

---

## Getting Started

### Prerequisites

- A C++ compiler: `g++` (GCC), `clang++`, or MSVC
- Any OS: Windows, Linux, or macOS

### Compile & Run

**Linux / macOS:**
```bash
g++ -o train_system main.cpp
./train_system
```

**Windows (MinGW):**
```bash
g++ -o train_system.exe main.cpp
train_system.exe
```

**Windows (MSVC via Developer Command Prompt):**
```bash
cl main.cpp /Fe:train_system.exe
train_system.exe
```

---

## How to Use

When you run the program, you'll see the main menu:

```
===== Train Ticket Reservation System =====
1. Login as Passenger
2. Login as Admin
3. Exit
```

### Admin Login
```
Username: admin
Password: adminpass
```

### Demo Flow

1. Login as **Admin** → Add a new train → Logout
2. Login as **Admin** → Add a Passenger account → Logout
3. Login as **Passenger** → Reserve a ticket → View Journey History
4. Login as **Admin** → Process any waitlisted requests

> Three trains are pre-loaded at startup for testing:
> - Train 101 → New York, 08:00 AM, 100 seats
> - Train 102 → Los Angeles, 09:00 AM, 50 seats
> - Train 103 → Chicago, 10:00 AM, 200 seats

---

## Known Limitations

- Passenger data is stored in memory only — no file persistence between runs
- Maximum of 100 registered passengers (fixed array)
- Admin credentials are hardcoded (`admin` / `adminpass`)
- Single-word usernames only (no spaces supported)

---

## Author

**Ishmam Ahmed**
BSc in Computer Science & Engineering
East West University

---

## 📚 Course Context

This project was built as part of a **Data Structures** course to demonstrate practical usage of:
- Linked Lists (dynamic data management)
- Stacks (LIFO access patterns)
- Queues (FIFO scheduling)

---

## License

Released under the [MIT License](LICENSE).
