<h1 align="center">Farm Equipment Rental</h1>
<p align="center">
  <strong> Course :CS212 - Data Structure | Project Idea #93 </strong>
  <br>
  <strong> Misr University for Science and Technology (MUST) – Faculty of Information Technology</strong>
</p>

<p align="center">
  <strong>Academic Year:</strong> Fall 2026–2027<br>
  <strong>Practical Section:</strong> 7182<br>
  <strong>Team:</strong> 93
</p>

## 1. Project Overview

The \*\*Farm Equipment Rental is a C++ console application thats helps manage farm equipment rentals.
Users can add ,update ,delete and search for equipment,manage rental requests ,record returns ,undo the last return ,view equipment details and rental status.
All data structures in the project are implemented manually by the team.

## 2. Main Features

|  #   | Feature                   | Description                                                                                                                                  |
| :--: | ------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------- |
| `1`  | **Add equipment**         | Add a machine with a unique positive ID, a name, a type and a daily rate.                                                                    |
| `2`  | **Update equipment**      | Change the name, type and daily rate. The ID stays the same.                                                                                 |
| `3`  | **Delete equipment**      | Remove a machine from the list and the BST. Rented machines cannot be deleted.                                                               |
| `4`  | **Submit rental request** | Add a request (request ID, customer name, equipment ID, number of days) to the queue.                                                        |
| `5`  | **Process next request**  | Rent the machine at the front of the queue to the customer and show the total cost.                                                          |
| `6`  | **Return equipment**      | Return a rented machine, show the total cost and save the record on the return stack.                                                        |
| `7`  | **Undo last return**      | Reverse the most recent return and rent the machine back to the same customer.                                                               |
| `8`  | **Search by ID**          | Find one machine by its ID using the BST.                                                                                                    |
| `9`  | **Search by type**        | List every machine of a given type using linear search.                                                                                      |
| `10` | **Display options**       | Open a submenu with the sorted list, available and rented machines, pending requests, return history, BST traversals and the system summary. |
| `0`  | **Exit**                  | Close the program.                                                                                                                           |
|      |

### Display Options (submenu of option 10)

|  #  | View                                            |
| :-: | ----------------------------------------------- |
| `1` | Equipment sorted by daily rate (insertion sort) |
| `2` | Available equipment                             |
| `3` | Rented equipment                                |
| `4` | Pending rental requests                         |
| `5` | Return history (newest first)                   |
| `6` | BST inorder traversal (sorted by ID)            |
| `7` | BST preorder traversal                          |
| `8` | System summary                                  |
| `0` | Back to main menu                               |

### Cost Calculation

Total cost = daily rate × number of days. Requests for fewer than one day are rejected.

## 3. Data Structures and Algorithms

| Data Structure / Algorithm | Class / Implementation                | Purpose                                                                                                             |
| -------------------------- | ------------------------------------- | ------------------------------------------------------------------------------------------------------------------- |
| Singly Linked List         | `LinkedList`                          | Store every machine in insertion order. Used for the available and rented views, and for the rent and return state. |
| Binary Search Tree (BST)   | `BST`                                 | Find a machine quickly by its unique ID. Supports inorder and preorder traversal.                                   |
| Queue (FIFO)               | `Queue`                               | Hold rental requests in the order they arrive.                                                                      |
| Stack (LIFO)               | `ReturnStack`                         | Keep the return history (up to 50 records) so the last return can be undone.                                        |
| Coordinator                | `RentalSystem`                        | Keep the linked list and the BST consistent, and run the rent, return and undo workflows.                           |
| Linear Search              | `RentalSystem::searchBytype()`        | Find all machines of a given type. Type is not a key, so the search must check every item.                          |
| Insertion Sort             | `RentalSystem::displaySortedByRate()` | Sort a copy of the inventory by daily rate for display.                                                             |

The data structures are implemented manually using arrays and pointers. The project does not use ready-made STL containers such as `std::stack`, `std::queue`, `std::list` or `std::map`.

## 4. Project Structure

```text
CS212_Farm-Equipment-Rental/
├── README.md
├── project_report.pdf
├── Test_Cases.md
├── Screenshots/
│   └── *.png
└── Source_code/
    ├── Records.h
    ├── BST.h
    ├── BST.cpp
    ├── Equipment_List.h
    ├── Equipment_List.cpp
    ├── Queue.h
    ├── Queue.cpp
    ├── ReturnStack.h
    ├── ReturnStack.cpp
    ├── RentalSystem.h
    ├── RentalSystem.cpp
    └── main.cpp
```

### File Descriptions

