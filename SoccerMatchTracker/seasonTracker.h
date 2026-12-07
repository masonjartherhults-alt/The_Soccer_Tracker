#ifndef SEASON_TRACKER_H
#define SEASON_TRACKER_H

#include "match.h"

class SeasonTracker {
private:
  static const int MAX = 100;
  Match* matches[MAX];
  int count;
  std::string teamName;

  Match* createMatch(std::string type, std::string opponent, int ours, int theirs);

  SeasonTracker(const SeasonTracker&) = delete;
  SeasonTracker& operator=(const SeasonTracker&) = delete;

public:
  SeasonTracker(std::string name);
  ~SeasonTracker();

  void loadMatches();
  void addMatch(std::string type, std::string opponent, int ours, int theirs);
  void showResults() const;
  void showSummary() const;
};

#endif
