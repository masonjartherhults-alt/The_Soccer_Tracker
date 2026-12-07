#ifndef MATCH_H
#define MATCH_H

#include <ostream>
#include <string>

class Match {
private:
  std::string opponent;
  int ourScore;
  int theirScore;

public:
  Match(std::string name, int ours, int theirs);
  virtual ~Match() {}

  virtual int getPoints() const = 0;
  virtual std::string getType() const = 0;

  std::string getResult() const;
  void print() const;
  void save(std::ostream& file) const;
};

class LeagueMatch : public Match {
public:
  LeagueMatch(std::string name, int ours, int theirs);
  int getPoints() const override;
  std::string getType() const override;
};

class FriendlyMatch : public Match {
public:
  FriendlyMatch(std::string name, int ours, int theirs);
  int getPoints() const override;
  std::string getType() const override;
};

#endif
