Mini File-System Simulator
Project Overview
The Mini File-System Simulator is a command-line application developed using C++17.

It demonstrates basic file-system operations performed by an Operating System.

Users can create, delete, read, and write files. They can also create and delete directories.

Technologies Used
C++
C++17
VS Code
Git
GitHub
C++ Filesystem Library
Features
Create File
Delete File
Read File
Write File
List Files and Directories
Create Directory
Delete Directory
Change Directory
Display Current Directory
Help Command
Project Structure
Mini-File-System-Simulator/ | |-- main.cpp |-- README.md |-- .gitignore

How to Run
Step 1: Compile
g++ -std=c++17 main.cpp -o osfs

Step 2: Execute
./osfs

For Windows:

osfs.exe

Available Commands
Command	Description
create	Create a file
delete	Delete a file
read	Read a file
write	Write into a file
ls	List files
mkdir	Create directory
rmdir	Delete empty directory
cd	Change directory
pwd	Show current directory
help	Show commands
exit	Exit application
Storage
All simulated files and directories are stored inside the OSFS_ROOT folder.

The storage persists between program executions.

Concepts Demonstrated
File Management
Directory Management
File I/O Operations
Command Interpretation
Object-Oriented Programming
Error Handling
Path Validation
Author
BTech Computer Science Student

Project Type
Operating Systems Mini Project

While the code is focused, press Alt+F1 for a menu of operations.
