CS-300-10326-M01 DSA: Analysis and Design 2025 — Portfolio Reflection 
Author: Prince Larkins 
Course: CS-300-10326-M01 DSA: Analysis and Design 2025 
Instructor: Michael Susalla


This repository contains two key artifacts developed during CS-300: Data Structures and Algorithms (Analysis and Design 2025). These artifacts demonstrate the application of algorithmic design, runtime analysis, and software development using C++.

  - Project One: Runtime and memory analysis comparing three data structures (Vector, Hash Table, Binary Search Tree).
  - Project Two: A working C++ program that reads, stores, sorts, and displays course information in alphanumeric order using a Binary Search Tree (BST).

Together, these projects highlight the importance of algorithmic thinking, data structure selection, and maintainable program design.


**Project One: Runtime and Memory Analysis**
File: ProjectOne_Analysis_Prince-L.pdf
This document provides a comparative analysis of three data structures Vector, Hash Table, and Binary Search Tree (BST) for implementing an advising assistance program. The analysis evaluates runtime and memory efficiency for various operations, concluding that the BST offers the most balanced performance for listing and searching course data.

**Key outcomes:**
  - Compared average and worst-case time complexities using Big-O notation.
  - Assessed trade offs between runtime performance and memory usage.
  - Recommended the Binary Search Tree as the most efficient solution for maintaining sorted data and supporting fast lookups.

**Project Two: Working C++ Program**
File: ProjectTwo_Final_Prince-L.cpp

This program implements the advising system designed in Project One. It reads course data from a CSV file, loads the data into a Binary Search Tree, and allows the user to view all courses in alphanumeric order or query individual courses with their prerequisites.

**Key technical features:**
  - Binary Search Tree (BST) implementation for automatic data sorting.
  - File input handling and CSV parsing for dynamic data loading.
  - Menu-driven interface for user interaction and course lookups.
  - Validation of missing prerequisites with detailed feedback.
  - Modular, well-commented code emphasizing readability and maintainability.


**Reflection**
**1. What was the problem you were solving?**
  The project required creating an advising program that efficiently stores, retrieves, and displays computer science course information. The primary goals were to print all courses in alphanumeric order and allow users to view course details and prerequisites.

**2. How did you approach the problem? Why are data structures important?**
  I compared multiple data structures Vector, Hash Table, and Binary Search Tree using runtime analysis to determine the most effective structure for this problem. Data structures are critical to software performance because they control how efficiently data is stored, retrieved, and manipulated. Selecting the right structure directly impacts scalability and response time.

**3. How did you overcome any roadblocks?**
  I encountered issues related to file reading, data parsing, and prerequisite validation. I overcame these challenges by testing incrementally, using sample CSV files to isolate errors, and applying debugging tools in Visual Studio. Breaking down the logic into smaller, testable functions also made it easier to identify and fix issues.

**4. How has this work expanded your approach to software design and development?**
  This project taught me the value of thorough design before implementation. Writing pseudocode and performing algorithmic analysis prior to coding improved efficiency and reduced debugging time. It also helped me think more critically about how data structures influence overall system behavior.

**5. How has your work evolved the way you write maintainable, readable, and adaptable programs?**
  I now focus on clarity and modularity in my programs. Each function has a single purpose, and code is commented to explain its logic. Using consistent naming conventions, descriptive variables, and structured flow makes the program easier to read, maintain, and adapt for future enhancements.


**References**
Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). _Introduction to algorithms_ (4th ed.). MIT Press.

Goodrich, M. T., Tamassia, R., & Goldwasser, M. H. (2014). _Data structures and algorithms in C++_ (2nd ed.). Wiley.

Southern New Hampshire University. (2025a). _Module One introduction – CS-300-10326-M01 DSA: Analysis and design 2025 C-5 (Sep–Oct)_. https://learn.snhu.edu/d2l/le/content/2019646/viewContent/43169904/View

Southern New Hampshire University. (2025b). _Resources: Data structures and algorithms – CS-300-10326-M01 DSA: Analysis and design 2025 C-5 (Sep–Oct)_. https://learn.snhu.edu/d2l/le/content/2019646/viewContent/43169905/View

W3Schools. (2025). C++ _files: fstream, ifstream, ofstream._ https://www.w3schools.com/cpp/cpp_files.asp


