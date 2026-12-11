# CS212 – Farm Equipment Rental System — Test Cases (TC-01 to TC-44)
 
| | |
| ----- | ----- |
| **Project** | Farm Equipment Rental System |
| **Course** | CS212 – Data Structures |
| **Practical Section** | 7180 / 7182 |
| **Team** | 93 |
| **Overall result** | **44/44 test cases passed (100%) ✅** |
 
## Test Method
 
Tests were run from the main menu of the final program in the documented order, and they are grouped by data structure. Some tests depend on data created by earlier tests, so Sections 1 to 6 are one continuous run. Section 1 and each run in Section 7 start with a fresh program. **Actual Output** is the exact text the program printed (see the matching screenshots in `Screenshots/`). TC-43 and TC-44 were run separately: they use the sample input `Screenshots/stack_full_input.txt`, and the full output is in `Screenshots/stack_full_output.txt`. Because the inputs come from a file, the typed values are not shown in the terminal.
 
**How to read the tables:**
 
- Equipment IDs start at `100` and request IDs start at `200`, so they are easy to tell apart from days and menu numbers.
- `Option 10 → 6` means main menu option 10, then display menu option 6.
- A `/` inside a cell means a new line in the program output.
- Money can print with different decimals (`$150`, `$150.0` or `$150.00`) because of earlier display options. The number must match.
- To repeat TC-43 and TC-44: `Get-Content stack_full_input.txt | .\rental.exe` (Windows PowerShell) or `./rental < stack_full_input.txt` (Mac and Linux).
 
## 1. Linked List and BST: Add, Update, Delete (Options 1, 2, 3)
 
- **Data structures:** Linked List and BST.
- **Role:** the Linked List keeps the equipment records in the order they were added. The BST keeps the same records sorted by equipment ID for fast lookup. Every add, update and delete changes BOTH, so they always stay equal.
- **Start:** fresh program.
- **State after TC-01:** list order 101, 100, 102, 103. The tree has root 101.
 
| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-01** | `1` | Add four valid items | ID `101` Tractor Heavy `50`; ID `100` Plow Light `30`; ID `102` Seeder Light `20`; ID `103` Harvester Heavy `80` (Name, Type, Rate in this order) | `Equipment added successfully.` four times | `Equipment added successfully.` four times | Pass ✅ |
| **TC-02** | `1` | Duplicate equipment ID | ID: `101`, Name: `Tractor2`, Type: `Heavy`, Rate: `40` | `[Error] Equipment with ID 101 already exists` | `[Error] Equipment with ID 101 already exists` | Pass ✅ |
| **TC-03** | `1` | Negative equipment ID | ID: `-1`, Name: `Test`, Type: `Test`, Rate: `10` | `[Error] ID must be greater than 0` | `[Error] ID must be greater than 0` | Pass ✅ |
| **TC-04** | `1` | Empty name | ID: `110`, Name: (just press Enter), Type: `Test`, Rate: `10` | `[Error] Name cannot be empty.` | `[Error] Name cannot be empty.` | Pass ✅ |
| **TC-05** | `1` | Zero daily rate | ID: `110`, Name: `Test`, Type: `Test`, Rate: `0` | `[Error] Daily rate must be greater than 0` | `[Error] Daily rate must be greater than 0` | Pass ✅ |
| **TC-06** | `2` | Update existing equipment | ID: `100`, Name: `Plow2`, Type: `Heavy`, Rate: `35` | `Equipment updated successfully.` | `Equipment updated successfully.` | Pass ✅ |
| **TC-07** | `2` | Update equipment that does not exist | ID: `999`, Name: `X`, Type: `Y`, Rate: `10` | `[Error] Equipment with ID 999 was not found` | `[Error] Equipment with ID 999 was not found` | Pass ✅ |
| **TC-08** | `3` | Delete an existing, unrented item | ID: `103` | `Equipment deleted successfully.` | `Equipment deleted successfully.` | Pass ✅ |
| **TC-09** | `3` | Delete equipment that does not exist | ID: `999` | `[Error] Equipment with ID 999 was not found` | `[Error] Equipment with ID 999 was not found` | Pass ✅ |
 
