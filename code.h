#pragma once
#include <string>
#include <vector>
#include <stdexcept>

// ===== Enums =====
enum class PlayerPosition { QB, RB, WR, TE, NUM_POSITIONS };
enum class Play { PASSING, RUSHING, NUM_PLAYS };

// ===== PlayerStats =====
struct PlayerStats {
    int num_pass_attempts;
    int num_pass_completions;
    int num_rush_attempts;
    int num_touchdowns;
    int yards_passing;
    int yards_rushing;

    PlayerStats()
        : num_pass_attempts(0), num_pass_completions(0),
          num_rush_attempts(0), num_touchdowns(0),
          yards_passing(0), yards_rushing(0) {}
};

// ===== Player =====
struct Player {
    std::string name;
    PlayerPosition position;
    std::string team;
    std::string jersey_number;
    int rating;
    PlayerStats game_stats;

    Player()
        : name(""), position(PlayerPosition::NUM_POSITIONS),
          team(""), jersey_number("-1"), rating(0), game_stats() {}
};

// ===== Team =====
struct Team {
    std::string name;
    std::vector<Player> roster;
};

// ===== Scoreboard =====
struct Scoreboard {
    int home_score;
    int away_score;
    int current_down;
    int yards_to_go;

    Scoreboard()
        : home_score(0), away_score(0), current_down(1), yards_to_go(10) {}
};

// ===== Prototypes =====
bool observeBernoulli(double p, int seed);
int  observeUniformInt(int minInclusive, int maxInclusive, int seed);

double calcPlayProb(Team& team, Play play);
Player& getQB(Team& team);
Player& getPlayer(Team& team, Play play, int seed);

bool execPassingPlay(Team& team, Player& qb, Player& receiverOrTE,
                     Scoreboard& sb, int seed);
bool execRushingPlay(Team& team, Player& qb, Player& rusher,
                     Scoreboard& sb, int seed);

void displayScoreboard(const std::string& home,
                       const std::string& away,
                       const Scoreboard& sb);
void displayTeamStats(const Team& team,
                      const std::string& home,
                      const std::string& away,
                      const Scoreboard& sb);

void simulatePossession(Team& home, Scoreboard& sb);
