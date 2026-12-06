# Hotel Management System (C++)

A console-based Hotel Management System written in standard C++ for the **VirtualWorks C++ Programming Internship (Task 3)**. It manages room availability, customer check-ins, room bookings, invoice generation, and permanent file-based persistence.

## Features

- **Interactive Console Menu**: Clean, beginner-friendly menu interface.
- **Room Management**: Pre-configured rooms (`101` Single, `102` Double, `103` Deluxe, `104` Suite) with configurable daily rates and real-time availability tracking.
- **Room Booking**: Validates room existence, prevents double-booking of occupied rooms, collects and validates customer information, and generates unique Customer & Booking IDs.
- **Customer Management**: Stores and displays customer details (Customer ID, Name, Phone Number, Room Number, Stay Duration).
- **Billing & Invoice Generation**: Calculates `Total Amount = Room Price Per Day × Number of Days` and prints a formatted hotel invoice from saved booking records.
- **File Handling & Persistence**: Uses `fstream` (`rooms.txt`, `customers.txt`, `bookings.txt`) to persist state across restarts and recover safely if files are missing.
- **Robust Input Validation**: Safely handles non-numeric input, invalid menu choices, invalid room numbers, invalid phone numbers, and invalid stay durations without crashing.

## Project Structure

```text
Hotel Management/
├── main.cpp         # Complete C++ source code
├── rooms.txt        # Room inventory and availability status
├── customers.txt    # Persisted customer records
├── bookings.txt     # Persisted booking records
└── README.md        # Project documentation
```

## Room Rates (Configurable in `main.cpp`)

| Room Number | Room Type | Price Per Day |
|-------------|-----------|---------------|
| 101         | Single    | Rs. 1000      |
| 102         | Double    | Rs. 1800      |
| 103         | Deluxe    | Rs. 2500      |
| 104         | Suite     | Rs. 4000      |

## Compilation & Execution

### Using GCC / G++ (Windows / Linux / macOS)

```bash
g++ -Wall -Wextra -std=c++11 main.cpp -o hotel_management
```

Run the compiled program:

- **Windows (PowerShell / CMD)**:
  ```powershell
  .\hotel_management.exe
  ```
- **Linux / macOS**:
  ```bash
  ./hotel_management
  ```

*(If using Code::Blocks MinGW on Windows without `g++` in your system `PATH`, run `"C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" -Wall -Wextra -std=c++11 -static main.cpp -o hotel_management.exe`.)*

## Data File Formats

Pipe-delimited (`|`) plain-text files allow names with spaces while remaining easy to inspect:

- **`rooms.txt`**: `roomNumber|roomType|pricePerDay|isAvailable` (`1` = Available, `0` = Occupied)
- **`customers.txt`**: `customerId|name|phone|roomNumber|stayDays`
- **`bookings.txt`**: `bookingId|customerId|customerName|phone|roomNumber|roomType|stayDays|pricePerDay|totalAmount`

## Menu Options

1. **Book a Room** — View available rooms, select a room, enter validated customer details, and save the booking.
2. **View Available Rooms** — Display all currently unoccupied rooms and their daily rates.
3. **View Customer Details** — Display all saved customer records loaded from `customers.txt`.
4. **Generate Bill** — Look up a booking by Room Number or Booking ID and print a formatted invoice.
5. **View All Bookings** — Display all persisted booking records loaded from `bookings.txt`.
6. **Exit System** — Exit the application cleanly.

## 👨‍💻 Author and Internship Information

- **Author:** [@dinesh37518](https://github.com/dinesh37518)
- **GitHub Profile:** https://github.com/dinesh37518
- **Project:** Hotel Management System
- **Internship:** C++ Programming Internship
- **Organization:** VirtualWorks
- **Programming Language:** C++
