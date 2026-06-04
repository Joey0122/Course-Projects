#include <iostream>
#include <string>
#include "dlist.h"

using std::cin;
using std::cout;
using std::string;

int main() {
    try {
        Dlist<string> playlist;
        string command;

        while (cin >> command) {
            if (command == "a") {
                string song;
                cin >> song;
                playlist.insertBack(new string(song));
            } else if (command == "p") {
                string song;
                cin >> song;
                playlist.insertFront(new string(song));
            } else if (command == "y") {
                if (playlist.isEmpty()) {
                    cout << "Playlist is empty\n";
                } else {
                    const string * const song_ptr = playlist.removeFront();
                    cout << "Playing: " << *song_ptr << "\n";
                    delete song_ptr;
                }
            } else if (command == "d") {
                if (playlist.isEmpty()) {
                    cout << "Playlist is empty\n";
                } else {
                    const string * const song_ptr = playlist.removeBack();
                    cout << "Dropped: " << *song_ptr << "\n";
                    delete song_ptr;
                }
            } else if (command == "l") {
                Dlist<string> temp;
                while (!playlist.isEmpty()) {
                    string * const song_ptr = playlist.removeFront();
                    cout << *song_ptr << " ";
                    temp.insertBack(song_ptr);
                }
                cout << "\n";

                while (!temp.isEmpty()) {
                    playlist.insertBack(temp.removeFront());
                }
            } else if (command == "q") {
                break;
            } else {
                cout << "Bad input\n";
            }
        }
    } catch (...) {
        return 1;
    }

    return 0;
}
