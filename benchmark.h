#include <chrono>
#include <iomanip>

void comparePerformance() {
    using namespace chrono;

    const int TESTS = 100;
    const int SEARCHES = 1000;

    double times[3][4];

    string names[] = {
        "Array",
        "Linked List",
        "BST"
    };

    if (matchCount == 0) {
        cout << "No matches available for benchmarking!";
        return;
    }

    int firstId = nextId;
    int searchIds[SEARCHES];

    // Select existing match IDs for searching
    for (int i = 0; i < SEARCHES; i++) {
        searchIds[i] = matches[(i * 97) % matchCount].id;
    }

    Match testMatches[TESTS];

    for (int i = 0; i < TESTS; i++) {
        testMatches[i].id = firstId + i;
        testMatches[i].team1 = "Barcelona";
        testMatches[i].team2 = "Real Madrid";
        testMatches[i].score1 = 2;
        testMatches[i].score2 = 1;
        testMatches[i].year = 2025;
    }

    int found[3] = {0, 0, 0};

    for (int ds = 0; ds < 3; ds++) {

        // Insertion benchmark
        auto start = steady_clock::now();

        for (int i = 0; i < TESTS; i++) {
            if (ds == 0) {
                insertMatch("Barcelona", "Real Madrid",
                            2, 1, 2025, false);
            }
            else if (ds == 1) {
                insertList(testMatches[i]);
            }
            else {
                insertBST(testMatches[i]);
            }
        }

        times[ds][0] = duration<double, milli>(
            steady_clock::now() - start).count();

        // Searching benchmark
        start = steady_clock::now();

        for (int i = 0; i < SEARCHES; i++) {
            int id = searchIds[i];

            if (ds == 0) {
                if (searchMatch(id) != -1)
                    found[ds]++;
            }
            else if (ds == 1) {
                if (searchList(id) != NULL)
                    found[ds]++;
            }
            else {
                if (searchBST(id) != NULL)
                    found[ds]++;
            }
        }

        times[ds][1] = duration<double, milli>(
            steady_clock::now() - start).count();

        // Updating benchmark
        start = steady_clock::now();

        for (int i = 0; i < TESTS; i++) {
            int id = firstId + i;

            if (ds == 0)
                updateMatch(id, 3, 2, false);
            else if (ds == 1)
                updateList(id, 3, 2, false);
            else
                updateBST(id, 3, 2, false);
        }

        times[ds][2] = duration<double, milli>(
            steady_clock::now() - start).count();

        // Deletion benchmark
        start = steady_clock::now();

        for (int i = 0; i < TESTS; i++) {
            int id = firstId + i;

            if (ds == 0)
                deleteMatch(id, false);
            else if (ds == 1)
                deleteList(id, false);
            else
                deleteBST(id, false);
        }

        times[ds][3] = duration<double, milli>(
            steady_clock::now() - start).count();
    }

    nextId = firstId;

    // Execution time results
    cout << "\n====== PERFORMANCE COMPARISON ======\n";

    cout << fixed << setprecision(4);

    cout << left
         << setw(15) << "Structure"
         << setw(15) << "Insertion"
         << setw(15) << "Searching"
         << setw(15) << "Updating"
         << setw(15) << "Deletion"
         << endl;

    for (int i = 0; i < 3; i++) {
        cout << setw(15) << names[i];

        for (int j = 0; j < 4; j++) {
            cout << setw(15) << times[i][j];
        }

        cout << endl;
    }

    cout << "\nAll execution times are in milliseconds." << endl;
    cout << "100 insertions, updates and deletions." << endl;
    cout << "1000 searches per data structure." << endl;

    cout << "\nSuccessful Searches:" << endl;

    for (int i = 0; i < 3; i++) {
        cout << names[i] << ": " << found[i] << endl;
    }

    // Estimated memory consumption
    double arrayMemory =
        capacity * sizeof(Match) / 1000000.0;

    double listMemory =
        listCount * sizeof(Node) / 1000000.0;

    double bstMemory =
        treeCount * sizeof(TreeNode) / 1000000.0;

    cout << "\n===== ESTIMATED MEMORY USAGE =====\n";

    cout << "Array: " << arrayMemory << " MB" << endl;
    cout << "Linked List: " << listMemory << " MB" << endl;
    cout << "BST: " << bstMemory << " MB" << endl;
}