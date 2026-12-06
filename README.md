<div align="center">

<!-- Luxury Navy & Gold Hotel Header -->
<h1>🏨 HOTEL MANAGEMENT SYSTEM</h1>

<p><strong><em>"Smart Room Booking, Customer Management &amp; Billing Through C++"</em></strong></p>
<p><em>An Efficient C++ Application for Managing Hotel Operations</em></p>

<p>
  <img src="https://img.shields.io/badge/Language-C%2B%2B-0B1F3A?style=for-the-badge&logo=cplusplus&logoColor=D4AF37" alt="C++ Programming Language" />
  <img src="https://img.shields.io/badge/Standard-C%2B%2B17-D4AF37?style=for-the-badge&logo=cplusplus&logoColor=0B1F3A" alt="C++17 Compatible" />
  <img src="https://img.shields.io/badge/Interface-Console%20Application-0B1F3A?style=for-the-badge&logo=windowsterminal&logoColor=D4AF37" alt="Console Application" />
  <img src="https://img.shields.io/badge/Storage-File%20Handling%20(fstream)-D4AF37?style=for-the-badge&logo=files&logoColor=0B1F3A" alt="File Handling" />
  <img src="https://img.shields.io/badge/Internship-VirtualWorks-0B1F3A?style=for-the-badge" alt="VirtualWorks Internship" />
  <img src="https://img.shields.io/badge/Status-Completed-1B4332?style=for-the-badge" alt="Project Status: Completed" />
</p>

<p>
  <a href="#-project-overview">Overview</a> •
  <a href="#-key-features">Features</a> •
  <a href="#-application-modules">Modules</a> •
  <a href="#-application-interface-preview">Interface</a> •
  <a href="#-room-categories-and-billing">Rooms &amp; Billing</a> •
  <a href="#-system-architecture">Architecture</a> •
  <a href="#-installation-and-execution">Installation</a>
</p>

</div>

---

## 📋 Project Overview

The **Hotel Management System** is a menu-driven, console-based C++ application developed for **Task 3** of the **VirtualWorks C++ Programming Internship**. It digitizes core front-desk hotel operations—tracking room availability, processing guest bookings, managing customer records, calculating stay invoices, and preserving all records across application restarts using plain-text file storage.

### Why It Was Built

Managing hotel check-ins manually increases the risk of double-booked rooms, calculation mistakes, and lost guest records. This project demonstrates how structured, beginner-friendly C++ programming can model real-world hospitality workflows reliably without external frameworks or databases.

### How It Works

- **Interactive Console Menu:** Users navigate six clear operations from a central loop in `main.cpp`.
- **In-Memory + Persistent State:** On startup, the system loads room inventory, customers, and bookings into `std::vector` containers of `Room`, `Customer`, and `Booking` structs, synchronizing room availability automatically.
- **Immediate File Persistence:** Every confirmed booking updates room availability in `rooms.txt` and appends durable records to `customers.txt` and `bookings.txt` using `<fstream>`.

---

## ✨ Key Features

| Feature | Purpose & Implemented Functionality |
| :--- | :--- |
| 🛏️ **Room Booking Management** | Displays available rooms, validates room selection, prevents booking occupied rooms, collects guest details, and confirms reservations with unique IDs. |
| 🔑 **Available Room Management** | Maintains four pre-configured hotel rooms (`101`–`104`) with configurable daily rates and real-time `Available` / occupied status filtering. |
| 👤 **Customer Information Management** | Captures validated customer name, 10–15 digit phone number, assigned room number, and stay duration (`1`–`365` days), assigning sequential Customer IDs starting at `1001`. |
| 📂 **Customer Details Retrieval** | Loads saved customer records from `customers.txt` at startup and displays them in a formatted tabular view. |
| 🧾 **Billing & Invoice Generation** | Looks up saved bookings by Room Number or Booking ID, computes `Price Per Day × Stay Days`, and prints a formatted `HOTEL INVOICE`. |
| 📖 **All Bookings Overview** | Lists every persisted reservation from `bookings.txt` with Booking ID, guest info, room category, stay days, and total billed amount. |
| 💾 **File-Based Data Storage** | Persists rooms, customers, and bookings across sessions in pipe-delimited (`\|`) text files without overwriting existing customer or booking history. |
| 🔄 **Automatic Data Recovery** | Safely handles missing or empty data files on startup—initializing default rooms in `rooms.txt` and creating `customers.txt` / `bookings.txt` if absent. |
| 🧭 **Menu-Driven Navigation** | Presents a clean, repeating 6-option menu loop with numeric range checks. |
| 🛡️ **Strict Input Validation** | Parses integers via `std::getline` + `parseStrictInt()` so alphabetic text, mixed tokens (`1abc`), empty lines, invalid phone numbers, and negative stay days never crash the program. |
| 🚪 **Graceful Exit & EOF Handling** | Exits cleanly on menu option `6` or when the standard input stream closes. |

