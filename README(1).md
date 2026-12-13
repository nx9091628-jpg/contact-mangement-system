# Contact Management System

## Project Information

-   **Project Name:** Contact Management System
-   **Course:** Data Structures
-   **Group Number:** 16

## Team Members

    No. Student Name                     University ID
  ----- ------------------------------ ---------------
      1 Abdelrahman Mohamed Soliman           25030482
      2 Mohamed Ayman Mohamed Shawqy          25030495
      3 Ahmed Mohamed Mamdouh                 25030155
      4 Youssef Waleed Antar                  25030319

## Project Description

The Contact Management System is a C++ console application that allows
users to add, search, edit, delete, and display contacts. It saves
contact data in a text file so the data can be loaded again when the
program starts.

## Main Features

-   Add a new contact.
-   Search by phone number.
-   Search by name or part of a name.
-   Edit and delete contacts.
-   Display all contacts.
-   Validate phone numbers and prevent duplicate phone numbers.
-   Save and load contacts using `contacts.txt`.

## Data Structures Used

-   **Linked List:** Stores contact records and supports traversing and
    managing them.
-   **Hash Table:** Supports searching for contacts by phone number.
-   **Separate Chaining:** Handles collisions in the hash table.

## Project Files

-   `Contact_Management_System.cpp` --- C++ source code.
-   `contacts.txt` --- data file created by the program.
-   `Contact_Management_System_Report.pdf` --- project report.
-   `Contact_Management_System_Presentation.pptx` --- presentation.

## How to Run

1.  Open the C++ source file in a Windows C++ IDE, such as Visual
    Studio.
2.  Build/compile the project.
3.  Run the program.
4.  Use the menu to manage contacts.

**Note:** The source code uses `windows.h` for console colors, so it is
intended for a Windows environment.

## Data Storage

The program loads records from `contacts.txt` when it starts and saves
changes to that file. Keep the file in the program's working directory.
If the file does not exist, the program starts with an empty contact
list.
