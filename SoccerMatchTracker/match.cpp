#include "match.h"
#include <iostream>
using namespace std;

Match::Match(string name, int ours, int theirs)
    : opponent(name), ourScore(ours), theirScore(theirs) {
}

string Match::getResult() const {
  if (ourScore > theirScore) {
    return "Win";
  }
  if (ourScore < theirScore) {
    return "Loss";
  }
  return "Draw";
}

void Match::print() const {
  cout << getType() << " vs. " << opponent << " | "
       << ourScore << "-" << theirScore << " | " << getResult() << endl;
}

void Match::save(ostream& file) const {
  file << getType() << "," << opponent << ","
       << ourScore << "," << theirScore << endl;
}

LeagueMatch::LeagueMatch(string name, int ours, int theirs)
    : Match(name, ours, theirs) {
}

int LeagueMatch::getPoints() const {
  string result = getResult();

  if (result == "Win") {
    return 3;
  }
  if (result == "Draw") {
    return 1;
  }
  return 0;
}

string LeagueMatch::getType() const {
  return "League";
}

FriendlyMatch::FriendlyMatch(string name, int ours, int theirs)
    : Match(name, ours, theirs) {
}

int FriendlyMatch::getPoints() const {
  return 0;
}

string FriendlyMatch::getType() const {
  return "Friendly";
}