---

## 🧩 Application Modules

All modules are cleanly organized inside `main.cpp` using single-responsibility helper and feature functions:

### 1. Room Booking Module
- **Functions:** `bookRoom()`, `findRoomByNumber()`, `hasBookingForRoom()`, `getNextBookingId()`
- **Behavior:** Lists unoccupied rooms first (`viewAvailableRooms()`). If rooms are available, prompts for a Room Number (`0` cancels). Verifies that the room exists and neither `selectedRoom->isAvailable` is `false` nor an existing booking matches that room. Collects validated guest details, generates sequential IDs (`STARTING_CUSTOMER_ID = 1001`, `STARTING_BOOKING_ID = 5001`), computes total charges, marks the room occupied, and persists all updates immediately.

### 2. Available Rooms Module
- **Functions:** `viewAvailableRooms()`, `initializeDefaultRooms()`
- **Behavior:** Iterates through `std::vector<Room>` and renders all rooms where `isAvailable == true` using `std::setw` column alignment, returning the count of available rooms. If `rooms.txt` is missing or invalid on startup, `initializeDefaultRooms()` seeds the four default rooms (`101`–`104`).

### 3. Customer Management Module
- **Functions:** `viewCustomerDetails()`, `getNextCustomerId()`, `loadCustomers()`, `appendCustomerToFile()`
- **Behavior:** Stores each guest's `customerId`, `name`, `phone`, `roomNumber`, and `stayDays` in a `Customer` struct. Reads persisted records from `customers.txt` on startup and displays a formatted table of all guests.

### 4. Billing Module
- **Functions:** `generateBill()`, `formatAmount()`
- **Behavior:** Displays active booked rooms and prompts for either a **Room Number** or **Booking ID**. Locates the saved `Booking` record, computes `matched->pricePerDay * matched->stayDays`, and prints a clean invoice. `formatAmount()` displays whole-rupee amounts cleanly (e.g., `Rs. 7500`) and falls back to two decimals if fractional values are configured.

### 5. File Management Module
- **Functions:** `loadRooms()`, `saveRooms()`, `loadCustomers()`, `appendCustomerToFile()`, `loadBookings()`, `appendBookingToFile()`, `ensureDataFileExists()`, `syncRoomStatusWithBookings()`
- **Behavior:** Handles all disk persistence across `rooms.txt`, `customers.txt`, and `bookings.txt`. `syncRoomStatusWithBookings()` runs at startup to guarantee that any room with a saved booking remains marked occupied (`isAvailable = false`).

### 6. Input & Validation Module
- **Functions:** `trim()`, `readLineSafe()`, `parseStrictInt()`, `readIntSafe()`, `isValidCustomerName()`, `isValidPhoneNumber()`
- **Behavior:**
  - `parseStrictInt()` validates full-string digits (with optional sign) and `int` bounds inside `try/catch` using `std::stoll()`.
  - `isValidCustomerName()` requires at least one letter, permits spaces, `.`, `-`, and `'`, and blocks `|` to protect file delimiters.
  - `isValidPhoneNumber()` enforces 10–15 digits and rejects all-zero values.

---

## 🖥️ Application Interface Preview

### Main Menu

```text
========================================
          HOTEL MANAGEMENT SYSTEM
========================================

1. Book a Room
2. View Available Rooms
3. View Customer Details
4. Generate Bill
5. View All Bookings
6. Exit System

========================================

Enter your choice:
```

### Viewing Available Rooms (Option `2`)

```text
------------------------------------------------------------
                     AVAILABLE ROOMS
------------------------------------------------------------
Room No.    Room Type     Price/Day (Rs.)   Status        
------------------------------------------------------------
101         Single        Rs. 1000          Available     
102         Double        Rs. 1800          Available     
103         Deluxe        Rs. 2500          Available     
104         Suite         Rs. 4000          Available     
------------------------------------------------------------
```

### Booking a Room (Option `1`)

