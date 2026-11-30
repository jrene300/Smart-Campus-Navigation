Project 2: Smart Campus Navigation and Facility Analytics System
---------------------------------------------------------------------------------
Course: CSCE2110 Foundation of Data Structures		Final submission

Team members: John Kwitonda (Team member 1), Suyog Karki (Team member 2), Ronnie Tienda (Team member 3)
---------------------------------------------------------------------------------
Purpose:
A C++ program that loads campus data from four text files and lets a user locate facilities by ID, explore the campus graph and run BFS reachability, and browse/modify a department hierarchy, and view summary reports.

Build:
Project2/ root directory:

    g++ -std=c++11 -Wall -Iinclude src/*.cpp -o campus

Building with the Final 18-item menu

        g++ -std=c++11 -Wall -Iinclude -DMILESTONE1 src/*.cpp -o campus

Run commands:
Default data directory:

    ./campus

-Optional data-directory argument (NFR-10), for example our test sets:

    ./campus testdata/collision
    ./campus testdata/messy
    ./campus testdata/empty
    ./campus testdata/missing
    ./campus testdata/tie


Layout:
Files loaded in order: buildings.txt, connections.txt, facilities.txt, departments.txt. 
Enter 0 or 10 to exit.

FINAL MENU
  1. View all facilities
  2. Search facility by ID
  3. Search facility by name
  4. Search facility by category
  5. View campus graph
  6. Display graph counts and degrees
  7. Find reachable buildings (BFS)
  8. Find shortest path (BFS)
  9. Add department
 10. Search department
 11. Display department hierarchy
 12. Preorder traversal
 13. Postorder traversal
 14. Level-order traversal
 15. Department statistics
 16. Facility category report
 17. Graph connectivity report
 18. Exit

Data-directory:

Project2/
  include/            //Header files
    Utilities.h         //trim, case, split, prompt helpers
    DataLoader.h        //loads and validates the four files
    Facility.h         // Facility record and ID-format check
    HashTable.h         //custom hash table (separate chaining)
    FacilityStore.h     //facility list (file order) + hash table
    CampusGraph.h       //undirected graph (adjacency list) and BFS
    DepartmentTree.h    //general tree of departments
  src/                //Implementation files (main.cpp = init, load, menu)
  data/               //The four instructor starter files (unchanged)
  testdata/           //Our own test sets (collision, messy, empty, missing, tie), loaded via the data-dir argument
    collision/          //IDs that collide in the hash table
    messy/              //malformed records, duplicates, bad references
    empty/              //empty files
    missing/            //no files (tests missing-file handling)
    tie/                //two equally short routes
  README.txt
  CONTRIBUTIONS.txt
  design_document.txt
  test_results.txt
  .gitignore

Module Overview:
    Utilities: string and input helpers.
    DataLoader: Reads and validates the four files (prints warnings and summaries)
    HashTable: Custom hash table keyed by facility ID.
    FacilityStore: Facility list, ID/name/category search, and report
    CampusGraph: Graph, BFS, shortest path, connectivity report.
    DepartmentTree: General tree, traversals, statistics.
    Main.cpp: Initialization, file loading, and menu UI.

Hash Function:
The ID is trimmed and made uppercase. Starting with h = 0, for each character c:
    h = (h * 31 + c) % capacity
The result is the bucket index. std::hash is not used.

Collision Strategy:
Separate chaining: Each bucket is a list. A collision is counted when an accepted insertion goes into a bucket that already has an entry. Rejected duplicate IDs are not included. Initial capacity is 11. Facilities load summary and prints the capacity, entries, and collisions.

Graph Representation:
Adjacency list: Buildings are stored in file order; each building keeps a list of neighboring buildings (connections), and each connection is stored in both buildings but counted once.
