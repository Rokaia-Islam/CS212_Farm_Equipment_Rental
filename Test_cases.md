# CS212 – Farm Equipment Rental System — Test Cases (TC-01 to TC-44)

| | |
| ----- | ----- |
| **Project** | Farm Equipment Rental System |
| **Course** | CS212 – Data Structures |
| **Practical Section** | (write your section number) |
| **Team** | (write your team number) |
| **Overall result** | ___ / 44 test cases passed |

## Test Method

The tests are grouped by data structure: Linked List and BST, Queue, Stack, Searching and Sorting, then the Display menu, the menu controls, and last the capacity and boundary cases. Tests were run from the main menu of the final program, in the order of this file. Some tests depend on data created by earlier tests, so run each section in order. Sections 1 and 7 need a fresh start of the program. **Actual Output** is the exact text the program printed (see the matching screenshots in `Screenshots/`). A `/` in a cell means a new line in the program output. `Option 10 → 6` means main menu option 10, then display menu option 6. Money can print with different decimals (`$150`, `$150.0` or `$150.00`) because of earlier display options: the number must match. Write **Pass ✅** or **Fail ❌** in the Status column.

## 1. Linked List and BST: Add, Update, Delete (Options 1, 2, 3)

**Role in the system:** the Linked List keeps the equipment records in the order they were added. The BST keeps the same records sorted by equipment ID for fast lookup. Every add, update and delete must change BOTH, so they always stay equal. Start with a fresh program. After the valid adds the list holds IDs 101, 100, 102, 103 (in this order) and the tree has root 101. Equipment IDs start at 100 and request IDs start at 200, so they are easy to tell apart from days and menu numbers.

| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-01** | `1` | Add four valid items | ID `101` Tractor Heavy `50`; ID `100` Plow Light `30`; ID `102` Seeder Light `20`; ID `103` Harvester Heavy `80` (Name, Type, Rate in this order) | `Equipment added successfully.` four times | | |
| **TC-02** | `1` | Duplicate equipment ID | ID: `101`, Name: `Tractor2`, Type: `Heavy`, Rate: `40` | `[Error] Equipment with ID 101 already exists` | | |
| **TC-03** | `1` | Negative equipment ID | ID: `-1`, Name: `Test`, Type: `Test`, Rate: `10` | `[Error] ID must be greater than 0` | | |
| **TC-04** | `1` | Empty name | ID: `110`, Name: (just press Enter), Type: `Test`, Rate: `10` | `[Error] Name cannot be empty.` | | |
| **TC-05** | `1` | Zero daily rate | ID: `110`, Name: `Test`, Type: `Test`, Rate: `0` | `[Error] Daily rate must be greater than 0` | | |
| **TC-06** | `2` | Update existing equipment | ID: `100`, Name: `Plow2`, Type: `Heavy`, Rate: `35` | `Equipment updated successfully.` | | |
| **TC-07** | `2` | Update equipment that does not exist | ID: `999`, Name: `X`, Type: `Y`, Rate: `10` | `[Error] Equipment with ID 999 was not found` | | |
| **TC-08** | `3` | Delete an existing, unrented item | ID: `103` | `Equipment deleted successfully.` | | |
| **TC-09** | `3` | Delete equipment that does not exist | ID: `999` | `[Error] Equipment with ID 999 was not found` | | |

## 2. Queue: Submit Request and Process Next Request (Options 4, 5)

**Role in the system:** the Queue holds the rental requests in the order they arrive (FIFO). The request that arrived first is processed first. The first row runs while the queue is still empty. After the submit row the queue holds requests 201, 202, 203, 204.

| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-10** | `5` | Process next request when the queue is empty | Option `5` | `[Error] No pending requests to process.` (needs the small fix from our chat; before the fix nothing is printed) | | |
| **TC-11** | `4` | Submit four valid requests | Request `201` Sara equipment `101` days `3`; request `202` Ali equipment `100` days `2`; request `203` Omar equipment `101` days `1`; request `204` Zed equipment `102` days `5` (Request ID, Customer, Equipment ID, Days in this order) | `Request submitted and added to the queue.` four times | | |
| **TC-12** | `4` | Duplicate request ID | Request ID: `201`, Customer: `Test`, Equipment ID: `102`, Days: `1` | `[Error] Request ID 201 is already in the queue.` | | |
| **TC-13** | `5` | Process two requests in order (first in, first out) | Option `5`, then `5` | `Request #201 processed. Sara rented equipment with ID 101 for 3 day(s). Total cost: $150` then `Request #202 processed. Ali rented equipment with ID 100 for 2 day(s). Total cost: $70` | | |
| **TC-14** | `5` | Process request #203 while its equipment is already rented | Option `5` | `[Error] Equipment with ID: 101 is already rented` / `Request #203 must wait .` (the request stays at the front of the queue) | | |
| **TC-15** | `3` | Linked List and BST: delete a rented item | ID: `101` | `[Error] Equipment with ID:101 is currently rented and cannot be deleted.` | | |

