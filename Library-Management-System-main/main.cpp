#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <ctime>

using namespace std;

// ============================================================================
// HELPER FUNCTIONS FOR UTILITY AND INPUT VALIDATION
// ============================================================================

// Sanitize string to remove pipe characters used as delimiters
string sanitizeInput(const string& str) {
    string clean = str;
    replace(clean.begin(), clean.end(), '|', '-');
    return clean;
}

// Case-insensitive string search helper
bool containsIgnoreCase(const string& haystack, const string& needle) {
    string h = haystack;
    string n = needle;
    transform(h.begin(), h.end(), h.begin(), ::tolower);
    transform(n.begin(), n.end(), n.begin(), ::tolower);
    return h.find(n) != string::npos;
}

// Get current date string formatted as YYYY-MM-DD
string getCurrentDateStr() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << 1900 + ltm->tm_year << "-"
       << setfill('0') << setw(2) << 1 + ltm->tm_mon << "-"
       << setfill('0') << setw(2) << ltm->tm_mday;
    return ss.str();
}

// Robust integer input reading function
int getValidIntInput(const string& prompt, int minValue = 1) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minValue) {
                // Clear leftover newline character in input buffer
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            } else {
                cout << "  [!] Input must be at least " << minValue << ". Please try again.\n";
            }
        } else {
            cout << "  [!] Invalid numeric input. Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Robust string input reading function
string getValidStringInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        // Trim leading and trailing whitespace
        size_t start = input.find_first_not_of(" \t\r\n");
        if (start != string::npos) {
            size_t end = input.find_last_not_of(" \t\r\n");
            input = input.substr(start, end - start + 1);
            if (!input.empty()) {
                return sanitizeInput(input);
            }
        }
        cout << "  [!] Input cannot be empty. Please try again.\n";
    }
}

// ============================================================================
// DOMAIN CLASSES: Book, Member, BorrowRecord
// ============================================================================

class Book {
private:
    int bookID;
    string title;
    string author;
    string category;
    bool isAvailable;

public:
    Book() : bookID(0), isAvailable(true) {}
    Book(int id, string t, string a, string c, bool avail = true)
        : bookID(id), title(t), author(a), category(c), isAvailable(avail) {}

