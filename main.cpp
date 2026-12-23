#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

struct Match {
    int id;
    string team1;
    string team2;
    int score1;
    int score2;
    int year;
};

const int SIZE = 50000;
int capacity = 60000;
int matchCount = 0;
int nextId = 50001;

Match* matches = new Match[capacity];

// Generate dataset
void generateMatches() {
    string teams[] = {
        "Real Madrid",
        "Barcelona",
        "Liverpool",
        "Manchester United",
        "Chelsea",
        "Arsenal",
        "Bayern Munich",
        "Manchester City"
    };

    for (int i = 0; i < SIZE; i++) {
        int t1 = rand() % 8;
        int t2 = rand() % 8;

        while (t1 == t2) {
            t2 = rand() % 8;
        }

        matches[i].id = i + 1;
        matches[i].team1 = teams[t1];
        matches[i].team2 = teams[t2];
        matches[i].score1 = rand() % 6;
        matches[i].score2 = rand() % 6;
        matches[i].year = 2000 + rand() % 26;
    }

    matchCount = SIZE;
}

// Search match
int searchMatch(int id) {
    for (int i = 0; i < matchCount; i++) {
        if (matches[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Display match
void displayMatch(int id) {
    int index = searchMatch(id);

    if (index == -1) {
        cout << "Match not found!" << endl;
        return;
    }

    cout << "Match ID: " << matches[index].id << endl;

    cout << matches[index].team1 << " "
         << matches[index].score1 << " - "
         << matches[index].score2 << " "
         << matches[index].team2 << endl;

    cout << "Year: " << matches[index].year << endl;
}

// Insert match
void insertMatch(string t1, string t2, int s1,
                 int s2, int year, bool showMessage = true)  {

    if (matchCount == capacity) {
        capacity = capacity * 2;

        Match* newArray = new Match[capacity];

        for (int i = 0; i < matchCount; i++) {
            newArray[i] = matches[i];
        }

        delete[] matches;
        matches = newArray;
    }

    matches[matchCount].id = nextId++;
    matches[matchCount].team1 = t1;
    matches[matchCount].team2 = t2;
    matches[matchCount].score1 = s1;
    matches[matchCount].score2 = s2;
    matches[matchCount].year = year;

    matchCount++;

    if (showMessage)
    cout << "Match inserted successfully!" << endl;
}


// Delete match
void deleteMatch(int id, bool showMessage = true) {
    int index = searchMatch(id);

    if (index == -1) {
        cout << "Match not found!" << endl;
        return;
    }

    for (int i = index; i < matchCount - 1; i++) {
        matches[i] = matches[i + 1];
    }

    matchCount--;

    if (showMessage)
    cout << "Match deleted successfully!" << endl;
}

// Update match
void updateMatch(int id, int s1, int s2,
                 bool showMessage = true) {
    int index = searchMatch(id);

    if (index == -1) {
        cout << "Match not found!" << endl;
        return;
    }

    matches[index].score1 = s1;
    matches[index].score2 = s2;

    if (showMessage)
    cout << "Match updated successfully!" << endl;
}

bool readInteger(int& number) {
    if (cin >> number) {
        return true;
    }

    if (!cin.eof()) {
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "Please enter a valid number!" << endl;
    }

    return false;
}

string selectClub() {
    string clubs[] = {
        "Real Madrid",
        "Barcelona",
        "Liverpool",
        "Manchester United",
        "Chelsea",
        "Arsenal",
        "Bayern Munich",
        "Manchester City"
    };

    cout << "\nSelect a club:\n";

    for (int i = 0; i < 8; i++) {
        cout << i + 1 << ". " << clubs[i] << endl;
    }

    int choice;

    cout << "Enter choice: ";

    if (!readInteger(choice)) {
        return "";
    }

    if (choice < 1 || choice > 8) {
        cout << "Invalid club!" << endl;
        return "";
    }

    return clubs[choice - 1];
}

 #include "Linkedlist.h"
 #include "BST.h"
 #include "statistics.h"
 #include "benchmark.h"

int main() {
    srand(42);

    generateMatches();
    generateList(matches, matchCount);
    generateBST(matches, 0, matchCount - 1);

    int choice = 0;

    cout << "50000 match records generated successfully!"
         << endl;

    while (choice != 9) {

        cout << "\n=======================================\n";
        cout << " FOOTBALL MATCH HISTORY AND STATISTICS\n";
        cout << "=======================================\n";

        cout << "Total Matches: " << matchCount << endl;

        cout << "\n1. Insert Match\n";
        cout << "2. Search Match\n";
        cout << "3. Delete Match\n";
        cout << "4. Update Match\n";
        cout << "5. Club Match History\n";
        cout << "6. Head-to-Head Statistics\n";
        cout << "7. Club Statistics\n";
        cout << "8. Compare Data Structures\n";
        cout << "9. Exit\n";

        cout << "\nEnter choice: ";

        if (!readInteger(choice)) {
            if (cin.eof())
                break;

            continue;
        }

        switch (choice) {

            case 1: {
                cout << "\nSelect first team:\n";
                string t1 = selectClub();

                if (t1 == "")
                    break;

                cout << "\nSelect second team:\n";
                string t2 = selectClub();

                if (t2 == "")
                    break;

                if (t1 == t2) {
                    cout << "Teams must be different!" << endl;
                    break;
                }

                int s1, s2, year;

                cout << "Enter first team score: ";
                if (!readInteger(s1))
                    break;

                cout << "Enter second team score: ";
                if (!readInteger(s2))
                    break;

                cout << "Enter year: ";
                if (!readInteger(year))
                    break;

                if (s1 < 0 || s2 < 0 || year < 1900
                    || year > 2100) {

                    cout << "Invalid score or year!" << endl;
                    break;
                }

                Match newMatch = {
                    nextId, t1, t2, s1, s2, year
                };

                insertMatch(t1, t2, s1, s2, year);
                insertList(newMatch);
                insertBST(newMatch);

                cout << "New Match ID: "
                     << newMatch.id << endl;

                break;
            }

            case 2: {
                int id;

                cout << "Enter Match ID: ";

                if (readInteger(id)) {
                    displayBST(id);
                }

                break;
            }

            case 3: {
                int id;

                cout << "Enter Match ID to delete: ";

                if (!readInteger(id))
                    break;

                if (searchBST(id) == NULL) {
                    cout << "Match not found!" << endl;
                    break;
                }

                deleteMatch(id, false);
                deleteList(id, false);
                deleteBST(id, false);

                cout << "Match deleted successfully!" << endl;

                break;
            }

            case 4: {
                int id, s1, s2;

                cout << "Enter Match ID to update: ";

                if (!readInteger(id))
                    break;

                if (searchBST(id) == NULL) {
                    cout << "Match not found!" << endl;
                    break;
                }

                cout << "Enter new first team score: ";
                if (!readInteger(s1))
                    break;

                cout << "Enter new second team score: ";
                if (!readInteger(s2))
                    break;

                if (s1 < 0 || s2 < 0) {
                    cout << "Invalid scores!" << endl;
                    break;
                }

                updateMatch(id, s1, s2, false);
                updateList(id, s1, s2, false);
                updateBST(id, s1, s2, false);

                cout << "Match updated successfully!" << endl;

                break;
            }

            case 5: {
                string club = selectClub();

                if (club != "")
                    clubHistory(club);

                break;
            }

            case 6: {
                cout << "\nSelect first club:\n";
                string club1 = selectClub();

                if (club1 == "")
                    break;

                cout << "\nSelect second club:\n";
                string club2 = selectClub();

                if (club2 != "")
                    headToHead(club1, club2);

                break;
            }

            case 7: {
                string club = selectClub();

                if (club != "")
                    clubStatistics(club);

                break;
            }

            case 8: {
                comparePerformance();
                break;
            }

            case 9: {
                cout << "Exiting program..." << endl;
                break;
            }

            default: {
                cout << "Invalid choice!" << endl;
            }
        }
    }

    delete[] matches;
    clearList();
    clearBST();

    return 0;
}