## 3. Stack: Return Equipment and Undo Last Return (Options 6, 7)

**Role in the system:** the Stack keeps the history of returns, with the newest on top (LIFO). Undo takes back the most recent return first. The first row runs while the stack is still empty.

| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-16** | `7` | Undo when the stack is empty | Option `7` | `[Error] Nothing to undo. Return history is empty.` | | |
| **TC-17** | `6` | Return two rented items | Option `6` with ID `101`, then option `6` with ID `100` | `Equipment 101 returned by Sara. Days: 3, Total: $150` then `Equipment 100 returned by Ali. Days: 2, Total: $70` | | |
| **TC-18** | `6` | Return equipment that is not rented | ID: `102` | `[Error] Equipment with ID 102 is not rented, so it cannot be returned.` | | |
| **TC-19** | `7` | Undo the most recent return (LIFO: equipment 100, Ali) | Option `7` | `Last return was undone. Equipment is rented again.` | | |

## 4. Searching and Sorting (Options 8, 9 and Display 1)

**Role in the system:** search by ID (Option 8), search by type (Option 9) and sort by daily rate (Display 1). Algorithms used: (write the names of your algorithms here). State now: equipment 100 (Plow2, Heavy, 35) rented by Ali, equipment 101 (Tractor, Heavy, 50) available, equipment 102 (Seeder, Light, 20) available. Update the expected text to match your final functions.

| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-20** | `8` | Search for an existing ID | ID: `100` | The details of equipment 100 are printed: Plow2, Heavy, rate 35, rented | | |
| **TC-21** | `8` | Search for an ID that does not exist | ID: `999` | A not-found message, for example `Equipment with ID 999 was not found.` | | |
| **TC-22** | `9` | Search by a type with matches | Type: `Heavy` | Equipment 101 and 100 are printed, then `2 item(s) found.` | | |
| **TC-23** | `10 → 1` | Sort by daily rate | Option `10`, then `1` | Seeder (20), then Plow2 (35), then Tractor (50), lowest rate first | | |

## 5. Display Menu (Option 10)

Each display reads one data structure: Linked List (2, 3), Queue (4), Stack (5), BST (6, 7, 8). State now: list order 101, 100, 102. Tree has root 101, left child 100, right child 102. The queue holds requests 203 and 204. The stack holds one record (equipment 101, Sara). Money may print as `$150`, `$150.0` or `$150.00` depending on earlier display options: the number must match.

| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-24** | `10 → 2, 3` | Available and rented equipment (Linked List) | Option `10`, then `2`, then `3` | `Available Equipment : 2` (equipment 101 Tractor and 102 Seeder) then `Rented Equipment : 1` (equipment 100, `Rented By  :Ali`) | | |
| **TC-25** | `10 → 4` | Pending requests (Queue) | Option `10`, then `4` | `=== Pending Rental Requests (Total: 2) ===` / `[Next in line] Request #203 \| Customer: Omar \| Equipment ID: 101 \| Days: 1` / `Queue elemnts are:` / `203\|Omar\|101\|1` / `204\|Zed\|102\|5` | | |
| **TC-26** | `10 → 5` | Return history (Stack) | Option `10`, then `5` | `=== Return History (Total: 1) ===` / `Equipment ID: 101 \| Customer Name: Sara \| Days: 3 \| Total: $150` | | |
| **TC-27** | `10 → 6` | BST inorder traversal | Option `10`, then `6` | `=== BST Inorder Traversal (Sorted by ID) ===` then the full records in the order ID 100 (Plow2, Heavy, Rented by Ali), ID 101 (Tractor, Heavy, Available), ID 102 (Seeder, Light, Available) | | |
| **TC-28** | `10 → 7` | BST preorder traversal | Option `10`, then `7` | `=== BST Preorder Traversal (Root-First Order) ===` then the full records in the order ID 101, ID 100, ID 102 | | |
| **TC-29** | `10 → 8` | System summary (all four structures) | Option `10`, then `8` | `BST Catalog :3 items (Height: 1)` / `Linked List : 3 items` / `Pending Queue : 2 requests` / `Return Stack : 1 records` | | |
| **TC-30** | `10` | Integration: the list and the tree show the same data | Compare option `10 → 6` with `10 → 2` and `10 → 3` | Equipment 100 shows the name `Plow2`, the rate 35 and `Rented By Ali` in both. Equipment 101 and 102 are Available in both | | |

## 6. Menu Controls and Exit (Option 0)

| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-31** | `Menu` | Invalid main menu input | Option: `abc`, then `19` | `[Error] Please enter a whole number.` then `[Error] Invalid choice(0-10).` | | |
| **TC-32** | `0` | Exit the system | Option: `0` | `Goodbye!` | | |

## 7. Capacity and Boundary Cases (each run starts with a fresh program)

