// ============================================================
// Project : Hotel Management System (VirtualWorks Task 3)
// Author  : Dineshkumar M
// ============================================================

#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

// ============================================================
// Configurable Constants
// ============================================================
const double SINGLE_ROOM_PRICE = 1000.0;
const double DOUBLE_ROOM_PRICE = 1800.0;
const double DELUXE_ROOM_PRICE = 2500.0;
const double SUITE_ROOM_PRICE  = 4000.0;

const std::string ROOMS_FILE     = "rooms.txt";
const std::string CUSTOMERS_FILE = "customers.txt";
const std::string BOOKINGS_FILE  = "bookings.txt";

const int STARTING_CUSTOMER_ID = 1001;
const int STARTING_BOOKING_ID  = 5001;
const int MAX_STAY_DAYS        = 365;

// ============================================================
// Data Structures
// ============================================================
struct Room {
    int roomNumber;
    std::string roomType;
    double pricePerDay;
    bool isAvailable;
};

struct Customer {
    int customerId;
    std::string name;
    std::string phone;
    int roomNumber;
    int stayDays;
};

struct Booking {
    int bookingId;
    int customerId;
    std::string customerName;
    std::string phone;
    int roomNumber;
    std::string roomType;
    int stayDays;
    double pricePerDay;
    double totalAmount;
};

// ============================================================
// Utility & Input Validation Helpers
// ============================================================
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::string formatAmount(double amount) {
    std::ostringstream oss;
    double rounded = static_cast<long long>(amount + 0.5);
    if (amount >= 0 && (amount - rounded > -0.001 && amount - rounded < 0.001)) {
        oss << static_cast<long long>(rounded);
    } else {
        oss << std::fixed << std::setprecision(2) << amount;
    }
    return oss.str();
}

bool readLineSafe(const std::string& prompt, std::string& outLine) {
    std::cout << prompt;
    if (!std::getline(std::cin, outLine)) {
        return false;
    }
    outLine = trim(outLine);
    return true;
}

bool parseStrictInt(const std::string& text, int& outValue) {
    if (text.empty()) {
        return false;
    }

    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text.size() == 1) {
            return false;
        }
        start = 1;
    }

    for (size_t i = start; i < text.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }

    try {
        size_t pos = 0;
        long long val = std::stoll(text, &pos);
        if (pos != text.size()) {
            return false;
        }
        if (val < std::numeric_limits<int>::min() ||
            val > std::numeric_limits<int>::max()) {
            return false;
        }
        outValue = static_cast<int>(val);
        return true;
    } catch (...) {
        return false;
    }
}

bool readIntSafe(const std::string& prompt, int& outValue) {
    std::string input;
    while (true) {
        if (!readLineSafe(prompt, input)) {
            return false;
        }
        if (parseStrictInt(input, outValue)) {
            return true;
        }
        std::cout << "Invalid input. Please enter a valid integer.\n";
    }
}

bool isValidCustomerName(const std::string& name) {
    if (name.empty()) {
        return false;
    }
    if (name.find('|') != std::string::npos) {
        return false;
    }

    bool hasLetter = false;
    for (size_t i = 0; i < name.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(name[i]);
        if (std::isalpha(ch)) {
            hasLetter = true;
        } else if (ch == ' ' || ch == '.' || ch == '-' || ch == '\'') {
            continue;
        } else {
            return false;
        }
    }
    return hasLetter;
}

bool isValidPhoneNumber(const std::string& phone) {
    if (phone.size() < 10 || phone.size() > 15) {
        return false;
    }

    bool allZero = true;
    for (size_t i = 0; i < phone.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(phone[i]);
        if (!std::isdigit(ch)) {
            return false;
        }
        if (ch != '0') {
            allZero = false;
        }
    }
    return !allZero;
}

// ============================================================
// Room & Record Lookup Helpers
// ============================================================
Room* findRoomByNumber(std::vector<Room>& rooms, int roomNumber) {
    for (size_t i = 0; i < rooms.size(); ++i) {
        if (rooms[i].roomNumber == roomNumber) {
            return &rooms[i];
        }
    }
    return nullptr;
}