```text
Enter Room Number to book (0 to cancel): 103
Enter Customer Name: Rahul
Enter Phone Number (10-15 digits): 9876543210
Enter Number of Stay Days: 3

========================================
          BOOKING CONFIRMED!
========================================
Booking ID    : 5001
Customer ID   : 1001
Customer Name : Rahul
Phone Number  : 9876543210
Room Number   : 103
Room Type     : Deluxe
Stay Duration : 3 Days
Price Per Day : Rs. 2500
Total Amount  : Rs. 7500
========================================
```

### Customer Details (Option `3`)

```text
------------------------------------------------------------------------
                           CUSTOMER DETAILS
------------------------------------------------------------------------
Cust ID   Customer Name           Phone Number      Room No.  Stay Days 
------------------------------------------------------------------------
1001      Rahul                   9876543210        103       3         
------------------------------------------------------------------------
```

### Generating a Bill (Option `4`)

```text
Active Booked Rooms: 103 (Booking #5001)
Enter Room Number or Booking ID to generate bill (0 to cancel): 103

========================================
             HOTEL INVOICE
========================================

Booking ID    : 5001
Customer Name : Rahul
Room Number   : 103
Room Type     : Deluxe
Stay Duration : 3 Days
Price Per Day : Rs. 2500
----------------------------------------
Total Amount  : Rs. 7500
========================================
```

---

## 🏷️ Room Categories and Billing

Room rates are defined as configurable constants at the top of `main.cpp` and stored per room in `rooms.txt`:

| Room Number | Room Type | Constant in `main.cpp` | Rate Per Day | Initial Status |
| :---: | :--- | :--- | :---: | :---: |
| **101** | Single | `SINGLE_ROOM_PRICE` | `Rs. 1000` | Available |
| **102** | Double | `DOUBLE_ROOM_PRICE` | `Rs. 1800` | Available |
| **103** | Deluxe | `DELUXE_ROOM_PRICE` | `Rs. 2500` | Available |
| **104** | Suite | `SUITE_ROOM_PRICE` | `Rs. 4000` | Available |

### Billing Formula & Booking Rules

- **Billing Formula:**
  ```text
  Total Amount = Room Price Per Day × Number of Stay Days
  ```
  *(Example: A 3-day stay in Deluxe Room `103` at `Rs. 2500/day` produces `2500 × 3 = Rs. 7500`.)*
- **Booking Constraints:**
  - Stay duration must be between `1` and `365` days (`MAX_STAY_DAYS`).
  - Only existing, unoccupied rooms with no active booking can be reserved.
  - Entering `0` at the room selection or billing prompt cancels the operation safely.

---

## 🛠️ Technology Stack

| Technology / Header | Purpose in This Project |
| :--- | :--- |
| **C++ (C++11 / C++17)** | Core implementation language using standard libraries only. |
| `<iostream>` | Console input/output (`std::cin`, `std::cout`, `std::getline`). |
| `<fstream>` | Persistent file reading (`std::ifstream`) and writing (`std::ofstream`). |
| `<sstream>` | Pipe-delimited record parsing (`std::stringstream`) and currency formatting (`std::ostringstream`). |
| `<string>` | Storing names, phone numbers, room types, and file lines (`std::string`, `std::stoi`, `std::stod`, `std::stoll`). |
| `<vector>` | Dynamic in-memory storage of `Room`, `Customer`, and `Booking` records. |
| `<iomanip>` | Tabular alignment (`std::setw`, `std::left`) and decimal formatting (`std::fixed`, `std::setprecision`). |
| `<limits>` | Integer overflow boundary checks (`std::numeric_limits<int>::min()/max()`). |
| `<cctype>` | Character validation (`std::isdigit`, `std::isalpha`). |
| **GCC / G++** | Compilation toolchain (tested with MinGW-W64 `g++` 8.1.0). |

---

## 🏗️ System Architecture

```mermaid
flowchart TD
    A["START"] --> B["Load rooms.txt, customers.txt, bookings.txt"]
    B --> C["Sync Room Availability with Bookings"]
    C --> D["Display Main Menu (Options 1 - 6)"]
    D --> E["Read & Validate Menu Choice"]
    E -->|"1: Book a Room"| F["Show Available Rooms & Validate Selection"]
    F -->|"Valid Room"| G["Collect & Validate Guest Name, Phone, Stay Days"]
    G --> H["Mark Room Occupied & Persist to rooms.txt, customers.txt, bookings.txt"]
    H --> D
    F -->|"0 / No Rooms Available"| D
    E -->|"2: View Available Rooms"| I["Display Unoccupied Rooms Table"] --> D
    E -->|"3: View Customer Details"| J["Display Saved Customer Records"] --> D
    E -->|"4: Generate Bill"| K["Lookup Booking & Print Hotel Invoice"] --> D
    E -->|"5: View All Bookings"| L["Display All Saved Bookings Table"] --> D
    E -->|"Invalid Choice"| M["Display Validation Error"] --> D
    E -->|"6: Exit System / EOF"| N["EXIT"]
```

