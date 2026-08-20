# Library Management System

A complete, robust, console-based **Library Management System** built in C++11 for a college internship project.

---

## 1. Project Title
**Library Management System (Console Edition in C++)**

---

## 2. Project Overview
The Library Management System is a lightweight yet comprehensive command-line application developed to digitize and streamline library administrative operations. It enables librarians to register new books, manage member accounts, execute book issues and returns with real-time status updates, search through catalog entries, and persist all system data permanently across sessions using file handling.

---

## 3. Objectives
- Demonstrate practical application of **Object-Oriented Programming (OOP)** principles in standard C++.
- Implement persistent storage using C++ File I/O (`fstream`).
- Provide robust **input validation** to prevent system crashes, invalid states, or duplicate entries.
- Design an intuitive, menu-driven interface with clear tabular output formatting.
- Deliver clear, maintainable, and modular C++ code suitable for academic/internship evaluation.

---

## 4. Key Features
1. **Add Book**: Register new books with unique Book ID, Title, Author, Category/Genre, and automatic availability tracking.
2. **Display All Books**: View complete library records formatted cleanly in ASCII tables with real-time status (`Available` / `Issued`).
3. **Search Book**: Search books dynamically by Title or Author name with case-insensitive substring matching.
4. **Add Member**: Register new members with unique Member ID, Full Name, and Phone/Contact details.
5. **Display All Members**: View all registered library members formatted in alignment tables.
6. **Issue Book**: Grant available books to registered members by ID, updating availability status and storing loan transactions with timestamps.
7. **Return Book**: Accept returned books, reset status to `Available`, and remove corresponding borrowing records.
8. **Data Persistence**: Save and reload all records automatically to/from persistent storage (`books.dat`, `members.dat`, `borrowing.dat`).

---

## 5. Technologies Used
- **Programming Language**: C++ (C++11 standard or higher)
- **Standard Libraries**: `<iostream>`, `<fstream>`, `<vector>`, `<string>`, `<iomanip>`, `<algorithm>`, `<limits>`, `<ctime>`, `<sstream>`
- **Compiler**: GCC / MinGW (`g++`) or MSVC (`cl.exe`) or Clang (`clang++`)
- **Operating System**: Platform independent (Windows, Linux, macOS)

---

## 6. OOP Concepts Used
- **Encapsulation**: Data members in `Book`, `Member`, `BorrowRecord`, and `Library` classes are private, exposed only via getters, setters, and operational methods.
- **Classes & Objects**: Domain entities (`Book`, `Member`, `BorrowRecord`) encapsulate state and behaviors; `Library` acts as the controller managing collection instances.
- **Abstraction**: Data formatting, string sanitization, input validation, and file parsing logic are hidden behind concise member functions.
- **Modular Architecture**: Separate functions and methods handle isolated tasks for readability and ease of maintenance.

---

## 7. File Handling / Data Persistence Explanation
The application uses pipe-delimited text serialization stored inside `.dat` data files:
- `books.dat`: Stores `BookID|Title|Author|Category|IsAvailable`
- `members.dat`: Stores `MemberID|Name|Contact`
- `borrowing.dat`: Stores `BookID|MemberID|IssueDate`

### How Persistence Works:
1. **Startup (`loadAllData()`)**: When `library_app.exe` launches, the `Library` constructor parses existing `.dat` files line-by-line using `std::ifstream` and populates the in-memory vectors.
2. **Runtime Operations**: All additions, issues, and returns update memory data structures.
3. **Save Operations (`saveAllData()`)**: Immediately following state changes (e.g. adding a book, issuing/returning a book), `Library` flushes current vector states back into `.dat` files using `std::ofstream`.
4. **Data Integrity**: If `.dat` files do not exist initially, the application handles file creation gracefully without error.

---

## 8. Project Structure
```
d:/Int3/
├── main.cpp          # Complete C++ source code containing classes and main driver loop
├── README.md         # Comprehensive project documentation
├── books.dat         # Data file storing persistent book records
├── members.dat       # Data file storing persistent member records
├── borrowing.dat     # Data file storing persistent active issue records
└── library_app.exe   # Compiled binary executable
```

---

## 9. How to Compile
Using standard `g++` (MinGW / GCC):

```bash
# Navigate to project folder
cd d:\Int3

# Compile with C++11 standard enabled
g++ -std=c++11 -Wall -Wextra main.cpp -o library_app.exe
```

Or using MSVC Compiler (`cl.exe`):
```cmd
cl /EHsc /std:c++11 main.cpp /Fe:library_app.exe
```

---

