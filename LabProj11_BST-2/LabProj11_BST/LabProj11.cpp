// Affidavit: I pledge on my honor that I have not given or received any
// unauthorized assistance on this assignment.
//
// LabProj11.cpp
// CMPSC122 Lab Project 11 – Binary Search Tree for Indexing
// Description: Reads student grade records from a file, stores them in a BST,
//              and outputs sorted results with each student's average grade.

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Node type for the Binary Search Tree
struct TreeNode {
    string studentName;
    float averageGrade;
    int numCourses;
    TreeNode* left;
    TreeNode* right;
};

// Insert or update a student record in the BST.
// If studentName already exists, update course count and average grade.
// Otherwise, create and insert a new node.
void Insert(TreeNode*& root, string studentName, float grade) {
    if (root == nullptr) {
        // Create a new node
        TreeNode* newNode = new TreeNode;
        newNode->studentName = studentName;
        newNode->averageGrade = grade;
        newNode->numCourses = 1;
        newNode->left = nullptr;
        newNode->right = nullptr;
        root = newNode;
    } else if (studentName < root->studentName) {
        Insert(root->left, studentName, grade);
    } else if (studentName > root->studentName) {
        Insert(root->right, studentName, grade);
    } else {
        // Student already exists — update average grade and course count
        float totalGrade = root->averageGrade * root->numCourses + grade;
        root->numCourses++;
        root->averageGrade = totalGrade / root->numCourses;
    }
}

// In-order traversal: prints student names and average grades in alphabetical order
void PrintTree(TreeNode* root, ofstream& out) {
    if (root == nullptr) return;
    PrintTree(root->left, out);
    out << root->studentName << " " << (int)root->averageGrade << endl;
    PrintTree(root->right, out);
}

// Helper to free all nodes in the BST
void DeleteTree(TreeNode* root) {
    if (root == nullptr) return;
    DeleteTree(root->left);
    DeleteTree(root->right);
    delete root;
}

int main() {
    string inputFileName, outputFileName;

    cout << "Please type the text file name: ";
    cin >> inputFileName;

    ifstream inFile(inputFileName);
    if (!inFile) {
        cerr << "Error: Could not open input file \"" << inputFileName << "\"." << endl;
        return 1;
    }

    cout << "Please give the output text file name: ";
    cin >> outputFileName;

    ofstream outFile(outputFileName);
    if (!outFile) {
        cerr << "Error: Could not open output file \"" << outputFileName << "\"." << endl;
        inFile.close();
        return 1;
    }

    TreeNode* root = nullptr;

    string name, course;
    float grade;

    // Read each record and insert/update in the BST
    while (inFile >> name >> course >> grade) {
        Insert(root, name, grade);
    }

    inFile.close();

    // Write sorted results to output file
    PrintTree(root, outFile);

    outFile.close();

    // Free dynamically allocated memory
    DeleteTree(root);

    cout << "You are done! You can open the file \"" << outputFileName << "\" to check." << endl;

    return 0;
}

/*
===== Sample Program Run Output =====

Please type the text file name: input.txt
Please give the output text file name: sorted.txt
You are done! You can open the file "sorted.txt" to check.

===== Contents of sorted.txt =====

Alex 70
Ben 75
Bob 70
Bruce 85
Carte 75
Charles 90
Eddy 35
Luke 85
Mike 80
Patric 30
Peter 95
Pique 55

*/
