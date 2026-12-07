#The Soccer Tracker

I made this program so a coach or player can save soccer scores and see what their record is. It shows past results, the team's record, and league points.

## Algorithm

1. Load up to 100 saved matches when the program starts.
2. To add a match, enter the opponent, both scores, and whether it was a league match or a friendly. Save the match to `matches.csv`.
3. Compare the two scores to tell if the match was a win, draw, or loss.
4. Count the wins, draws, and losses. A league win is worth 3 points, a league draw is worth 1, and a league loss is worth 0. Friendlies count toward the record and earn 0 points.

## UML

```mermaid
classDiagram
    class Match {
        Opponent and scores
        Win, draw, or loss
    }
    class LeagueMatch {
        League points
    }
    class FriendlyMatch {
        Zero league points
    }
    class SeasonTracker {
        Up to 100 matches
        Saved results and season totals
    }
    Match <|-- LeagueMatch
    Match <|-- FriendlyMatch
    SeasonTracker "1" *-- "0..100" Match : stores
```

## Run

Open the project folder in a terminal and type `make run`. You need Make and a C++11-compatible g++ compiler.

Use whole numbers of zero or higher for scores. Opponent names can have spaces. Leave out commas and double quotes. No login is required.
