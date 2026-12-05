#include <iostream>
#include <string>

using namespace std;

int main() {
	cout << "\033[2J\033[H" << flush;
    string command;
    while (true) {
        cout << "veil@ ";

        if (!getline(cin, command) || command == "exit") {
            break;
        }

        if (command.empty()) {
            continue;
        }

        if (command == "help") {
            cout << "Available commands: help, exit \n";
        } else {
            cout << "[!] Unknown command. For available commands type 'help' \n";
        }
    }
	cout << "Bye! Come back to veil \n";
    return 0;
}

// cmake --build build && ./build/veil_client