bool hasBookingForRoom(const std::vector<Booking>& bookings, int roomNumber) {
    for (size_t i = 0; i < bookings.size(); ++i) {
        if (bookings[i].roomNumber == roomNumber) {
            return true;
        }
    }
    return false;
}

int getNextCustomerId(const std::vector<Customer>& customers) {
    int maxId = STARTING_CUSTOMER_ID - 1;
    for (size_t i = 0; i < customers.size(); ++i) {
        if (customers[i].customerId > maxId) {
            maxId = customers[i].customerId;
        }
    }
    return maxId + 1;
}

int getNextBookingId(const std::vector<Booking>& bookings) {
    int maxId = STARTING_BOOKING_ID - 1;
    for (size_t i = 0; i < bookings.size(); ++i) {
        if (bookings[i].bookingId > maxId) {
            maxId = bookings[i].bookingId;
        }
    }
    return maxId + 1;
}

// ============================================================
// File Handling & Data Persistence
// ============================================================
void initializeDefaultRooms(std::vector<Room>& rooms) {
    rooms.clear();
    rooms.push_back({101, "Single", SINGLE_ROOM_PRICE, true});
    rooms.push_back({102, "Double", DOUBLE_ROOM_PRICE, true});
    rooms.push_back({103, "Deluxe", DELUXE_ROOM_PRICE, true});
    rooms.push_back({104, "Suite",  SUITE_ROOM_PRICE,  true});
}

bool saveRooms(const std::vector<Room>& rooms) {
    std::ofstream outFile(ROOMS_FILE.c_str(), std::ios::trunc);
    if (!outFile.is_open()) {
        std::cout << "Warning: Unable to open '" << ROOMS_FILE
                  << "' for saving room data.\n";
        return false;
    }

    for (size_t i = 0; i < rooms.size(); ++i) {
        outFile << rooms[i].roomNumber << "|"
                << rooms[i].roomType << "|"
                << formatAmount(rooms[i].pricePerDay) << "|"
                << (rooms[i].isAvailable ? 1 : 0) << "\n";
    }

    if (!outFile.good()) {
        std::cout << "Warning: Error occurred while writing to '" << ROOMS_FILE << "'.\n";
        return false;
    }
    return true;
}

void ensureDataFileExists(const std::string& filename) {
    std::ifstream checkFile(filename.c_str());
    if (checkFile.is_open()) {
        return;
    }
    std::ofstream createFile(filename.c_str(), std::ios::app);
    if (!createFile.is_open()) {
        std::cout << "Warning: Unable to create missing data file '" << filename << "'.\n";
    }
}

void loadRooms(std::vector<Room>& rooms) {
    rooms.clear();
    std::ifstream inFile(ROOMS_FILE.c_str());
    if (!inFile.is_open()) {
        std::cout << "Notice: '" << ROOMS_FILE
                  << "' not found. Initializing default hotel rooms.\n";
        initializeDefaultRooms(rooms);
        saveRooms(rooms);
        return;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string numStr, typeStr, priceStr, availStr;
        if (!std::getline(ss, numStr, '|') ||
            !std::getline(ss, typeStr, '|') ||
            !std::getline(ss, priceStr, '|') ||
            !std::getline(ss, availStr)) {
            continue;
        }

        try {
            int roomNum = std::stoi(trim(numStr));
            std::string roomType = trim(typeStr);
            double price = std::stod(trim(priceStr));
            int avail = std::stoi(trim(availStr));

            if (roomNum <= 0 || roomType.empty() || price <= 0.0 ||
                (avail != 0 && avail != 1)) {
                continue;
            }

            rooms.push_back({roomNum, roomType, price, avail == 1});
        } catch (...) {
            continue;
        }
    }

    if (rooms.empty()) {
        std::cout << "Notice: '" << ROOMS_FILE
                  << "' contained no valid room records. Initializing default rooms.\n";
        initializeDefaultRooms(rooms);
        saveRooms(rooms);
    }
}