---

## 💾 File Handling and Data Storage

The application relies on `<fstream>` (`std::ifstream` for reading and `std::ofstream` for writing) across three pipe-delimited (`|`) plain-text files. Pipe delimiters allow customer names containing spaces (such as `Ananya Sharma`) to be stored and parsed reliably.

| File | Schema (`\|`-Delimited) | Write Mode | Purpose |
| :--- | :--- | :--- | :--- |
| **`rooms.txt`** | `roomNumber\|roomType\|pricePerDay\|isAvailable` | `std::ios::trunc` via `saveRooms()` | Stores room catalog, daily rate, and current availability (`1` = Available, `0` = Occupied). |
| **`customers.txt`** | `customerId\|name\|phone\|roomNumber\|stayDays` | `std::ios::app` via `appendCustomerToFile()` | Appends each new customer permanently without overwriting past records. |
| **`bookings.txt`** | `bookingId\|customerId\|customerName\|phone\|roomNumber\|roomType\|stayDays\|pricePerDay\|totalAmount` | `std::ios::app` via `appendBookingToFile()` | Appends complete booking and invoice data permanently. |

### Startup & Persistence Lifecycle

1. **Startup Recovery:**
   - `loadRooms()` reads `rooms.txt`. If the file is missing or contains no valid rows, `initializeDefaultRooms()` populates rooms `101`–`104` and writes them via `saveRooms()`.
   - `loadCustomers()` and `loadBookings()` read existing lines safely, skipping malformed lines via `try/catch`, and call `ensureDataFileExists()` (`std::ios::app`) if a file does not exist yet.
   - `syncRoomStatusWithBookings()` ensures any room referenced in `bookings.txt` is marked occupied in `rooms.txt`.
2. **Updating & Appending:**
   - Booking a room rewrites `rooms.txt` with the updated availability flag (`std::ios::trunc`) and appends only the new records to `customers.txt` and `bookings.txt` (`std::ios::app`), preventing accidental loss of prior records.

---

## 📁 Project Directory Structure

```text
VirtualWorks-Internship-03-Hotel-Management/
│
├── main.cpp          # Complete C++ source code (constants, structs, validation, file I/O, menu)
├── rooms.txt         # Persisted room catalog and availability status
├── customers.txt     # Persisted customer records (initially empty)
├── bookings.txt      # Persisted booking & billing records (initially empty)
├── .gitignore        # Excludes compiled binaries (*.exe, *.out, *.o, *.obj)
└── README.md         # Project documentation
```

---

## 🚀 Installation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/dinesh37518/VirtualWorks-Internship-03-Hotel-Management.git
```

### Step 2: Navigate to the Project Directory

```bash
cd VirtualWorks-Internship-03-Hotel-Management
```

### Step 3: Compile the Program

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o hotel_management
```

> **Windows (Code::Blocks MinGW) Tip:** If `g++` is not in your system `PATH`, run:
> ```powershell
> $env:PATH = "C:\Program Files\CodeBlocks\MinGW\bin;" + $env:PATH
> g++ -std=c++17 -Wall -Wextra -pedantic -static main.cpp -o hotel_management.exe
> ```

### Step 4: Run the Application

- **Windows (PowerShell / Command Prompt):**
  ```powershell
  .\hotel_management.exe
  ```
- **Linux / macOS:**
  ```bash
  ./hotel_management
  ```

---

## 📖 How to Use the Application

1. **Launch the program** — Data files (`rooms.txt`, `customers.txt`, `bookings.txt`) are loaded automatically on startup.
2. **View available rooms** — Choose option `2` to inspect room numbers, categories, and daily rates.
3. **Book a room** — Choose option `1`, enter an available room number (e.g., `103`), and provide the guest's name, 10–15 digit phone number, and stay duration (`1`–`365` days).
4. **View customer details** — Choose option `3` to display all stored customer check-in records.
5. **Generate a bill** — Choose option `4`, enter the Room Number or Booking ID, and view the formatted `HOTEL INVOICE`.
6. **View all bookings** — Choose option `5` to see a summary table of all saved bookings.
7. **Exit safely** — Choose option `6` to close the application; all bookings and room statuses remain saved for the next launch.

---

## 📚 C++ Concepts Used

