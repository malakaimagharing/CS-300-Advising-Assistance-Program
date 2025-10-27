# CS-300-Advising-Assistance-Program
Problem Solved:
The goal of this project was to design and implement an advising assistance program for ABCU that reads course data from a file, stores it efficiently, and allows users to view course information and prerequisites. The core challenge was building a data-driven program that could organize, sort, and retrieve course information accurately using appropriate data structures.

Approach and Use of Data Structures:
I approached the problem by analyzing which data structure would provide the best balance between efficiency and readability. I implemented the final version using a hash table (via unordered_map) to achieve O(1) average lookup time for individual courses, and a sorted vector of keys for alphanumeric printing. This hybrid structure ensured both fast access and clean, ordered output. Understanding data structures was essential for selecting the most efficient solution while keeping the program maintainable.

Challenges and Roadblocks:
One of the main roadblocks was handling file I/O errors and malformed CSV data without crashing the program. Initially, the program exited after an invalid file read, but I modified it to log and display errors while continuing execution—improving resilience. I also refined menu behavior to match sample output exactly, ensuring consistent user experience.

Growth in Software Design:
This project deepened my understanding of how to structure code into modular, testable functions that handle specific responsibilities such as loading, validating, and printing data. I also gained experience designing user-friendly command-line interfaces that gracefully handle invalid input.

Code Readability and Maintainability:
Working on this project improved my ability to write programs that are both functional and maintainable. I focused on consistent formatting, meaningful naming conventions, and clear inline comments to make the code readable for others. I now write programs that are more adaptable, with clear separation between logic, data validation, and user interaction.
