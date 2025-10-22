#include "code.h"
#include <iostream>
#include <random>
#include <chrono>
using namespace std;

// ===== Validation =====
static void ensure_nonneg(int x, const char* msg) {
    if (x < 0) throw runtime_error(msg);
}

// ===== RNG helpers =====
static mt19937 make_rng(int seed) {
    return mt19937(static_cast<mt19937::result_type>(seed));
}

bool observeBernoulli(double p, int seed) {
    if (!(p >= 0.0 && p <= 1.0))
        throw runtime_error("Bernoulli parameter out of [0,1]");
    auto rng = make_rng(seed);
    bernoulli_distribution B(p);
    return B(rng);
}

int observeUniformInt(int minInclusive, int maxInclusive, int seed) {
    if (minInclusive > maxInclusive)
        throw runtime_error("Left end must be <= right end");
    auto rng = make_rng(seed);
    uniform_int_distribution<int> U(minInclusive, maxInclusive);
    return U(rng);
}

// ===== Helpers =====
static double average_rating(const vector<Player*>& v) {
    if (v.empty()) return 0.0;
    long long sum = 0;
    for (auto* p : v) {
        ensure_nonneg(p->rating, "Negative value not allowed");
        sum += p->rating;
    }
    return static_cast<double>(sum) / v.size();
}

// ===== calcPlayProb =====
double calcPlayProb(Team& team, Play play) {
    vector<Player*> passers, rushers;
    for (auto& p : team.roster) {
        if (p.position == PlayerPosition::QB ||
            p.position == PlayerPosition::WR ||
            p.position == PlayerPosition::TE)
            passers.push_back(&p);
        rushers.push_back(&p); // everyone can rush
    }

    double r_pass = average_rating(passers);
    double r_rush = average_rating(rushers);
    double denom = r_pass + r_rush;
    if (denom <= 0.0) return (play == Play::PASSING) ? 0.0 : 1.0;
    double p_pass = r_pass / denom;
    return (play == Play::PASSING) ? p_pass : (1.0 - p_pass);
}

// ===== getQB =====
Player& getQB(Team& team) {
    for (auto& p : team.roster)
        if (p.position == PlayerPosition::QB) return p;
    throw runtime_error("No QB found");
}

// ===== getPlayer =====
Player& getPlayer(Team& team, Play play, int seed) {
    vector<int> idx;
    for (int i = 0; i < (int)team.roster.size(); ++i) {
        auto pos = team.roster[i].position;
        if (play == Play::PASSING) {
            if (pos == PlayerPosition::WR || pos == PlayerPosition::TE)
                idx.push_back(i);
        } else {
            if (pos == PlayerPosition::RB || pos == PlayerPosition::QB)
                idx.push_back(i);
        }
    }
    if (idx.empty()) throw runtime_error("No eligible player found");
    int k = observeUniformInt(0, (int)idx.size() - 1, seed);
    return team.roster[idx[k]];
}

// ===== execPassingPlay =====
bool execPassingPlay(Team& team, Player& qb, Player& rec,
                     Scoreboard& sb, int seed) {
    cout << "Passing play is called.\nPress Enter to continue...\n";
    double p = (qb.rating + rec.rating) / 300.0;
    bool success = observeBernoulli(p, seed);

    qb.game_stats.num_pass_attempts++;
    rec.game_stats.num_pass_attempts++;

    if (success) {
        qb.game_stats.num_pass_completions++;
        rec.game_stats.num_pass_completions++;
        cout << "Passing play is successful.\nPress Enter to continue...\n";
        int y = observeUniformInt(5, 30, seed);
        qb.game_stats.yards_passing += y;
        rec.game_stats.yards_passing += y;
        sb.yards_to_go -= y;
        cout << y << " yards gained.\nPress Enter to continue...\n";
        return true;
    } else {
        cout << "Passing play is NOT successful.\nPress Enter to continue...\n";
        return false;
    }
}

// ===== execRushingPlay =====
bool execRushingPlay(Team& team, Player& qb, Player& rusher,
                     Scoreboard& sb, int seed) {
    cout << "Rushing play is called.\nPress Enter to continue...\n";
    rusher.game_stats.num_rush_attempts++;
    double p = (qb.rating + rusher.rating) / 300.0;
    bool success = observeBernoulli(p, seed);

    if (success) {
        cout << "Rushing play is successful.\nPress Enter to continue...\n";
        int y = observeUniformInt(1, 5, seed);
        rusher.game_stats.yards_rushing += y;
        sb.yards_to_go -= y;
        cout << y << " yards gained.\nPress Enter to continue...\n";
        return true;
    } else {
        cout << "Rushing play is NOT successful.\nPress Enter to continue...\n";
        return false;
    }
}

// ===== displayScoreboard =====
void displayScoreboard(const string& home, const string& away,
                       const Scoreboard& sb) {
    cout << "\nScoreboard — " << home << ": " << sb.home_score
         << "  " << away << ": " << sb.away_score << "\n";
    cout << "Down & Distance: " << sb.current_down << " & "
         << sb.yards_to_go << "\n";
}

// ===== displayTeamStats =====
void displayTeamStats(const Team& team, const string& home,
                      const string& away, const Scoreboard& sb) {
    cout << "\nFinal score:\n" << home << ": " << sb.home_score
         << " - " << away << ": " << sb.away_score << "\n\n";

    cout << "Game statistics of " << home << " players:\n";
    for (const auto& p : team.roster) {
        cout << p.name << " contributed to " << home << ". ";
        cout << "He threw " << p.game_stats.num_pass_completions
             << " successful pass(es) out of " << p.game_stats.num_pass_attempts
             << " attempt(s) with " << p.game_stats.yards_passing
             << " passed yard(s). ";
        cout << "He had " << p.game_stats.num_rush_attempts
             << " rush attempt(s) with " << p.game_stats.yards_rushing
             << " rushed yard(s).\n";
    }
}

// ===== simulatePossession =====
void simulatePossession(Team& home, Scoreboard& sb) {
    auto base_seed =
        (int)chrono::steady_clock::now().time_since_epoch().count();

    while (sb.current_down <= 4 && sb.yards_to_go > 0) {
        cout << sb.current_down << " and " << sb.yards_to_go
             << "\nPress Enter to continue...\n";
        double p_pass = calcPlayProb(home, Play::PASSING);
        bool choosePass = observeBernoulli(p_pass, base_seed + sb.current_down);

        Player& qb = getQB(home);
        bool success = false;
        if (choosePass) {
            Player& rec = getPlayer(home, Play::PASSING,
                                    base_seed + 101 + sb.current_down);
            success = execPassingPlay(home, qb, rec, sb,
                                      base_seed + 202 + sb.current_down);
        } else {
            Player& rus = getPlayer(home, Play::RUSHING,
                                    base_seed + 303 + sb.current_down);
            success = execRushingPlay(home, qb, rus, sb,
                                      base_seed + 404 + sb.current_down);
        }

        if (!success) sb.current_down++;
        if (sb.yards_to_go <= 0) {
            sb.current_down = 1;
            sb.yards_to_go = 10;
        }
    }

    if (sb.yards_to_go > 0)
        cout << "No more downs, possession is turned over to the away team.\n";
    cout << "Possession over.\n";
}
