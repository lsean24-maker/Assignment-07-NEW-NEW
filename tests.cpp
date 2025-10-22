#include "code.h"
#include <iostream>
#include <cassert>
using namespace std;

int main() {
    // Basic sanity tests for required functions
    Team t;
    t.name = "Testers";

    Player qb{"QB_Test", PlayerPosition::QB, "Testers", "1", 90};
    Player rb{"RB_Test", PlayerPosition::RB, "Testers", "2", 80};
    Player wr{"WR_Test", PlayerPosition::WR, "Testers", "3", 85};
    Player te{"TE_Test", PlayerPosition::TE, "Testers", "4", 88};
    t.roster = {qb, rb, wr, te};

    Scoreboard sb;

    // Check basic function calls
    assert(observeBernoulli(0.0, 1) == false);
    assert(observeBernoulli(1.0, 1) == true);

    int r = observeUniformInt(1, 5, 123);
    assert(r >= 1 && r <= 5);

    double passProb = calcPlayProb(t, Play::PASSING);
    assert(passProb >= 0 && passProb <= 1);

    Player& qbRef = getQB(t);
    assert(qbRef.position == PlayerPosition::QB);

    Player& recv = getPlayer(t, Play::PASSING, 100);
    Player& rus = getPlayer(t, Play::RUSHING, 200);

    bool p = execPassingPlay(t, qbRef, recv, sb, 100);
    bool rsh = execRushingPlay(t, qbRef, rus, sb, 200);

    displayScoreboard("Home", "Away", sb);
    displayTeamStats(t, "Home", "Away", sb);

    cout << "All test functions executed successfully." << endl;
    return 0;
}