Restart the program before each run. A boundary case tests the edge of what is allowed: the smallest value, one item only, the first or last node, or a full structure. Run B uses ID `1` on purpose, because 1 is the smallest valid ID. Run F needs the file `stack_full_input.txt` (steps are at the bottom of this file).

| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-33** | `10 → 2 to 7` | Run A (empty system): all displays | Option `10`, then `2`, `3`, `4`, `5`, `6`, `7` | `Inventory is empty.` (2, 3) / `No pending rental requests.` / `Return history is empty.` / `Catalog is empty.` (6, 7) | | |
| **TC-34** | `10 → 8, 8, 9` | Run A: summary, search and sort on an empty system | Option `10 → 8`, option `8` with ID `100`, option `9` with Type `Light`, option `10 → 1` | Summary shows `0 items (Empty)` for the BST and list, `0 requests (Empty)` and `0 records (Empty)`. Search and sort print safe messages with no crash (match your final functions) | | |
| **TC-35** | `1, 10 → 6, 8` | Run B (single item): add the smallest valid values, then view the tree and summary | ID: `1`, Name: `Mini`, Type: `Test`, Rate: `0.01`; then option `10 → 6` and `10 → 8` | `Equipment added successfully.` Inorder shows only equipment 1. `BST Catalog :1 items (Height: 0)` and `Linked List : 1 items` | | |
| **TC-36** | `4, 5` | Run B: queue with a single request (smallest valid days) | Request ID: `201`, Customer: `Sara`, Equipment ID: `1`, Days: `1`; then option `5` and `10 → 4` | `Request #201 processed. Sara rented equipment with ID 1 for 1 day(s). Total cost: $0.01` then `No pending rental requests.` | | |
| **TC-37** | `6, 7, 3` | Run B: stack with a single record, then delete the only item | Option `6` with ID `1`, option `7`, option `7`, option `6` with ID `1` again, then option `3` with ID `1` | The return works. The first undo works. The second undo prints `[Error] Nothing to undo. Return history is empty.` After the second return the delete works, and `10 → 8` shows `(Empty)` for the BST and list | | |
| **TC-38** | `3` | Run C (list ends): delete the first node, then the last node, then add a new one (add IDs 100, 101, 102 first) | Delete ID `100`, delete ID `102`, add ID `103`, then option `10 → 2` | Both deletes work. The new item is added and the list shows 101 and 103 (the tail pointer is correct) | | |
| **TC-39** | `3` | Run D (BST delete): delete a leaf (add IDs 150, 130, 180, 120, 140 first) | ID: `120`, then option `10 → 6` | `Equipment deleted successfully.` Inorder: 130, 140, 150, 180 | | |
| **TC-40** | `3` | Run D: delete a node with one child | ID: `130`, then option `10 → 6` | `Equipment deleted successfully.` Inorder: 140, 150, 180 | | |
| **TC-41** | `3` | Run D: delete the root with two children | ID: `150`, then option `10 → 6` and `10 → 7` | `Equipment deleted successfully.` Inorder: 140, 180. Preorder: 180, then 140 | | |
| **TC-42** | `5` | Run E (deleted equipment): process a request whose equipment was deleted (add ID 100, submit request 201 for it, delete ID 100) | Option `5` | `[Error] Equipment with ID: 100 no longer exists.` / `Request #201 was removed from the queue`, and the queue becomes empty | | |
| **TC-43** | `6` | Run F (full stack): the 50th return | Run `stack_full_input.txt` | The 50th return works and the history shows 50 records | | |
| **TC-44** | `6` | Run F: the 51st return (stack is full) | Run `stack_full_input.txt` (last return) | `[Error] Return history is full (max 50 records).` | | |

## Summary of Test Results

| Feature | Test Cases | Passed |
| ----- | ----- | ----- |
| Linked List and BST (Options 1, 2, 3) | TC-01 to TC-09 | ___/9 |
| Queue (Options 4, 5) | TC-10 to TC-15 | ___/6 |
| Stack (Options 6, 7) | TC-16 to TC-19 | ___/4 |
| Searching and sorting (Options 8, 9, Display 1) | TC-20 to TC-23 | ___/4 |
| Display menu (Option 10) | TC-24 to TC-30 | ___/7 |
| Menu controls and exit | TC-31 to TC-32 | ___/2 |
| Capacity and boundary cases | TC-33 to TC-44 | ___/12 |
| **Total** | **TC-01 to TC-44** | **___/44** |

## How to Run the Full Stack Test (Section 7, Run F)

1. Put `stack_full_input.txt` in the same folder as `rental.exe`.
2. In the terminal run (Windows PowerShell): `Get-Content stack_full_input.txt | .\rental.exe`  (Mac or Linux: `./rental < stack_full_input.txt`).
3. The program reads all inputs by itself. Scroll to the end to see the 50 returns and the message `Return history is full (max 50 records).`
