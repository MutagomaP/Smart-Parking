# Smart Parking Management System

A console-based parking management application written in C++. It lets an operator configure parking slots, register vehicle entry and exit, calculate fees, and view reports. Data is held in memory for the duration of the program.

**Source file:** `ticketps.cpp`

---

## Overview

The system models a parking lot with slots assigned to vehicle types (motorcycle, car, truck). When a vehicle enters, the program finds a free slot that matches its type, records the entry time, and marks the slot as occupied. When the vehicle leaves, it computes the parking fee, frees the slot, and stores the transaction in history.

```
┌─────────────┐     entry      ┌──────────────────┐     exit + fee     ┌─────────────┐
│   Operator  │ ─────────────► │  ParkingManager  │ ─────────────────► │  Receipt &  │
│  (console)  │ ◄───────────── │  (core logic)    │ ◄───────────────── │   History   │
└─────────────┘    reports     └──────────────────┘                    └─────────────┘
                                       │
                    ┌──────────────────┼──────────────────┐
                    ▼                  ▼                  ▼
              Parking slots    Active vehicles      Transaction log
```

---

## How to Build and Run

### Using Dev-C++ (TDM-GCC)

1. Open `ticketps.cpp` in Dev-C++.
2. Compile and run (F9 / F11).

### Using g++ from the command line

```bash
g++ ticketps.cpp -o ticketps.exe -static-libgcc
ticketps.exe
```

---

## Main Menu

| Option | Action |
|--------|--------|
| 1 | Configure a new parking slot |
| 2 | Register vehicle entry (park a vehicle) |
| 3 | Vehicle exit (checkout and pay) |
| 4 | Update hourly parking tariffs |
| 5 | View available slots |
| 6 | View currently parked vehicles |
| 7 | View parking history (completed visits) |
| 8 | View total daily revenue |
| 9 | View current tariff rates |
| 0 | Exit the program |

---

## Typical Workflow

### 1. Set up slots first

Before parking any vehicle, add slots via **Option 1 — Configure Parking Slot**:

- **Slot ID** — numbers only (e.g. `101`, `205`)
- **Vehicle type** — Motorcycle (1), Car (2), or Truck (3)
- **Zone** — a label for the area (e.g. `A`, `North`)

Each slot accepts only one vehicle type and tracks whether it is occupied.

### 2. Register entry

Use **Option 2 — Register Vehicle Entry**:

1. Enter the plate number (validated; see below).
2. Select the vehicle type.
3. The system searches for the first available slot matching that type.
4. On success, it prints the allocated slot ID and entry timestamp.

A vehicle cannot be registered twice while it is still parked.

### 3. Process exit

Use **Option 3 — Vehicle Exit**:

1. Enter the plate number.
2. The system looks up the vehicle in active records.
3. It calculates billed hours and fee, prints a receipt, frees the slot, and saves the transaction to history.

### 4. Reports and administration

- **Option 5** — Lists free slots with type and zone.
- **Option 6** — Lists all vehicles currently in the lot.
- **Option 7** — Shows full history of completed parking sessions.
- **Option 8** — Sums fees from all completed transactions (session total revenue).
- **Option 4 / 9** — Change or view hourly tariffs per vehicle type.

---

## Validation Rules

### Plate number (Rwandan format)

Plates must match the pattern **3 letters + 3 digits + 1 letter**, for example:

- `RAB123C`
- `KGL456A`

Input is converted to uppercase before validation. Invalid plates are rejected at entry.

### Slot ID

Slot IDs must contain **digits only** (no letters or symbols). Empty IDs are not allowed. Duplicate slot IDs cannot be registered.

---

## Fee Calculation

Fees are charged in **Rwandan Francs (RWF)** per hour, based on vehicle type.

| Vehicle type | Default tariff |
|--------------|----------------|
| Motorcycle   | 500 RWF/hour   |
| Car          | 1000 RWF/hour  |
| Truck        | 2000 RWF/hour  |

Tariffs can be changed at runtime via **Option 4**.

**Billing rules:**

- Duration is measured from entry time to exit time.
- Hours are rounded **up** to the next whole hour (`ceil`).
- Minimum charge is **1 hour**, even for very short stays.

**Example:** A car parked for 2 hours 10 minutes is billed for **3 hours** at the car tariff (default 3000 RWF).

---

## Data Structures and Design

The program uses common C++ containers and OOP patterns:

| Structure | Role |
|-----------|------|
| `unordered_map<string, ParkingSlot> slots` | Fast lookup of slots by ID |
| `unordered_map<string, Vehicle> activeVehicles` | Tracks parked vehicles by plate number |
| `vector<Transaction> history` | Ordered log of completed parking sessions |
| `unordered_map<int, double> tariffs` | Hourly rates keyed by vehicle type |

### Core classes

- **`ParkingSlot`** — Slot ID, supported vehicle type, zone, and occupied flag.
- **`Vehicle`** — Plate, type, entry time, and assigned slot for active parking.
- **`Transaction`** — Record of a completed visit (entry/exit times, hours, fee).
- **`ParkingManager`** — Central controller for all operations.
- **`VehicleBase`** (abstract) with `CarType`, `TruckType`, `MotorcycleType` — Demonstrates polymorphism via a virtual `getTypeName()` interface.

### Slot allocation

`findAvailableSlot()` iterates over the slots map and returns the first slot that:

1. Supports the requested vehicle type, and  
2. Is not currently occupied.

If no slot matches, entry is denied.

---

## Example Session

```
1. Configure slot: ID 101, Car, Zone A
2. Configure slot: ID 102, Motorcycle, Zone A
3. Register entry: RAB123C, Car        → Slot 101 allocated
4. View parked vehicles                → RAB123C | Car | Slot 101
5. Vehicle exit: RAB123C               → Receipt with hours and fee
6. View history                        → Full record of the visit
7. View daily revenue                  → Total fees collected
```

---

## Limitations

- All data is **in-memory**; closing the program clears slots, active vehicles, and history.
- Slot assignment uses the **first available** matching slot, not proximity or zone preference.
- There is no user authentication or persistent file/database storage.

---

## Requirements

- C++ compiler with standard library support (tested with TDM-GCC 9.2.0 / g++)
- Windows console (Dev-C++ or command-line `g++`)