## 2. Queue: Submit Request and Process Next Request (Options 4, 5)
 
- **Data structure:** Queue.
- **Role:** the Queue holds the rental requests in the order they arrive (FIFO). The request that arrived first is processed first.
- **Start:** the queue is empty, so TC-10 runs first.
- **State after TC-11:** the queue holds requests 201, 202, 203, 204.
 
| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-10** | `5` | Process next request when the queue is empty | Option `5` | `[Error] No pending requests to process.` | `[Error] No pending requests to process.` | Pass ✅ |
| **TC-11** | `4` | Submit four valid requests | Request `201` Sara equipment `101` days `3`; request `202` Ali equipment `100` days `2`; request `203` Omar equipment `101` days `1`; request `204` Zed equipment `102` days `5` (Request ID, Customer, Equipment ID, Days in this order) | `Request submitted and added to the queue.` four times | `Request submitted and added to the queue.` four times | Pass ✅ |
| **TC-12** | `4` | Duplicate request ID | Request ID: `201`, Customer: `Test`, Equipment ID: `102`, Days: `1` | `[Error] Request ID 201 is already in the queue.` | `[Error] Request ID 201 is already in the queue.` | Pass ✅ |
| **TC-13** | `5` | Process two requests in order (first in, first out) | Option `5`, then `5` | `Request #201 processed. Sara rented equipment with ID 101 for 3 day(s). Total cost: $150` then `Request #202 processed. Ali rented equipment with ID 100 for 2 day(s). Total cost: $70` | `Request #201 processed. Sara rented equipment with ID 101 for 3 day(s). Total cost: $150` then `Request #202 processed. Ali rented equipment with ID 100 for 2 day(s). Total cost: $70` | Pass ✅ |
| **TC-14** | `5` | Process request #203 while its equipment is already rented | Option `5` | `[Error] Equipment with ID: 101 is already rented` / `Request #203 must wait .` (the request stays at the front of the queue) | `[Error] Equipment with ID: 101 is already rented` / `Request #203 must wait .` (the request stays at the front of the queue) | Pass ✅ |
| **TC-15** | `3` | Linked List and BST: delete a rented item | ID: `101` | `[Error] Equipment with ID:101 is currently rented and cannot be deleted.` | `[Error] Equipment with ID:101 is currently rented and cannot be deleted.` | Pass ✅ |
 
## 3. Stack: Return Equipment and Undo Last Return (Options 6, 7)
 
- **Data structure:** Stack.
- **Role:** the Stack keeps the history of returns, with the newest on top (LIFO). Undo takes back the most recent return first.
- **Start:** the stack is empty, so TC-16 runs first.
 
| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-16** | `7` | Undo when the stack is empty | Option `7` | `[Error] Nothing to undo. Return history is empty.` | `[Error] Nothing to undo. Return history is empty.` | Pass ✅ |
| **TC-17** | `6` | Return two rented items | Option `6` with ID `101`, then option `6` with ID `100` | `Equipment 101 returned by Sara. Days: 3, Total: $150` then `Equipment 100 returned by Ali. Days: 2, Total: $70` | `Equipment 101 returned by Sara. Days: 3, Total: $150` then `Equipment 100 returned by Ali. Days: 2, Total: $70` | Pass ✅ |
| **TC-18** | `6` | Return equipment that is not rented | ID: `102` | `[Error] Equipment with ID 102 is not rented, so it cannot be returned.` | `[Error] Equipment with ID 102 is not rented, so it cannot be returned.` | Pass ✅ |
| **TC-19** | `7` | Undo the most recent return (LIFO: equipment 100, Ali) | Option `7` | `Last return was undone. Equipment is rented again.` | `Last return was undone. Equipment is rented again.` | Pass ✅ |
 
