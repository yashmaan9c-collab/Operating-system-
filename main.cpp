
#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;
namespace fs = std::filesystem;

class MiniFileSystem {
private:
    fs::path root;
    fs::path current;

    // Remove extra spaces from input
    string trim(string s) {
        size_t start = s.find_first_not_of(" \t");
        if (start == string::npos)
            return "";

        size_t end = s.find_last_not_of(" \t");
        return s.substr(start, end - start + 1);
    }

    // Convert user input into a safe virtual path
    bool resolvePath(const string& input, fs::path& result) {
        fs::path p(input);

        if (p.empty() || p.is_absolute()) {
            cout << "Invalid path!\n";
            return false;
        }

        result = (root / current / p).lexically_normal();

        fs::path relative = result.lexically_relative(root);

        if (relative.empty() ||
            relative == "." ||
            *relative.begin() == "..") {
            cout << "Access outside virtual file system denied!\n";
            return false;
        }

        return true;
    }

public:

    MiniFileSystem() {
        root = fs::absolute("OSFS_ROOT");
        fs::create_directories(root);
        current = fs::path();
    }

    // Create a new file
    void createFile(const string& name) {
        fs::path path;

        if (!resolvePath(name, path))
            return;

        if (fs::exists(path)) {
            cout << "File or directory already exists!\n";
            return;
        }

        ofstream file(path);

        if (file.is_open()) {
            cout << "File created successfully!\n";
            file.close();
        } else {
            cout << "Error creating file!\n";
        }
    }

    // Delete an existing file
    void deleteFile(const string& name) {
        fs::path path;

        if (!resolvePath(name, path))
            return;

        if (!fs::exists(path)) {
            cout << "File does not exist!\n";
            return;
        }

        if (!fs::is_regular_file(path)) {
            cout << "This is not a regular file!\n";
            return;
        }

        if (fs::remove(path))
            cout << "File deleted successfully!\n";
        else
            cout << "Unable to delete file!\n";
    }

    // Read file contents
    void readFile(const string& name) {
        fs::path path;

        if (!resolvePath(name, path))
            return;

        if (!fs::exists(path) ||
            !fs::is_regular_file(path)) {
            cout << "File does not exist!\n";
            return;
        }

        ifstream file(path);

        if (!file.is_open()) {
            cout << "Unable to open file!\n";
            return;
        }

        cout << "\n----- File Contents -----\n";

        string line;

        while (getline(file, line)) {
            cout << line << '\n';
        }

        cout << "-------------------------\n";

        file.close();
    }

    // Write content into a file
    void writeFile(const string& name) {
        fs::path path;

        if (!resolvePath(name, path))
            return;

        if (!fs::exists(path) ||
            !fs::is_regular_file(path)) {
            cout << "File does not exist! Create it first.\n";
            return;
        }

        ofstream file(path, ios::trunc);

        if (!file.is_open()) {
            cout << "Unable to open file!\n";
            return;
        }

        cout << "Enter content (type . on a new line to finish):\n";

        string line;

        while (getline(cin, line)) {
            if (line == ".")
                break;

            file << line << '\n';
        }

        file.close();

        cout << "File written successfully!\n";
    }

    // List files and directories
    void listFiles(const string& name = "") {
        fs::path path = root / current;

        if (!name.empty()) {
            if (!resolvePath(name, path))
                return;
        }

        if (!fs::exists(path) || !fs::is_directory(path)) {
            cout << "Directory does not exist!\n";
            return;
        }

        vector<fs::directory_entry> entries;

        for (const auto& entry : fs::directory_iterator(path)) {
            entries.push_back(entry);
        }

        sort(entries.begin(), entries.end(),
             [](const auto& a, const auto& b) {
                 return a.path().filename().string() <
                        b.path().filename().string();
             });

        cout << "\n----- File List -----\n";

        if (entries.empty()) {
            cout << "Directory is empty.\n";
        }

        for (const auto& entry : entries) {
            if (entry.is_directory()) {
                cout << "[DIR]  ";
            } else {
                cout << "[FILE] ";
            }

            cout << entry.path().filename().string() << '\n';
        }

        cout << "---------------------\n";
    }

    // Create a directory
    void createDirectory(const string& name) {
        fs::path path;

        if (!resolvePath(name, path))
            return;

        if (fs::exists(path)) {
            cout << "Directory or file already exists!\n";
            return;
        }

        if (fs::create_directory(path))
            cout << "Directory created successfully!\n";
        else
            cout << "Unable to create directory!\n";
    }

