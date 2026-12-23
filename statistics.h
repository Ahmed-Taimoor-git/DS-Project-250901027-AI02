// Club match history
void clubHistory(string club) {
    int total = 0;

    cout << "\n===== MATCH HISTORY =====\n";
    cout << "Club: " << club << endl;

    for (int i = 0; i < matchCount; i++) {
        if (matches[i].team1 == club ||
            matches[i].team2 == club) {

            total++;

            if (total <= 10) {
                cout << matches[i].id << ": "
                     << matches[i].team1 << " "
                     << matches[i].score1 << " - "
                     << matches[i].score2 << " "
                     << matches[i].team2 << " ("
                     << matches[i].year << ")" << endl;
            }
        }
    }

    cout << "\nTotal Matches: " << total << endl;

    if (total > 10) {
        cout << "Showing first 10 matches." << endl;
    }
}

// Head-to-head statistics
void headToHead(string club1, string club2) {
    int total = 0;
    int wins1 = 0;
    int wins2 = 0;
    int draws = 0;
    int goals1 = 0;
    int goals2 = 0;

    if (club1 == club2) {
        cout << "Please select two different clubs!" << endl;
        return;
    }

    for (int i = 0; i < matchCount; i++) {
        int s1, s2;

        if (matches[i].team1 == club1 &&
            matches[i].team2 == club2) {

            s1 = matches[i].score1;
            s2 = matches[i].score2;
        }
        else if (matches[i].team1 == club2 &&
                 matches[i].team2 == club1) {

            s1 = matches[i].score2;
            s2 = matches[i].score1;
        }
        else {
            continue;
        }

        total++;

        goals1 += s1;
        goals2 += s2;

        if (s1 > s2) {
            wins1++;
        }
        else if (s2 > s1) {
            wins2++;
        }
        else {
            draws++;
        }
    }

    cout << "\n===== HEAD-TO-HEAD STATISTICS =====\n";

    cout << club1 << " vs " << club2 << endl;
    cout << "Total Matches: " << total << endl;
    cout << club1 << " Wins: " << wins1 << endl;
    cout << club2 << " Wins: " << wins2 << endl;
    cout << "Draws: " << draws << endl;
    cout << club1 << " Goals: " << goals1 << endl;
    cout << club2 << " Goals: " << goals2 << endl;
}

// Club performance statistics
void clubStatistics(string club) {
    int played = 0;
    int wins = 0;
    int draws = 0;
    int losses = 0;
    int goalsFor = 0;
    int goalsAgainst = 0;

    for (int i = 0; i < matchCount; i++) {
        int scored, conceded;

        if (matches[i].team1 == club) {
            scored = matches[i].score1;
            conceded = matches[i].score2;
        }
        else if (matches[i].team2 == club) {
            scored = matches[i].score2;
            conceded = matches[i].score1;
        }
        else {
            continue;
        }

        played++;

        goalsFor += scored;
        goalsAgainst += conceded;

        if (scored > conceded) {
            wins++;
        }
        else if (scored == conceded) {
            draws++;
        }
        else {
            losses++;
        }
    }

    cout << "\n===== CLUB STATISTICS =====\n";
    cout << "Club: " << club << endl;
    cout << "Matches Played: " << played << endl;
    cout << "Wins: " << wins << endl;
    cout << "Draws: " << draws << endl;
    cout << "Losses: " << losses << endl;
    cout << "Goals Scored: " << goalsFor << endl;
    cout << "Goals Conceded: " << goalsAgainst << endl;
    cout << "Goal Difference: "
         << goalsFor - goalsAgainst << endl;

    if (played > 0) {
        cout << "Win Percentage: "
             << (wins * 100.0) / played
             << "%" << endl;
    }
}