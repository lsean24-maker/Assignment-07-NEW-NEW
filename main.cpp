#include "code.h"
#include <iostream>
#include <limits>
using namespace std;

void pressEnter() {
    cout << "Press Enter to continue..." << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    Team home;
    home.name = "Chiefs";

    Player qb{"Mahomes", PlayerPosition::QB, "Chiefs", "15", 95};
    Player rb1{"Pacheco", PlayerPosition::RB, "Chiefs", "10", 88};
    Player rb2{"Edwards-Helaire", PlayerPosition::RB, "Chiefs", "25", 80};
    Player wr1{"Brown", PlayerPosition::WR, "Chiefs", "11", 90};
    Player wr2{"Rice", PlayerPosition::WR, "Chiefs", "4", 85};
    Player te{"Kelce", PlayerPosition::TE, "Chiefs", "87", 97};

    home.roster = {qb, rb1, rb2, wr1, wr2, te};

    string away = "Patriots";
    Scoreboard sb;

    cout << "The Chiefs have the possession." << endl;
    pressEnter();

    simulatePossession(home, sb);
    displayTeamStats(home, home.name, away, sb);
}