void loadCustomers(std::vector<Customer>& customers) {
    customers.clear();
    std::ifstream inFile(CUSTOMERS_FILE.c_str());
    if (!inFile.is_open()) {
        ensureDataFileExists(CUSTOMERS_FILE);
        return;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string idStr, nameStr, phoneStr, roomStr, daysStr;
        if (!std::getline(ss, idStr, '|') ||
            !std::getline(ss, nameStr, '|') ||
            !std::getline(ss, phoneStr, '|') ||
            !std::getline(ss, roomStr, '|') ||
            !std::getline(ss, daysStr)) {
            continue;
        }

        try {
            int custId = std::stoi(trim(idStr));
            std::string name = trim(nameStr);
            std::string phone = trim(phoneStr);
            int roomNum = std::stoi(trim(roomStr));
            int days = std::stoi(trim(daysStr));

            if (custId <= 0 || name.empty() || phone.empty() ||
                roomNum <= 0 || days <= 0) {
                continue;
            }

            customers.push_back({custId, name, phone, roomNum, days});
        } catch (...) {
            continue;
        }
    }
}

void loadBookings(std::vector<Booking>& bookings) {
    bookings.clear();
    std::ifstream inFile(BOOKINGS_FILE.c_str());
    if (!inFile.is_open()) {
        ensureDataFileExists(BOOKINGS_FILE);
        return;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string bIdStr, cIdStr, nameStr, phoneStr, roomStr, typeStr, daysStr, priceStr, totalStr;
        if (!std::getline(ss, bIdStr, '|') ||
            !std::getline(ss, cIdStr, '|') ||
            !std::getline(ss, nameStr, '|') ||
            !std::getline(ss, phoneStr, '|') ||
            !std::getline(ss, roomStr, '|') ||
            !std::getline(ss, typeStr, '|') ||
            !std::getline(ss, daysStr, '|') ||
            !std::getline(ss, priceStr, '|') ||
            !std::getline(ss, totalStr)) {
            continue;
        }

        try {
            int bId = std::stoi(trim(bIdStr));
            int cId = std::stoi(trim(cIdStr));
            std::string name = trim(nameStr);
            std::string phone = trim(phoneStr);
            int roomNum = std::stoi(trim(roomStr));
            std::string rType = trim(typeStr);
            int days = std::stoi(trim(daysStr));
            double price = std::stod(trim(priceStr));
            double total = std::stod(trim(totalStr));

            if (bId <= 0 || cId <= 0 || name.empty() || phone.empty() ||
                roomNum <= 0 || rType.empty() || days <= 0 || price <= 0.0) {
                continue;
            }

            bookings.push_back({bId, cId, name, phone, roomNum, rType, days, price, total});
        } catch (...) {
            continue;
        }
    }
}

bool appendCustomerToFile(const Customer& customer) {
    std::ofstream outFile(CUSTOMERS_FILE.c_str(), std::ios::app);
    if (!outFile.is_open()) {
        std::cout << "Error: Unable to open '" << CUSTOMERS_FILE
                  << "' to save customer record.\n";
        return false;
    }

    outFile << customer.customerId << "|"
            << customer.name << "|"
            << customer.phone << "|"
            << customer.roomNumber << "|"
            << customer.stayDays << "\n";

    if (!outFile.good()) {
        std::cout << "Error: Failed to write customer record to '" << CUSTOMERS_FILE << "'.\n";
        return false;
    }
    return true;
}

bool appendBookingToFile(const Booking& booking) {
    std::ofstream outFile(BOOKINGS_FILE.c_str(), std::ios::app);
    if (!outFile.is_open()) {
        std::cout << "Error: Unable to open '" << BOOKINGS_FILE
                  << "' to save booking record.\n";
        return false;
    }

    outFile << booking.bookingId << "|"
            << booking.customerId << "|"
            << booking.customerName << "|"
            << booking.phone << "|"
            << booking.roomNumber << "|"
            << booking.roomType << "|"
            << booking.stayDays << "|"
            << formatAmount(booking.pricePerDay) << "|"
            << formatAmount(booking.totalAmount) << "\n";

    if (!outFile.good()) {
        std::cout << "Error: Failed to write booking record to '" << BOOKINGS_FILE << "'.\n";
        return false;
    }
    return true;
}