    // Delete an empty directory
    void deleteDirectory(const string& name) {
        fs::path path;

        if (!resolvePath(name, path))
            return;

        if (!fs::exists(path) || !fs::is_directory(path)) {
            cout << "Directory does not exist!\n";
            return;
        }

        if (!fs::is_empty(path)) {
            cout << "Directory is not empty! Delete its contents first.\n";
            return;
        }

        if (fs::remove(path))
            cout << "Directory deleted successfully!\n";
        else
            cout << "Unable to delete directory!\n";
    }

    // Change current directory
    void changeDirectory(const string& name) {
        fs::path path;

        if (name == "..") {
            if (!current.empty())
                current = current.parent_path();

            cout << "Directory changed.\n";
            return;
        }

        if (name == ".") {
            return;
        }

        if (!resolvePath(name, path))
            return;

        if (!fs::exists(path) || !fs::is_directory(path)) {
            cout << "Directory does not exist!\n";
            return;
        }

        current = path.lexically_relative(root);

        cout << "Directory changed successfully!\n";
    }

    // Display current location
    void showLocation() {
        cout << "/";

        if (!current.empty())
            cout << current.generic_string();

        cout << '\n';
    }

    // Display available commands
    void help() {
        cout << "\n========== OSFS COMMANDS ==========\n";
        cout << "create <file>     - Create a file\n";
        cout << "delete <file>     - Delete a file\n";
        cout << "read <file>       - Read a file\n";
        cout << "write <file>      - Write into a file\n";
        cout << "ls                - List files and directories\n";
        cout << "mkdir <dir>       - Create directory\n";
        cout << "rmdir <dir>       - Delete empty directory\n";
        cout << "cd <dir>          - Change directory\n";
        cout << "pwd               - Show current directory\n";
        cout << "help              - Show commands\n";
        cout << "exit              - Exit simulator\n";
        cout << "===================================\n";
    }

    // Main command interpreter
    void run() {
        string commandLine;

        cout << "\n====================================\n";
        cout << "      MINI FILE SYSTEM SIMULATOR    \n";
        cout << "====================================\n";

        cout << "Type 'help' to see available commands.\n";

        while (true) {
            cout << "\nOSFS> ";

            if (!getline(cin, commandLine))
                break;

            commandLine = trim(commandLine);

            if (commandLine.empty())
                continue;

            size_t pos = commandLine.find(' ');

            string command;
            string argument;

            if (pos == string::npos) {
                command = commandLine;
            } else {
                command = commandLine.substr(0, pos);
                argument = trim(commandLine.substr(pos + 1));
            }

            // Support quoted file and directory names
            if (argument.size() >= 2 &&
                argument.front() == '"' &&
                argument.back() == '"') {
                argument = argument.substr(1, argument.size() - 2);
            }

            if (command == "create") {
                if (argument.empty())
                    cout << "Usage: create <filename>\n";
                else
                    createFile(argument);
            }

            else if (command == "delete") {
                if (argument.empty())
                    cout << "Usage: delete <filename>\n";
                else
                    deleteFile(argument);
            }

            else if (command == "read") {
                if (argument.empty())
                    cout << "Usage: read <filename>\n";
                else
                    readFile(argument);
            }

            else if (command == "write") {
                if (argument.empty())
                    cout << "Usage: write <filename>\n";
                else
                    writeFile(argument);
            }

            else if (command == "ls") {
                listFiles(argument);
            }

            else if (command == "mkdir") {
                if (argument.empty())
                    cout << "Usage: mkdir <directory>\n";
                else
                    createDirectory(argument);
            }

            else if (command == "rmdir") {
                if (argument.empty())
                    cout << "Usage: rmdir <directory>\n";
                else
                    deleteDirectory(argument);
            }

            else if (command == "cd") {
                if (argument.empty())
                    cout << "Usage: cd <directory>\n";
                else
                    changeDirectory(argument);
            }

            else if (command == "pwd") {
                showLocation();
            }

            else if (command == "help") {
                help();
            }

            else if (command == "exit") {
                cout << "Exiting Mini File System Simulator...\n";
                break;
            }

            else {
                cout << "Invalid command! Type 'help' for commands.\n";
            }
        }
    }
};

int main() {
    try {
        MiniFileSystem osfs;
        osfs.run();
    }
    catch (const fs::filesystem_error& e) {
        cerr << "File System Error: " << e.what() << '\n';
        return 1;
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
