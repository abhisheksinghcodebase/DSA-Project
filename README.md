# Inventory Product Lookup & Ranking System

A menu-driven **C programming project** that demonstrates core Data
Structures and Algorithms (DSA) concepts through a simple inventory
management application.

## Project Details

  -----------------------------------------------------------------------
  Field                               Details
  ----------------------------------- -----------------------------------
  Project Title                       Inventory Product Lookup & Ranking
                                      System

  Student                             Abhishek Kumar

  Programming Language                C

  Main DSA Concepts                   Binary Search Tree (BST), Binary
                                      Search, Heap Sort
  -----------------------------------------------------------------------

## Overview

The application allows users to manage a small inventory of products.
Each product stores:

-   Product ID
-   Product name
-   Available quantity
-   Price

The project demonstrates how different data structures and algorithms
can be used for product insertion, searching, deletion, updating,
displaying, and ranking.

## Features

1.  **Add Product** -- Add a product with a unique ID, name, quantity,
    and price.
2.  **Display Products** -- Display all products currently stored in the
    inventory.
3.  **Search using BST** -- Search for a product ID in a Binary Search
    Tree.
4.  **Search using Binary Search** -- Search for a product ID in a
    sorted copy of the inventory array.
5.  **Rank Products using Heap Sort** -- Sort products by quantity,
    showing the highest-stock product first.
6.  **Update Product** -- Update a product's name, quantity, and price
    using its ID.
7.  **Delete Product** -- Remove a product from the inventory and its ID
    from the BST.
8.  **Exit** -- Close the application.

## DSA Concepts Used

### 1. Binary Search Tree (BST)

The project maintains a BST using product IDs as keys.

-   A smaller ID is inserted into the left subtree.
-   A greater ID is inserted into the right subtree.
-   BST search is used to locate a product ID.
-   BST deletion removes a product ID when a product is deleted.

**Time complexity:** - Average search, insertion, and deletion:
`O(log n)` - Worst-case search, insertion, and deletion: `O(n)`

The worst case occurs when the BST becomes skewed.

### 2. Binary Search

Binary Search is used to find a product by ID.

-   The program first copies the inventory into a temporary array.
-   It sorts that copy by product ID.
-   It then repeatedly checks the middle element and discards half of
    the remaining search range.

**Requirement:** Binary Search requires sorted data.

**Time complexity:** - Search: `O(log n)` - The current implementation
first sorts the temporary array using Bubble Sort, which takes `O(n²)`
time. - The temporary array uses `O(n)` additional space.

### 3. Heap Sort

Heap Sort ranks products by their available quantity.

-   The program builds a Max Heap based on product quantity.
-   It repeatedly moves the largest quantity to the end of the heap.
-   The resulting ascending array is traversed backwards to display
    products from highest quantity to lowest quantity.

**Time complexity:** `O(n log n)`.

## Project Structure

``` text
Inventory-Product-Lookup/
├── main.c
└── README.md
```

## Requirements

-   A C compiler, such as GCC
-   A code editor or IDE, such as Visual Studio Code

## How to Compile and Run

### Windows (GCC / MinGW)

Open a terminal in the project directory and run:

``` bash
gcc main.c -o inventory
inventory.exe
```

### Linux / macOS

``` bash
gcc main.c -o inventory
./inventory
```

## Sample Workflow

You can test the application by adding products such as:

    Product ID Product Name     Quantity   Price
  ------------ -------------- ---------- -------
           101 Laptop                 15   55000
           102 Mouse                  80     500
           103 Keyboard               40    1200
           104 Monitor                25    8500

Choose **Rank Products using Heap Sort** to display products in
descending order of available quantity:

``` text
Rank    ID      Name            Quantity
1       102     Mouse           80
2       103     Keyboard        40
3       104     Monitor         25
4       101     Laptop          15
```

## Limitations

-   The inventory is stored in memory and is lost when the program
    exits.
-   The program supports up to 100 products.
-   Binary Search sorts a temporary copy using Bubble Sort before
    searching.
-   The BST is not self-balancing, so its operations can degrade to
    `O(n)` in the worst case.
-   Input validation is basic; enter values in the requested format.

## Possible Future Improvements

-   Add file handling to save and load inventory records.
-   Use a more efficient sorting method before Binary Search, or
    maintain a sorted inventory.
-   Add stronger input validation and error handling.
-   Add product categories, low-stock alerts, and inventory reports.
-   Use a self-balancing BST for more predictable search performance.

## Learning Outcomes

By completing this project, students can practice:

-   Implementing a Binary Search Tree.
-   Applying Binary Search to sorted data.
-   Implementing Heap Sort and Heapify.
-   Comparing algorithm time complexities.
-   Combining arrays and tree-based data structures in a C application.

## Author

**Abhishek Kumar**\
B.Tech -- Computer Science (AI)\
Arya College of Engineering, Kukas, Jaipur