void syncRoomStatusWithBookings(std::vector<Room>& rooms, const std::vector<Booking>& bookings) {
    bool changed = false;
    for (size_t i = 0; i < rooms.size(); ++i) {
        if (hasBookingForRoom(bookings, rooms[i].roomNumber) && rooms[i].isAvailable) {
            rooms[i].isAvailable = false;
            changed = true;
        }
    }
    if (changed) {
        saveRooms(rooms);
    }
}

// ============================================================
// Core Features
// ============================================================
void displayMenu() {
    std::cout << "\n========================================\n"
              << "          HOTEL MANAGEMENT SYSTEM\n"
              << "========================================\n\n"
              << "1. Book a Room\n"
              << "2. View Available Rooms\n"
              << "3. View Customer Details\n"
              << "4. Generate Bill\n"
              << "5. View All Bookings\n"
              << "6. Exit System\n\n"
              << "========================================\n\n";
}

int viewAvailableRooms(const std::vector<Room>& rooms) {
    std::cout << "\n------------------------------------------------------------\n"
              << "                     AVAILABLE ROOMS\n"
              << "------------------------------------------------------------\n"
              << std::left
              << std::setw(12) << "Room No."
              << std::setw(14) << "Room Type"
              << std::setw(18) << "Price/Day (Rs.)"
              << std::setw(14) << "Status" << "\n"
              << "------------------------------------------------------------\n";

    int availableCount = 0;
    for (size_t i = 0; i < rooms.size(); ++i) {
        if (rooms[i].isAvailable) {
            std::cout << std::left
                      << std::setw(12) << rooms[i].roomNumber
                      << std::setw(14) << rooms[i].roomType
                      << std::setw(18) << ("Rs. " + formatAmount(rooms[i].pricePerDay))
                      << std::setw(14) << "Available" << "\n";
            ++availableCount;
        }
    }

    if (availableCount == 0) {
        std::cout << "No rooms are currently available. All rooms are occupied.\n";
    }
    std::cout << "------------------------------------------------------------\n";
    return availableCount;
}