## 10. How to Run
Execute the compiled binary from terminal or command prompt:

```bash
# On Windows PowerShell / Command Prompt
.\library_app.exe
```

---

## 11. Main Menu / Feature Explanation

```
===== LIBRARY MANAGEMENT SYSTEM =====
1. Add Book
2. Display All Books
3. Search Book
4. Add Member
5. Display All Members
6. Issue Book
7. Return Book
8. Exit
=====================================
```

- **Option 1 (Add Book)**: Prompts for Book ID, Title, Author, and Category. Validates uniqueness of ID.
- **Option 2 (Display All Books)**: Prints formatted ASCII table showing ID, Title, Author, Genre, and status (`Available`/`Issued`).
- **Option 3 (Search Book)**: Sub-menu allowing search by title substring or author substring. Prints matching rows.
- **Option 4 (Add Member)**: Prompts for Member ID, Name, and Contact info. Validates uniqueness of ID.
- **Option 5 (Display All Members)**: Displays table of all registered library members.
- **Option 6 (Issue Book)**: Validates Member ID existence, Book ID existence, and availability before issuing.
- **Option 7 (Return Book)**: Validates Book ID existence and issued status before marking available.
- **Option 8 (Exit)**: Saves all state changes and terminates application cleanly.

---

## 12. Input Validation & Error Handling
- **Duplicate ID Prevention**: Prevents registering a new book or member with an ID that already exists.
- **Safe Numeric Inputs**: Uses `cin.fail()` clearing and stream flushing to prevent infinite menu loops when text is entered into numeric prompts.
- **Non-existent Record Handling**: Friendly error messages when issuing/returning non-existent IDs.
- **Business Rule Constraints**:
  - Rejects issuing a book if its status is already `Issued`.
  - Rejects returning a book if its status is currently `Available`.
- **String Sanitization**: Replaces literal pipe (`|`) characters in text inputs with hyphens (`-`) to preserve data file integrity.

---

## 13. Testing Performed
1. **Compilation Test**: Verified clean compilation under `g++ -std=c++11 -Wall -Wextra` with zero errors and zero warnings.
2. **Duplicate ID Test**: Attempted adding duplicate Book ID `101` and Member ID `1001`; correctly blocked by system.
3. **Display Test**: Tested displaying empty and populated books/members tables with header alignment.
4. **Search Test**: Tested searching by partial title ("Clean", "Programming") and author ("Stroustrup", "Martin").
5. **Issue Workflow Test**:
   - Issued available book `101` to member `1001`. Status updated to `Issued`.
   - Attempted re-issuing book `101`; blocked with error message.
6. **Return Workflow Test**:
   - Returned issued book `101`. Status updated to `Available`.
   - Attempted returning unissued book `102`; blocked with error message.
7. **Invalid Input Test**: Entered alphabetic characters on menu prompt; recovered cleanly without crashing.
8. **Persistence Verification**: Terminated app, restarted app, verified all added books, members, and transactions persisted across sessions.

---

## 14. Sample Usage / Expected Workflow

### Adding a Book
```
=======================================================
                    ADD NEW BOOK                       
=======================================================
  Enter Book ID: 106
  Enter Book Title: Computer Systems: A Programmer's Perspective
  Enter Author Name: Randal E. Bryant
  Enter Category/Genre: Computer Science

  [SUCCESS] Book 'Computer Systems: A Programmer's Perspective' (ID: 106) successfully added!
```

### Displaying All Books
```
========================================================================================
                                   ALL LIBRARY BOOKS                                    
========================================================================================
+---------+-------------------------------+------------------------+-----------------+-------------+
| Book ID | Title                         | Author                 | Category        | Status      |
+---------+-------------------------------+------------------------+-----------------+-------------+
|     101 | The C++ Programming Language  | Bjarne Stroustrup      | Computer Sci... | Available   |
|     102 | Clean Code                    | Robert C. Martin       | Software Eng    | Available   |
|     103 | Introduction to Algorithms    | Thomas H. Cormen       | Computer Sci... | Issued      |
|     104 | Design Patterns               | Erich Gamma            | Software Eng    | Available   |
|     105 | The Great Gatsby              | F. Scott Fitzgerald    | Fiction         | Available   |
+---------+-------------------------------+------------------------+-----------------+-------------+
  Total Books: 5
```

---

## 15. Future Improvements
- Add due date tracking and automatic fine calculation for overdue returns.
- Implement member loan history / transaction archives.
- Introduce user role authentication (Administrator vs. Student/Member mode).
- Support exporting library reports to CSV or PDF formats.
