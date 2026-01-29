#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

int main() {
    string path;
    string mask;
    string word;

    cout << "Write path: ";
    getline(cin, path);

    cout << "write mask[___.txt]: ";
    getline(cin, mask);

    cout << "write Word: ";
    getline(cin, word);

    string searchPath = path + "\\" + mask;

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);

    if (hFind == INVALID_HANDLE_VALUE) {
        cout << "File not found" << endl;
        return 0;
    }

    do {
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            continue;

        string fileName = path + "\\" + findData.cFileName;
        ifstream file(fileName.c_str());

        if (!file.is_open())
            continue;

        string line;
        bool found = false;

        while (getline(file, line)) {
            if (line.find(word) != string::npos) {
                found = true;
                break;
            }
        }

        file.close();

        if (found) {
            cout << "Word " << word << " was be found in " << mask << endl;
        }

    } while (FindNextFileA(hFind, &findData));

    FindClose(hFind);
    return 0;
}