void bookRoom(std::vector<Room>& rooms,
              std::vector<Customer>& customers,
              std::vector<Booking>& bookings) {
    int availableCount = viewAvailableRooms(rooms);
    if (availableCount == 0) {
        std::cout << "Booking cannot proceed because no rooms are available.\n";
        return;
    }

    Room* selectedRoom = nullptr;
    while (true) {
        int roomNum = 0;
        if (!readIntSafe("Enter Room Number to book (0 to cancel): ", roomNum)) {
            return;
        }
        if (roomNum == 0) {
            std::cout << "Booking cancelled.\n";
            return;
        }

        selectedRoom = findRoomByNumber(rooms, roomNum);
        if (selectedRoom == nullptr) {
            std::cout << "Error: Room number " << roomNum
                      << " does not exist. Please enter a valid room number.\n";
            continue;
        }

        if (!selectedRoom->isAvailable || hasBookingForRoom(bookings, roomNum)) {
            std::cout << "Error: Room " << roomNum
                      << " is already occupied. Please select an available room.\n";
            continue;
        }
        break;
    }

    std::string customerName;
    while (true) {
        if (!readLineSafe("Enter Customer Name: ", customerName)) {
            return;
        }
        if (isValidCustomerName(customerName)) {
            break;
        }
        std::cout << "Invalid name. Use letters and spaces only (cannot be empty or contain '|').\n";
    }

    std::string phoneNumber;
    while (true) {
        if (!readLineSafe("Enter Phone Number (10-15 digits): ", phoneNumber)) {
            return;
        }
        if (isValidPhoneNumber(phoneNumber)) {
            break;
        }
        std::cout << "Invalid phone number. Please enter 10 to 15 digits only.\n";
    }

    int stayDays = 0;
    while (true) {
        if (!readIntSafe("Enter Number of Stay Days: ", stayDays)) {
            return;
        }
        if (stayDays <= 0) {
            std::cout << "Invalid stay duration. Number of days must be greater than 0.\n";
            continue;
        }
        if (stayDays > MAX_STAY_DAYS) {
            std::cout << "Invalid stay duration. Maximum allowed stay is "
                      << MAX_STAY_DAYS << " days.\n";
            continue;
        }
        break;
    }

    int customerId = getNextCustomerId(customers);
    int bookingId  = getNextBookingId(bookings);
    double totalAmount = selectedRoom->pricePerDay * stayDays;

    Customer newCustomer = {
        customerId,
        customerName,
        phoneNumber,
        selectedRoom->roomNumber,
        stayDays
    };

    Booking newBooking = {
        bookingId,
        customerId,
        customerName,
        phoneNumber,
        selectedRoom->roomNumber,
        selectedRoom->roomType,
        stayDays,
        selectedRoom->pricePerDay,
        totalAmount
    };

    selectedRoom->isAvailable = false;
    customers.push_back(newCustomer);
    bookings.push_back(newBooking);

    bool roomsSaved    = saveRooms(rooms);
    bool customerSaved = appendCustomerToFile(newCustomer);
    bool bookingSaved  = appendBookingToFile(newBooking);

    if (!roomsSaved || !customerSaved || !bookingSaved) {
        std::cout << "Warning: Booking recorded in memory, but one or more file updates failed.\n";
    }

    std::cout << "\n========================================\n"
              << "          BOOKING CONFIRMED!\n"
              << "========================================\n"
              << "Booking ID    : " << newBooking.bookingId << "\n"
              << "Customer ID   : " << newBooking.customerId << "\n"
              << "Customer Name : " << newBooking.customerName << "\n"
              << "Phone Number  : " << newBooking.phone << "\n"
              << "Room Number   : " << newBooking.roomNumber << "\n"
              << "Room Type     : " << newBooking.roomType << "\n"
              << "Stay Duration : " << newBooking.stayDays
              << (newBooking.stayDays == 1 ? " Day" : " Days") << "\n"
              << "Price Per Day : Rs. " << formatAmount(newBooking.pricePerDay) << "\n"
              << "Total Amount  : Rs. " << formatAmount(newBooking.totalAmount) << "\n"
              << "========================================\n";
}

void viewCustomerDetails(const std::vector<Customer>& customers) {
    std::cout << "\n------------------------------------------------------------------------\n"
              << "                           CUSTOMER DETAILS\n"
              << "------------------------------------------------------------------------\n";

    if (customers.empty()) {
        std::cout << "No customer records found.\n"
                  << "------------------------------------------------------------------------\n";
        return;
    }

    std::cout << std::left
              << std::setw(10) << "Cust ID"
              << std::setw(24) << "Customer Name"
              << std::setw(18) << "Phone Number"
              << std::setw(10) << "Room No."
              << std::setw(10) << "Stay Days" << "\n"
              << "------------------------------------------------------------------------\n";

    for (size_t i = 0; i < customers.size(); ++i) {
        std::cout << std::left
                  << std::setw(10) << customers[i].customerId
                  << std::setw(24) << customers[i].name
                  << std::setw(18) << customers[i].phone
                  << std::setw(10) << customers[i].roomNumber
                  << std::setw(10) << customers[i].stayDays << "\n";
    }
    std::cout << "------------------------------------------------------------------------\n";
}