| File                                     | Description                                                                                                        |
| ---------------------------------------- | ------------------------------------------------------------------------------------------------------------------ |
| `Records.h`                              | The `Equipment`, `RentalRequest` and `ReturnRecord` structures.                                                    |
| `BST.h`, `BST.cpp`                       | Binary Search Tree keyed by equipment ID.                                                                          |
| `Equipment_List.h`, `Equipment_List.cpp` | Singly linked list of equipment records.                                                                           |
| `Queue.h`, `Queue.cpp`                   | FIFO queue of rental requests.                                                                                     |
| `ReturnStack.h`, `ReturnStack.cpp`       | Fixed-capacity stack (50 records) of return records.                                                               |
| `RentalSystem.h`, `RentalSystem.cpp`     | Validation, coordination between the structures, the rent and return workflows, and the search and sort functions. |
| `main.cpp`                               | Program entry point and the console menus.                                                                         |

## 5. Setup Instructions

### Requirements

- A C++ compiler that supports **C++11** or newer, such as `g++`.
- **Git**, to clone the repository.
- A terminal or command prompt.

### Clone the Repository

```bash
git clone [https://github.com/Rokaia-Islam/CS212_Farm_Equipment_Rental.git]
cd CS212_Farm-Equipment-Rental
```

## 6. Compilation and Execution

Move into the source folder first:

```bash
cd Source_code
```

### Windows (PowerShell)

Compile:

```powershell
g++ -std=c++11 -Wall -Wextra main.cpp BST.cpp Equipment_List.cpp Queue.cpp ReturnStack.cpp RentalSystem.cpp -o rental.exe
```

Run:

```powershell
.\rental.exe
```

### Linux / macOS

Compile:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp BST.cpp Equipment_List.cpp Queue.cpp ReturnStack.cpp RentalSystem.cpp -o rental
```

Run:

```bash
./rental
```

## 7. How to Use the Program

When the program starts, the main menu appears:

```text
=========== FARM EQUIPMENT RENTAL SYSTEM ===========
1. Add equipment
2. Update equipment
3. Delete equipment
4. Submit rental request
5. Process next request
6. Return equipment
7. Undo last return
8. Search by ID
9. Search by type
10. Display options...
0. Exit
```

Type the number of the action you want and follow the prompts. The menu appears again after every action until you choose `0`.

### Example Session

| Step | Action                      | What to do                                                                               |
| :--: | --------------------------- | ---------------------------------------------------------------------------------------- |
|  1   | Add equipment (`1`)         | Enter a unique ID, name, type and daily rate.                                            |
|  2   | Submit rental request (`4`) | Enter a request ID, the customer name, the equipment ID and the number of days.          |
|  3   | Process next request (`5`)  | The first request in the queue is rented, and its total cost is shown.                   |
|  4   | Return equipment (`6`)      | Enter the equipment ID. The total cost is shown and the return is saved.                 |
|  5   | Undo last return (`7`)      | The most recent return is reversed and the machine is rented to the same customer again. |
|  6   | Display options (`10`)      | View the sorted catalog, the return history or the system summary.                       |

## 8. Input Validation

The system checks input to prevent invalid data and operations:

- Equipment IDs and request IDs must be greater than zero.
- Equipment IDs must be unique.
- Name, type and customer name cannot be empty.
- The daily rate must be greater than zero.
- The number of rental days must be at least 1.
- Only existing equipment can be rented, returned or deleted.
- A machine that is already rented cannot be rented again or deleted.
- Returning a machine that is not rented is rejected.
- A request ID cannot appear in the queue twice at the same time.
- Non-numeric input is rejected, and the user is asked again.
- Operations on empty structures show a clear message instead of failing.
- The return history holds a maximum of **50 records**.

## 9. Limitations

- The return history has a fixed capacity of 50 records. When it is full, new returns are rejected.
- The BST is not self-balancing. IDs entered in increasing order make searches slower, because the tree becomes a chain.
- Type search is case-sensitive, so "Tractor" and "tractor" are treated as different types.
- Data is kept in memory only and is lost when the program closes.

## 10. Team Members and Responsibilities

| No. | Team Member | Student ID | Responsibility                                         |
| :-: | ----------- | :--------: | ------------------------------------------------------ |
|  1  | [Rokaia Islam Abdulhamid Ismail Ali Singer] |    [200069008]    | [e.g., BST and search by ID]                           |
|  2  | [Amal Mohamed Rabie Mohamed Rabie] |    [200066915]    | [e.g., Linked list and equipment records]              |
|  3  | [Rokia Ashraf Ahmed Hassan Talab] |    [200069217]    | [e.g., Queue and rental requests]                      |
|  4  | [Salma Mohamed Ahmed Ahmed Othman ] |    [200070043]    | [e.g., Return stack and undo]                          |
|  5  | [Jana Sherif Mostafa Eissa Abdelmageed] |    [200067650]    | [e.g., RentalSystem, validation, menu and integration] |

---

<p align="center">
  <strong>CS212 – Data Structures Project</strong>
</p>
