#include "seasonTracker.h"
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

bool readNumber(string prompt, int& number) {
  string line;
  cout << prompt;

  while (getline(cin, line)) {
    stringstream input(line);
    char extra;

    if ((input >> number) && number >= 0 && !(input >> extra)) {
      return true;
    }

    cout << "Enter a whole number of zero or higher." << endl;
    cout << prompt;
  }
  return false;
}

bool validName(string name) {
  return name.find_first_not_of(" \t") != string::npos
      && name.find_first_of(",\"\r\n") == string::npos;
}

void enterMatch(SeasonTracker& season, string teamName) {
  int choice, ours, theirs;
  string type, opponent;

  if (!readNumber("1. League  2. Friendly: ", choice)) {
    return;
  }

  if (choice == 1) {
    type = "League";
  } else if (choice == 2) {
    type = "Friendly";
  } else {
    cout << "Choose 1 or 2." << endl;
    return;
  }

  cout << "Opponent: ";
  if (!getline(cin, opponent)) {
    return;
  }

  if (!validName(opponent)) {
    cout << "Enter an opponent name without commas or double quotes." << endl;
    return;
  }

  if (readNumber(teamName + " score: ", ours)
      && readNumber(opponent + " score: ", theirs)) {
    season.addMatch(type, opponent, ours, theirs);
  }
}

int main() {
  string teamName;
  cout << "Enter your team name: ";

  while (getline(cin, teamName) && !validName(teamName)) {
    cout << "Enter a team name without commas or double quotes." << endl;
    cout << "Enter your team name: ";
  }

  if (!cin) {
    return 0;
  }

  SeasonTracker season(teamName);
  season.loadMatches();

  int choice = -1;

  while (choice != 0) {
    cout << "\nSoccer Match Tracker - " << teamName << endl;
    cout << "1. Add match" << endl;
    cout << "2. View results" << endl;
    cout << "3. View season summary" << endl;
    cout << "0. Exit" << endl;

    if (!readNumber("Choice: ", choice)) {
      break;
    }

    if (choice == 1) {
      enterMatch(season, teamName);
    } else if (choice == 2) {
      cout << "\n" << teamName << " results" << endl;
      season.showResults();
    } else if (choice == 3) {
      cout << "\n" << teamName << " season summary" << endl;
      season.showSummary();
    } else if (choice != 0) {
      cout << "Choose a number from 0 to 3." << endl;
    }
  }

  return 0;
}
