# Lab Project 11 – Binary Search Tree for Grade Indexing

## Files
- `LabProj11.cpp` – Complete BST-based grade averaging program

## What You're Practicing

### Binary Search Trees (BST)
A BST is built from scratch using a `TreeNode` struct with left/right
child pointers. The tree maintains the BST ordering invariant: for any
node, all values in its left subtree are alphabetically smaller, and all
values in the right subtree are alphabetically larger. This allows
efficient search, insert, and in-order traversal.

### Recursive Insert with Update Logic
`Insert` is recursive and handles two cases in one pass: if the student
name is not in the tree, a new leaf node is created; if it is already
present, the node's course count and running average are updated in place.
This avoids a separate search step.

### Running Average Calculation
When a student's second (or later) grade is recorded, the average is
updated using: `newAvg = (oldAvg * oldCount + newGrade) / newCount`.
This is an incremental average that avoids storing all individual grades.

### In-Order Traversal for Sorted Output
`PrintTree` performs a standard in-order traversal (left → root → right).
Because of the BST ordering invariant, this visits all nodes in
alphabetical order — producing the sorted output file automatically
without any separate sorting step.

### File I/O
The program reads records from an input file and writes results to an
output file, with proper checks that both files opened successfully.

### Memory Management
`DeleteTree` performs a post-order traversal to free every node after
the program is done, preventing memory leaks.