    // Getters & Setters
    int getBookID() const { return bookID; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getCategory() const { return category; }
    bool getIsAvailable() const { return isAvailable; }
    void setIsAvailable(bool avail) { isAvailable = avail; }

    // Display row format
    void displayRow() const {
        cout << "| " << setw(7) << right << bookID << " "
             << "| " << setw(30) << left << (title.length() > 30 ? title.substr(0, 27) + "..." : title)
             << "| " << setw(22) << left << (author.length() > 22 ? author.substr(0, 19) + "..." : author)
             << "| " << setw(15) << left << (category.length() > 15 ? category.substr(0, 12) + "..." : category)
             << "| " << setw(11) << left << (isAvailable ? "Available" : "Issued") << " |\n";
    }

    // Serialization for File I/O (Pipe delimited)
    string toFileString() const {
        stringstream ss;
        ss << bookID << "|" << title << "|" << author << "|" << category << "|" << (isAvailable ? 1 : 0);
        return ss.str();
    }

    // Deserialization from File I/O
    static bool fromFileString(const string& line, Book& book) {
        if (line.empty()) return false;
        stringstream ss(line);
        string idStr, t, a, c, availStr;
        if (getline(ss, idStr, '|') &&
            getline(ss, t, '|') &&
            getline(ss, a, '|') &&
            getline(ss, c, '|') &&
            getline(ss, availStr, '|')) {
            try {
                int id = stoi(idStr);
                bool avail = (stoi(availStr) != 0);
                book = Book(id, t, a, c, avail);
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }
};

class Member {
private:
    int memberID;
    string name;
    string contact;

public:
    Member() : memberID(0) {}
    Member(int id, string n, string c)
        : memberID(id), name(n), contact(c) {}

    // Getters
    int getMemberID() const { return memberID; }
    string getName() const { return name; }
    string getContact() const { return contact; }

    // Display row format
    void displayRow() const {
        cout << "| " << setw(9) << right << memberID << " "
             << "| " << setw(30) << left << (name.length() > 30 ? name.substr(0, 27) + "..." : name)
             << "| " << setw(22) << left << (contact.length() > 22 ? contact.substr(0, 19) + "..." : contact) << " |\n";
    }

    // Serialization for File I/O
    string toFileString() const {
        stringstream ss;
        ss << memberID << "|" << name << "|" << contact;
        return ss.str();
    }

    // Deserialization from File I/O
    static bool fromFileString(const string& line, Member& member) {
        if (line.empty()) return false;
        stringstream ss(line);
        string idStr, n, c;
        if (getline(ss, idStr, '|') &&
            getline(ss, n, '|') &&
            getline(ss, c, '|')) {
            try {
                int id = stoi(idStr);
                member = Member(id, n, c);
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }
};

class BorrowRecord {
private:
    int bookID;
    int memberID;
    string issueDate;

public:
    BorrowRecord() : bookID(0), memberID(0) {}
    BorrowRecord(int bId, int mId, string date)
        : bookID(bId), memberID(mId), issueDate(date) {}

    // Getters
    int getBookID() const { return bookID; }
    int getMemberID() const { return memberID; }
    string getIssueDate() const { return issueDate; }

    // Serialization for File I/O
    string toFileString() const {
        stringstream ss;
        ss << bookID << "|" << memberID << "|" << issueDate;
        return ss.str();
    }

    // Deserialization from File I/O
    static bool fromFileString(const string& line, BorrowRecord& record) {
        if (line.empty()) return false;
        stringstream ss(line);
        string bIdStr, mIdStr, date;
        if (getline(ss, bIdStr, '|') &&
            getline(ss, mIdStr, '|') &&
            getline(ss, date, '|')) {
            try {
                int bId = stoi(bIdStr);
                int mId = stoi(mIdStr);
                record = BorrowRecord(bId, mId, date);
                return true;
            } catch (...) {
                return false;
            }
        }
        return false;
    }
};

// ============================================================================
// LIBRARY SYSTEM MANAGEMENT CLASS
// ============================================================================

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    vector<BorrowRecord> borrowRecords;

    const string booksFilename = "books.dat";
    const string membersFilename = "members.dat";
    const string borrowingFilename = "borrowing.dat";

    // Internal lookup helpers
    int findBookIndex(int id) const {
        for (size_t i = 0; i < books.size(); ++i) {
            if (books[i].getBookID() == id) return static_cast<int>(i);
        }
        return -1;
    }

    int findMemberIndex(int id) const {
        for (size_t i = 0; i < members.size(); ++i) {
            if (members[i].getMemberID() == id) return static_cast<int>(i);
        }
        return -1;
    }

    int findBorrowRecordIndex(int bookId) const {
        for (size_t i = 0; i < borrowRecords.size(); ++i) {
            if (borrowRecords[i].getBookID() == bookId) return static_cast<int>(i);
        }
        return -1;
    }

public:
    Library() {
        loadAllData();
    }

    // ------------------------------------------------------------------------
    // DATA PERSISTENCE METHODS (FILE HANDLING)
    // ------------------------------------------------------------------------

    void loadAllData() {
        books.clear();
        members.clear();
        borrowRecords.clear();

        // Load Books
        ifstream bFile(booksFilename);
        if (bFile.is_open()) {
            string line;
            while (getline(bFile, line)) {
                Book b;
                if (Book::fromFileString(line, b)) {
                    books.push_back(b);
                }
            }
            bFile.close();
        }

        // Load Members
        ifstream mFile(membersFilename);
        if (mFile.is_open()) {
            string line;
            while (getline(mFile, line)) {
                Member m;
                if (Member::fromFileString(line, m)) {
                    members.push_back(m);
                }
            }
            mFile.close();
        }

        // Load Borrow Records
        ifstream brFile(borrowingFilename);
        if (brFile.is_open()) {
            string line;
            while (getline(brFile, line)) {
                BorrowRecord br;
                if (BorrowRecord::fromFileString(line, br)) {
                    borrowRecords.push_back(br);
                }
            }
            brFile.close();
        }
    }

    void saveAllData() const {
        // Save Books
        ofstream bFile(booksFilename, ios::trunc);
        if (bFile.is_open()) {
            for (const auto& b : books) {
                bFile << b.toFileString() << "\n";
            }
            bFile.close();
        }

        // Save Members
        ofstream mFile(membersFilename, ios::trunc);
        if (mFile.is_open()) {
            for (const auto& m : members) {
                mFile << m.toFileString() << "\n";
            }
            mFile.close();
        }

        // Save Borrow Records
        ofstream brFile(borrowingFilename, ios::trunc);
        if (brFile.is_open()) {
            for (const auto& br : borrowRecords) {
                brFile << br.toFileString() << "\n";
            }
            brFile.close();
        }
    }

    // ------------------------------------------------------------------------
    // FEATURE 1: ADD BOOK
    // ------------------------------------------------------------------------

    void addBook() {
        cout << "\n=======================================================\n";
        cout << "                    ADD NEW BOOK                       \n";
        cout << "=======================================================\n";

        int id = getValidIntInput("  Enter Book ID: ");
        if (findBookIndex(id) != -1) {
            cout << "\n  [ERROR] Book ID " << id << " already exists! Duplicate IDs are not allowed.\n";
            return;
        }

        string title = getValidStringInput("  Enter Book Title: ");
        string author = getValidStringInput("  Enter Author Name: ");
        string category = getValidStringInput("  Enter Category/Genre: ");

        books.emplace_back(id, title, author, category, true);
        saveAllData();

        cout << "\n  [SUCCESS] Book '" << title << "' (ID: " << id << ") successfully added!\n";
    }

    // ------------------------------------------------------------------------
    // FEATURE 2: DISPLAY ALL BOOKS
    // ------------------------------------------------------------------------

    void displayAllBooks() const {
        cout << "\n========================================================================================\n";
        cout << "                                   ALL LIBRARY BOOKS                                    \n";
        cout << "========================================================================================\n";

        if (books.empty()) {
            cout << "  No books currently registered in the library.\n";
            cout << "========================================================================================\n";
            return;
        }

        cout << "+---------+-------------------------------+------------------------+-----------------+-------------+\n";
        cout << "| Book ID | Title                         | Author                 | Category        | Status      |\n";
        cout << "+---------+-------------------------------+------------------------+-----------------+-------------+\n";

        for (const auto& b : books) {
            b.displayRow();
        }

        cout << "+---------+-------------------------------+------------------------+-----------------+-------------+\n";
        cout << "  Total Books: " << books.size() << "\n";
    }

    // ------------------------------------------------------------------------
    // FEATURE 3: SEARCH BOOK
    // ------------------------------------------------------------------------

    void searchBook() const {
        cout << "\n=======================================================\n";
        cout << "                     SEARCH BOOK                       \n";
        cout << "=======================================================\n";
        cout << "  1. Search by Title\n";
        cout << "  2. Search by Author\n";
        cout << "-------------------------------------------------------\n";

        int choice = getValidIntInput("  Enter your choice (1-2): ", 1);

        if (choice != 1 && choice != 2) {
            cout << "  [ERROR] Invalid choice. Returning to main menu.\n";
            return;
        }

        string keyword;
        if (choice == 1) {
            keyword = getValidStringInput("  Enter Title to search: ");
        } else {
            keyword = getValidStringInput("  Enter Author Name to search: ");
        }

        vector<Book> matches;
        for (const auto& b : books) {
            if (choice == 1 && containsIgnoreCase(b.getTitle(), keyword)) {
                matches.push_back(b);
            } else if (choice == 2 && containsIgnoreCase(b.getAuthor(), keyword)) {
                matches.push_back(b);
            }
        }

        cout << "\n----------------------------------------------------------------------------------------\n";
        cout << "                                     SEARCH RESULTS                                     \n";
        cout << "----------------------------------------------------------------------------------------\n";

        if (matches.empty()) {
            cout << "  No matching books found for search query: '" << keyword << "'\n";
            cout << "----------------------------------------------------------------------------------------\n";
            return;
        }

        cout << "+---------+-------------------------------+------------------------+-----------------+-------------+\n";
        cout << "| Book ID | Title                         | Author                 | Category        | Status      |\n";
        cout << "+---------+-------------------------------+------------------------+-----------------+-------------+\n";

        for (const auto& b : matches) {
            b.displayRow();
        }

        cout << "+---------+-------------------------------+------------------------+-----------------+-------------+\n";
        cout << "  Found " << matches.size() << " matching record(s).\n";
    }

    // ------------------------------------------------------------------------
    // FEATURE 4: ADD MEMBER
    // ------------------------------------------------------------------------

    void addMember() {
        cout << "\n=======================================================\n";
        cout << "                   REGISTER MEMBER                     \n";
        cout << "=======================================================\n";

        int id = getValidIntInput("  Enter Member ID: ");
        if (findMemberIndex(id) != -1) {
            cout << "\n  [ERROR] Member ID " << id << " already exists! Duplicate IDs are not allowed.\n";
            return;
        }

        string name = getValidStringInput("  Enter Member Name: ");
        string contact = getValidStringInput("  Enter Phone/Contact Details: ");

        members.emplace_back(id, name, contact);
        saveAllData();

        cout << "\n  [SUCCESS] Member '" << name << "' (ID: " << id << ") registered successfully!\n";
    }

    // ------------------------------------------------------------------------
    // FEATURE 5: DISPLAY ALL MEMBERS
    // ------------------------------------------------------------------------

    void displayAllMembers() const {
        cout << "\n=====================================================================\n";
        cout << "                         REGISTERED MEMBERS                          \n";
        cout << "=====================================================================\n";

        if (members.empty()) {
            cout << "  No members currently registered in the library.\n";
            cout << "=====================================================================\n";
            return;
        }

        cout << "+-----------+-------------------------------+------------------------+\n";
        cout << "| Member ID | Name                          | Contact Details        |\n";
        cout << "+-----------+-------------------------------+------------------------+\n";

        for (const auto& m : members) {
            m.displayRow();
        }

        cout << "+-----------+-------------------------------+------------------------+\n";
        cout << "  Total Registered Members: " << members.size() << "\n";
    }

    // ------------------------------------------------------------------------
    // FEATURE 6: ISSUE BOOK
    // ------------------------------------------------------------------------

    void issueBook() {
        cout << "\n=======================================================\n";
        cout << "                      ISSUE BOOK                       \n";
        cout << "=======================================================\n";

        int mId = getValidIntInput("  Enter Member ID: ");
        int mIdx = findMemberIndex(mId);
        if (mIdx == -1) {
            cout << "\n  [ERROR] Member ID " << mId << " does not exist. Issue aborted.\n";
            return;
        }

        int bId = getValidIntInput("  Enter Book ID to issue: ");
        int bIdx = findBookIndex(bId);
        if (bIdx == -1) {
            cout << "\n  [ERROR] Book ID " << bId << " does not exist. Issue aborted.\n";
            return;
        }

        if (!books[bIdx].getIsAvailable()) {
            cout << "\n  [ERROR] Book '" << books[bIdx].getTitle()
                 << "' (ID: " << bId << ") is currently ALREADY ISSUED to another member!\n";
            return;
        }

        // Issue book logic
        books[bIdx].setIsAvailable(false);
        string issueDate = getCurrentDateStr();
        borrowRecords.emplace_back(bId, mId, issueDate);

        saveAllData();

        cout << "\n  [SUCCESS] Book '" << books[bIdx].getTitle() << "' (ID: " << bId
             << ") successfully issued to Member '" << members[mIdx].getName()
             << "' (ID: " << mId << ") on " << issueDate << "!\n";
    }

    // ------------------------------------------------------------------------
    // FEATURE 7: RETURN BOOK
    // ------------------------------------------------------------------------

    void returnBook() {
        cout << "\n=======================================================\n";
        cout << "                     RETURN BOOK                       \n";
        cout << "=======================================================\n";

        int bId = getValidIntInput("  Enter Book ID to return: ");
        int bIdx = findBookIndex(bId);
        if (bIdx == -1) {
            cout << "\n  [ERROR] Book ID " << bId << " does not exist. Return aborted.\n";
            return;
        }

        if (books[bIdx].getIsAvailable()) {
            cout << "\n  [ERROR] Book '" << books[bIdx].getTitle()
                 << "' (ID: " << bId << ") is NOT currently issued! It is already available.\n";
            return;
        }

        // Return book logic
        books[bIdx].setIsAvailable(true);

        int recIdx = findBorrowRecordIndex(bId);
        if (recIdx != -1) {
            borrowRecords.erase(borrowRecords.begin() + recIdx);
        }

        saveAllData();

        cout << "\n  [SUCCESS] Book '" << books[bIdx].getTitle()
             << "' (ID: " << bId << ") has been returned and marked as Available!\n";
    }
};

// ============================================================================
// MAIN APPLICATION & MENU LOOP
// ============================================================================

int main() {
    Library library;

    while (true) {
        cout << "\n=======================================================\n";
        cout << "            LIBRARY MANAGEMENT SYSTEM                  \n";
        cout << "=======================================================\n";
        cout << "  1. Add Book\n";
        cout << "  2. Display All Books\n";
        cout << "  3. Search Book\n";
        cout << "  4. Add Member\n";
        cout << "  5. Display All Members\n";
        cout << "  6. Issue Book\n";
        cout << "  7. Return Book\n";
        cout << "  8. Exit\n";
        cout << "=======================================================\n";

        int choice = getValidIntInput("  Select an option (1-8): ", 1);

        switch (choice) {
            case 1:
                library.addBook();
                break;
            case 2:
                library.displayAllBooks();
                break;
            case 3:
                library.searchBook();
                break;
            case 4:
                library.addMember();
                break;
            case 5:
                library.displayAllMembers();
                break;
            case 6:
                library.issueBook();
                break;
            case 7:
                library.returnBook();
                break;
            case 8:
                cout << "\n=======================================================\n";
                cout << "   Thank you for using Library Management System!    \n";
                cout << "   Exiting program and saving data. Goodbye!          \n";
                cout << "=======================================================\n\n";
                return 0;
            default:
                cout << "\n  [!] Invalid choice. Please select an option between 1 and 8.\n";
                break;
        }
    }

    return 0;
}
