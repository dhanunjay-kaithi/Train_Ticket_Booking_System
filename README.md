# Train Ticket Booking System

## Project Overview

The Train Ticket Booking System is a menu-driven application developed
using C programming. It allows users to create accounts, log in, view
available trains, book tickets, cancel bookings, and check booking
details.

The application uses file handling to store user credentials, train
information, and passenger details so that data is maintained even after
the program is closed.

## Features

-   **User Registration:** Create a new account with password
    validation.
-   **User Login:** Authenticate users using their username and
    password.
-   **Password Validation:** Enforce password requirements and limit
    invalid attempts.
-   **Train Information:** Display available trains and their details.
-   **Ticket Booking:** Book seats by providing train number, journey
    date, and passenger details.
-   **Seat Allocation:** Automatically allocate available seat numbers.
-   **Cancellation:** Cancel booked tickets and update seat
    availability.
-   **Booking Details:** View passenger and booking information using
    train number, date, and seat number.
-   **Add New Trains:** Add new train records to the system.
-   **Date Validation:** Allow bookings only within the permitted
    booking period.
-   **File Handling:** Preserve user, train, and passenger information
    using files.

## Technologies Used

-   Programming Language: C
-   Concepts: Structures, Pointers, Linked Lists, Dynamic Memory
    Allocation, Functions, File Handling
-   Development Environment: GCC Compiler
-   Build Tool: Makefile
-   Version Control: Git and GitHub

## Project Structure

``` text
Train-Ticket-Booking-System/
├── main.c
├── definitions.c
├── header.h
├── Makefile
├── traininfo.txt
├── passenger.txt
├── data.txt
└── README.md
```

## File Description

  -----------------------------------------------------------------------
  File                                Description
  ----------------------------------- -----------------------------------
  `main.c`                            Contains the main function and
                                      menu-driven application flow.

  `definitions.c`                     Contains function definitions for
                                      booking, cancellation, train
                                      management, and user operations.

  `header.h`                          Contains structure definitions and
                                      function declarations.

  `Makefile`                          Automates compilation of the
                                      project.

  `traininfo.txt`                     Stores train information and seat
                                      availability.

  `passenger.txt`                     Stores passenger and booking
                                      information.

  `data.txt`                          Stores registered user information.
  -----------------------------------------------------------------------

## Compilation and Execution

### Prerequisites

-   GCC compiler
-   Make utility

### Steps

1.  Clone the repository:

``` bash
git clone https://github.com/YOUR-USERNAME/YOUR-REPOSITORY.git
```

2.  Navigate to the project directory:

``` bash
cd YOUR-REPOSITORY
```

3.  Compile the project:

``` bash
make
```

4.  Run the application:

``` bash
./program
```

### Manual Compilation

Alternatively, compile the source files directly:

``` bash
gcc main.c definitions.c -o program
```

Then execute:

``` bash
./program
```

## Learning Outcomes

Through this project, I gained practical experience in:

-   Developing modular C programs.
-   Implementing structures and linked lists.
-   Working with pointers and dynamic memory allocation.
-   Performing file operations for persistent data storage.
-   Implementing searching, insertion, and deletion operations.
-   Managing train and passenger records.
-   Building menu-driven applications.

## Author

**Dhanunjay Kaithi**

B.Tech -- Electronics and Communication Engineering