- **Structures (`struct`):** `Room`, `Customer`, and `Booking` group related attributes cleanly into custom record types.
- **Dynamic Containers (`std::vector`):** Stores variable numbers of rooms, customers, and bookings in memory without fixed array limits.
- **Modular Functions:** Separates input validation, record lookup, file I/O, menu rendering, and business logic into focused functions.
- **File Handling (`<fstream>`):** Uses `std::ifstream` and `std::ofstream` with `std::ios::app` and `std::ios::trunc` for durable storage.
- **Loops & Control Flow:** `while (true)` and `for` loops drive menu navigation, validation retries, and record iteration alongside `switch` and `if/else` branching.
- **String Handling & Parsing:** Uses `std::string`, `std::getline`, `std::stringstream`, `std::ostringstream`, and custom `trim()` / `formatAmount()` helpers.
- **Defensive Input Validation:** Combines `<limits>`, `<cctype>`, and `try/catch` around numeric conversions (`std::stoll`, `std::stoi`, `std::stod`) to prevent runtime crashes on malformed input or corrupted lines.

---

## 🧪 Testing and Verification

All test scenarios below were **compiled and executed** against `hotel_management.exe` (`g++` 8.1.0 with `-std=c++11` and `-std=c++17 -Wall -Wextra -pedantic`):

| Test Case | Executed Scenario & Observed Result | Status |
| :--- | :--- | :---: |
| **Clean Compilation** | Compiled `main.cpp` with `g++` under both `-Wall -Wextra -std=c++11` and `-std=c++17 -Wall -Wextra -pedantic` (`EXIT:0`, zero warnings). | ✅ Verified |
| **View Available Rooms** | Option `2` displayed rooms `101`–`104` with configured rates and `Available` status. | ✅ Verified |
| **Room Booking** | Option `1` booked Room `103` (`Rahul`, `9876543210`, `3` days), assigning Cust ID `1001` & Booking ID `5001`. | ✅ Verified |
| **Occupied Room Prevention** | Re-booking Room `103` in the same session and after restart returned `"Room 103 is already occupied"`. | ✅ Verified |
| **Customer Details Retrieval** | Option `3` displayed saved customer records on fresh run, after booking, and after restart. | ✅ Verified |
| **Bill Generation** | Option `4` for Room `103` computed `2500 × 3 = Rs. 7500` and printed the formatted invoice. | ✅ Verified |
| **File Storage & Append** | Subsequent booking (`101`, `Ananya Sharma`) appended Booking `#5002` without overwriting `#5001`. | ✅ Verified |
| **Persistence Across Restart** | Restarted executable and verified `103` remained occupied and saved records reloaded cleanly. | ✅ Verified |
| **Missing File Recovery** | Ran in an empty directory with no `.txt` files; safely recreated `rooms.txt` (`101`–`104`), `customers.txt`, and `bookings.txt`. | ✅ Verified |
| **Invalid Input Handling** | Rejected non-numeric menu choices (`abc`), invalid room (`999`), `\|` in name, short/alpha/zero phones, and `0`/`-2` days. | ✅ Verified |
| **Graceful Exit** | Option `6` exited cleanly with exit code `0`. | ✅ Verified |

---

## 🎯 Learning Outcomes

- Designing a complete, multi-module menu-driven console application in standard C++.
- Modeling real-world entities (`Room`, `Customer`, `Booking`) with `struct` and `std::vector`.
- Implementing persistent text-file storage and safe startup recovery with `<fstream>`.
- Writing defensive input validation and stream-safe parsing to eliminate infinite loops and crashes.
- Implementing accurate billing calculations and aligned console reports with `<iomanip>`.

---

## 🔮 Future Enhancements

*The items below represent potential future expansions and are **not** part of the current console implementation:*

- **Check-Out & Room Release Flow:** Allow checking out guests to mark occupied rooms back to `Available`.
- **Graphical User Interface (GUI):** Build a desktop interface using Qt or Dear ImGui.
- **Database Integration:** Migrate flat-file storage to SQLite or MySQL for relational queries.
- **Admin Authentication:** Add role-based login for hotel staff and administrators.
- **Booking Search & Date Calendar:** Filter bookings by date range, check-in/check-out calendar, and guest name.
- **Payment Gateway & Tax Support:** Support GST/tax breakdowns, discounts, and digital payment tracking.

---

## 👨‍💻 Author and Internship Information

Author: [@dinesh37518](https://github.com/dinesh37518)  
GitHub Profile: https://github.com/dinesh37518  
Project: Hotel Management System  
Internship: C++ Programming Internship  
Organization: VirtualWorks  
Programming Language: C++