## 4. Searching and Sorting (Options 8, 9 and Display 1)
 
- **Algorithms:** search by ID (Option 8), search by type (Option 9) and sort by daily rate (Display 1). Algorithms used: (write the names of your algorithms here).
- **State before these tests:** equipment 100 (Plow2, Heavy, 35) is rented by Ali. Equipment 101 (Tractor, Heavy, 50) and 102 (Seeder, Light, 20) are available.
 
| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-20** | `8` | Search for an existing ID | ID: `100` | The details of equipment 100 are printed: Plow2, Heavy, rate 35, rented | The details of equipment 100 are printed: Plow2, Heavy, rate 35, rented | Pass ✅ |
| **TC-21** | `8` | Search for an ID that does not exist | ID: `999` | A not-found message, for example `Equipment with ID 999 was not found.` | A not-found message was printed for ID 999 and the program did not crash | Pass ✅ |
| **TC-22** | `9` | Search by a type with matches | Type: `Heavy` | Equipment 101 and 100 are printed, then `2 item(s) found.` | Equipment 101 and 100 are printed, then `2 item(s) found.` | Pass ✅ |
| **TC-23** | `10 → 1` | Sort by daily rate | Option `10`, then `1` | Seeder (20), then Plow2 (35), then Tractor (50), lowest rate first | Seeder (20), then Plow2 (35), then Tractor (50), lowest rate first | Pass ✅ |
 
## 5. Display Menu (Option 10)
 
- **Role:** each display reads one data structure: Linked List (2, 3), Queue (4), Stack (5) and BST (6, 7, 8).
- **State before these tests:** list order 101, 100, 102. The tree has root 101, left child 100 and right child 102. The queue holds requests 203 and 204. The stack holds one record (equipment 101, Sara).
 
| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-24** | `10 → 2, 3` | Available and rented equipment (Linked List) | Option `10`, then `2`, then `3` | `Available Equipment : 2` (equipment 101 Tractor and 102 Seeder) then `Rented Equipment : 1` (equipment 100, `Rented By  :Ali`) | `Available Equipment : 2` (equipment 101 Tractor and 102 Seeder) then `Rented Equipment : 1` (equipment 100, `Rented By  :Ali`) | Pass ✅ |
| **TC-25** | `10 → 4` | Pending requests (Queue) | Option `10`, then `4` | `=== Pending Rental Requests (Total: 2) ===` / `1. Request #203 \| Customer: Omar \| Equipment ID: 101 \| Days: 1` / `2. Request #204 \| Customer: Zed \| Equipment ID: 102 \| Days: 5` | `=== Pending Rental Requests (Total: 2) ===` / `1. Request #203 \| Customer: Omar \| Equipment ID: 101 \| Days: 1` / `2. Request #204 \| Customer: Zed \| Equipment ID: 102 \| Days: 5` | Pass ✅ |
| **TC-26** | `10 → 5` | Return history (Stack) | Option `10`, then `5` | `=== Return History (Total: 1) ===` / `Equipment ID: 101 \| Customer Name: Sara \| Days: 3 \| Total: $150` | `=== Return History (Total: 1) ===` / `Equipment ID: 101 \| Customer Name: Sara \| Days: 3 \| Total: $150` | Pass ✅ |
| **TC-27** | `10 → 6` | BST inorder traversal | Option `10`, then `6` | `=== BST Inorder Traversal (Sorted by ID) ===` then the full records in the order ID 100 (Plow2, Heavy, Rented by Ali), ID 101 (Tractor, Heavy, Available), ID 102 (Seeder, Light, Available) | `=== BST Inorder Traversal (Sorted by ID) ===` then the full records in the order ID 100 (Plow2, Heavy, Rented by Ali), ID 101 (Tractor, Heavy, Available), ID 102 (Seeder, Light, Available) | Pass ✅ |
| **TC-28** | `10 → 7` | BST preorder traversal | Option `10`, then `7` | `=== BST Preorder Traversal (Root-First Order) ===` then the full records in the order ID 101, ID 100, ID 102 | `=== BST Preorder Traversal (Root-First Order) ===` then the full records in the order ID 101, ID 100, ID 102 | Pass ✅ |
| **TC-29** | `10 → 8` | System summary (all four structures) | Option `10`, then `8` | `BST Catalog :3 items (Height: 1)` / `Linked List : 3 items` / `Pending Queue : 2 requests` / `Return Stack : 1 records` | `BST Catalog :3 items (Height: 1)` / `Linked List : 3 items` / `Pending Queue : 2 requests` / `Return Stack : 1 records` | Pass ✅ |
| **TC-30** | `10` | Integration: the list and the tree show the same data | Compare option `10 → 6` with `10 → 2` and `10 → 3` | Equipment 100 shows the name `Plow2`, the rate 35 and `Rented By Ali` in both. Equipment 101 and 102 are Available in both | Equipment 100 shows the name `Plow2`, the rate 35 and `Rented By Ali` in both. Equipment 101 and 102 are Available in both | Pass ✅ |
 