void generateBill(const std::vector<Booking>& bookings) {
    if (bookings.empty()) {
        std::cout << "\nNo bookings found. Please book a room before generating a bill.\n";
        return;
    }

    std::cout << "\nActive Booked Rooms: ";
    for (size_t i = 0; i < bookings.size(); ++i) {
        std::cout << bookings[i].roomNumber
                  << " (Booking #" << bookings[i].bookingId << ")";
        if (i + 1 < bookings.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "\n";

    int searchKey = 0;
    if (!readIntSafe("Enter Room Number or Booking ID to generate bill (0 to cancel): ", searchKey)) {
        return;
    }
    if (searchKey == 0) {
        std::cout << "Bill generation cancelled.\n";
        return;
    }

    const Booking* matched = nullptr;
    for (size_t i = 0; i < bookings.size(); ++i) {
        if (bookings[i].bookingId == searchKey || bookings[i].roomNumber == searchKey) {
            matched = &bookings[i];
            break;
        }
    }

    if (matched == nullptr) {
        std::cout << "Error: No booking found for Room Number / Booking ID " << searchKey << ".\n";
        return;
    }

    double calculatedTotal = matched->pricePerDay * matched->stayDays;

    std::cout << "\n========================================\n"
              << "             HOTEL INVOICE\n"
              << "========================================\n\n"
              << "Booking ID    : " << matched->bookingId << "\n"
              << "Customer Name : " << matched->customerName << "\n"
              << "Room Number   : " << matched->roomNumber << "\n"
              << "Room Type     : " << matched->roomType << "\n"
              << "Stay Duration : " << matched->stayDays
              << (matched->stayDays == 1 ? " Day" : " Days") << "\n"
              << "Price Per Day : Rs. " << formatAmount(matched->pricePerDay) << "\n"
              << "----------------------------------------\n"
              << "Total Amount  : Rs. " << formatAmount(calculatedTotal) << "\n"
              << "========================================\n";
}

void viewAllBookings(const std::vector<Booking>& bookings) {
    std::cout << "\n-----------------------------------------------------------------------------------------\n"
              << "                                    ALL BOOKINGS\n"
              << "-----------------------------------------------------------------------------------------\n";

    if (bookings.empty()) {
        std::cout << "No booking records found.\n"
                  << "-----------------------------------------------------------------------------------------\n";
        return;
    }

    std::cout << std::left
              << std::setw(11) << "BookingID"
              << std::setw(22) << "Customer Name"
              << std::setw(16) << "Phone"
              << std::setw(10) << "Room No."
              << std::setw(10) << "Type"
              << std::setw(8)  << "Days"
              << std::setw(12) << "Total (Rs.)" << "\n"
              << "-----------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < bookings.size(); ++i) {
        std::cout << std::left
                  << std::setw(11) << bookings[i].bookingId
                  << std::setw(22) << bookings[i].customerName
                  << std::setw(16) << bookings[i].phone
                  << std::setw(10) << bookings[i].roomNumber
                  << std::setw(10) << bookings[i].roomType
                  << std::setw(8)  << bookings[i].stayDays
                  << std::setw(12) << ("Rs. " + formatAmount(bookings[i].totalAmount)) << "\n";
    }
    std::cout << "-----------------------------------------------------------------------------------------\n";
}

// ============================================================
// Application Entry Point
// ============================================================
int main() {
    std::vector<Room> rooms;
    std::vector<Customer> customers;
    std::vector<Booking> bookings;

    // Load persisted data on startup
    loadRooms(rooms);
    loadCustomers(customers);
    loadBookings(bookings);
    syncRoomStatusWithBookings(rooms, bookings);

    int choice = 0;
    while (true) {
        displayMenu();
        if (!readIntSafe("Enter your choice: ", choice)) {
            std::cout << "\nInput stream closed. Exiting Hotel Management System.\n";
            break;
        }

        switch (choice) {
            case 1:
                bookRoom(rooms, customers, bookings);
                break;
            case 2:
                viewAvailableRooms(rooms);
                break;
            case 3:
                viewCustomerDetails(customers);
                break;
            case 4:
                generateBill(bookings);
                break;
            case 5:
                viewAllBookings(bookings);
                break;
            case 6:
                std::cout << "\nThank you for using the Hotel Management System. Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please select a number between 1 and 6.\n";
                break;
        }
    }

    return 0;
}
