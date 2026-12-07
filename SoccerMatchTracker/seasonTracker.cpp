#include "seasonTracker.h"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;

SeasonTracker::SeasonTracker(string name) {
  teamName = name;
  count = 0;
}

SeasonTracker::~SeasonTracker() {
  for (int i = 0; i < count; i++) {
    delete matches[i];
  }
}

Match* SeasonTracker::createMatch(string type, string opponent, int ours, int theirs) {
  if (type == "League") {
    return new LeagueMatch(opponent, ours, theirs);
  }
  return new FriendlyMatch(opponent, ours, theirs);
}

void SeasonTracker::loadMatches() {
  ifstream file("team_matches.csv");
  string line;

  while (count < MAX && getline(file, line)) {
    stringstream row(line);
    string savedTeam, type, opponent;
    int ours, theirs;
    char comma, extra;

    getline(row, savedTeam, ',');
    if (savedTeam != teamName) {
      continue;
    }

    getline(row, type, ',');
    getline(row, opponent, ',');

    if (!(row >> ours >> comma >> theirs) || comma != ',' || (row >> extra)) {
      continue;
    }
    if ((type != "League" && type != "Friendly") || opponent.empty()
        || ours < 0 || theirs < 0) {
      continue;
    }

    matches[count] = createMatch(type, opponent, ours, theirs);
    count++;
  }
}

void SeasonTracker::addMatch(string type, string opponent, int ours, int theirs) {
  if (count == MAX) {
    cout << "This team already has 100 matches." << endl;
    return;
  }

  Match* match = createMatch(type, opponent, ours, theirs);
  ofstream file("team_matches.csv", ios::app);
  file << teamName << ",";
  match->save(file);
  file.close();

  if (!file) {
    cout << "Could not save the match." << endl;
    delete match;
    return;
  }

  matches[count] = match;
  count++;
  cout << "Match saved." << endl;
}

void SeasonTracker::showResults() const {
  if (count == 0) {
    cout << "No matches recorded yet." << endl;
  }

  for (int i = 0; i < count; i++) {
    matches[i]->print();
  }
}

void SeasonTracker::showSummary() const {
  int wins = 0;
  int draws = 0;
  int losses = 0;
  int points = 0;

  for (int i = 0; i < count; i++) {
    string result = matches[i]->getResult();

    if (result == "Win") {
      wins++;
    } else if (result == "Draw") {
      draws++;
    } else {
      losses++;
    }

    points += matches[i]->getPoints();
  }

  cout << "Wins: " << wins << endl;
  cout << "Draws: " << draws << endl;
  cout << "Losses: " << losses << endl;
  cout << "League points: " << points << endl;
}