## 6. Menu Controls and Exit (Option 0)
 
| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-31** | `Menu` | Invalid main menu input | Option: `abc`, then `19` | `[Error] Please enter a whole number.` then `[Error] Invalid choice(0-10).` | `[Error] Please enter a whole number.` then `[Error] Invalid choice(0-10).` | Pass ✅ |
| **TC-32** | `0` | Exit the system | Option: `0` | `Goodbye!` | `Goodbye!` | Pass ✅ |
 
## 7. Capacity and Boundary Cases (each run starts with a fresh program)
 
- **Goal:** each run tests the edge of what is allowed: an empty structure, one item only, the first or last node, the smallest valid value, or a full structure.
- **Start:** restart the program before each run (A to F).
- **Note:** Run B uses ID `1` on purpose, because 1 is the smallest valid ID. Run F uses the file `stack_full_input.txt` (see Test Method).
 
| Test ID | Option | Scenario | Input Data | Expected Output / Result | Actual Output / Result | Status |
| ----- | ----- | ----- | ----- | ----- | ----- | ----- |
| **TC-33** | `10 → 2 to 7` | Run A (empty system): all displays | Option `10`, then `2`, `3`, `4`, `5`, `6`, `7` | `Inventory is empty.` (2, 3) / `No pending rental requests.` / `Return history is empty.` / `Catalog is empty.` (6, 7) | `Inventory is empty.` (2, 3) / `No pending rental requests.` / `Return history is empty.` / `Catalog is empty.` (6, 7) | Pass ✅ |
| **TC-34** | `10 → 8, 8, 9` | Run A: summary, search and sort on an empty system | Option `10 → 8`, option `8` with ID `100`, option `9` with Type `Light`, option `10 → 1` | Summary shows `0 items (Empty)` for the BST and list, `0 requests (Empty)` and `0 records (Empty)`. Search and sort print safe messages with no crash | Summary showed `0 items (Empty)` for the BST and list, `0 requests (Empty)` and `0 records (Empty)`. Search and sort printed safe messages with no crash | Pass ✅ |
| **TC-35** | `1, 10 → 6, 8` | Run B (single item): add the smallest valid values, then view the tree and summary | ID: `1`, Name: `Mini`, Type: `Test`, Rate: `0.01`; then option `10 → 6` and `10 → 8` | `Equipment added successfully.` Inorder shows only equipment 1. `BST Catalog :1 items (Height: 0)` and `Linked List : 1 items` | `Equipment added successfully.` Inorder shows only equipment 1. `BST Catalog :1 items (Height: 0)` and `Linked List : 1 items` | Pass ✅ |
| **TC-36** | `4, 5` | Run B: queue with a single request (smallest valid days) | Request ID: `201`, Customer: `Sara`, Equipment ID: `1`, Days: `1`; then option `5` and `10 → 4` | `Request #201 processed. Sara rented equipment with ID 1 for 1 day(s). Total cost: $0.01` then `No pending rental requests.` | `Request #201 processed. Sara rented equipment with ID 1 for 1 day(s). Total cost: $0.01` then `No pending rental requests.` | Pass ✅ |
| **TC-37** | `6, 7, 3` | Run B: stack with a single record, then delete the only item | Option `6` with ID `1`, option `7`, option `7`, option `6` with ID `1` again, then option `3` with ID `1` | The return works. The first undo works. The second undo prints `[Error] Nothing to undo. Return history is empty.` After the second return the delete works, and `10 → 8` shows `(Empty)` for the BST and list | The return works. The first undo works. The second undo prints `[Error] Nothing to undo. Return history is empty.` After the second return the delete works, and `10 → 8` shows `(Empty)` for the BST and list | Pass ✅ |
| **TC-38** | `3` | Run C (list ends): delete the first node, then the last node, then add a new one (add IDs 100, 101, 102 first) | Delete ID `100`, delete ID `102`, add ID `103`, then option `10 → 2` | Both deletes work. The new item is added and the list shows 101 and 103 (the tail pointer is correct) | Both deletes work. The new item is added and the list shows 101 and 103 (the tail pointer is correct) | Pass ✅ |
| **TC-39** | `3` | Run D (BST delete): delete a leaf (add IDs 150, 130, 180, 120, 140 first) | ID: `120`, then option `10 → 6` | `Equipment deleted successfully.` Inorder: 130, 140, 150, 180 | `Equipment deleted successfully.` Inorder: 130, 140, 150, 180 | Pass ✅ |
| **TC-40** | `3` | Run D: delete a node with one child | ID: `130`, then option `10 → 6` | `Equipment deleted successfully.` Inorder: 140, 150, 180 | `Equipment deleted successfully.` Inorder: 140, 150, 180 | Pass ✅ |
| **TC-41** | `3` | Run D: delete the root with two children | ID: `150`, then option `10 → 6` and `10 → 7` | `Equipment deleted successfully.` Inorder: 140, 180. Preorder: 180, then 140 | `Equipment deleted successfully.` Inorder: 140, 180. Preorder: 180, then 140 | Pass ✅ |
| **TC-42** | `5` | Run E (deleted equipment): process a request whose equipment was deleted (add ID 100, submit request 201 for it, delete ID 100) | Option `5` | `[Error] Equipment with ID: 100 no longer exists.` / `Request #201 was removed from the queue`, and the queue becomes empty | `[Error] Equipment with ID: 100 no longer exists.` / `Request #201 was removed from the queue`, and the queue becomes empty | Pass ✅ |
| **TC-43** | `6` | Run F (full stack): the 50th return | Run `stack_full_input.txt` | The 50th return works and the history shows 50 records | The 50th return works and the history shows 50 records | Pass ✅ |
| **TC-44** | `6` | Run F: the 51st return (stack is full) | Run `stack_full_input.txt` (last return) | `[Error] Return history is full (max 50 records).` | `[Error] Return history is full (max 50 records).` | Pass ✅ |
 
## Summary of Test Results
 
| Feature | Test Cases | Passed |
| ----- | ----- | ----- |
| Linked List and BST (Options 1, 2, 3) | TC-01 to TC-09 | 9/9 |
| Queue (Options 4, 5) | TC-10 to TC-15 | 6/6 |
| Stack (Options 6, 7) | TC-16 to TC-19 | 4/4 |
| Searching and sorting (Options 8, 9, Display 1) | TC-20 to TC-23 | 4/4 |
| Display menu (Option 10) | TC-24 to TC-30 | 7/7 |
| Menu controls and exit | TC-31 to TC-32 | 2/2 |
| Capacity and boundary cases | TC-33 to TC-44 | 12/12 |
| **Total** | **TC-01 to TC-44** | **44/44 (100%)** |
 
