#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include <string>

enum class Suit {
    Club = 0,
    Diamond,
    Heart,
    Spade
};

enum class Rank {
    Ace = 1,
    Two = 2,
    Three = 3,
    Four = 4,
    Five = 5,
    Six = 6,
    Seven = 7,
    Eight = 8,
    Nine = 9,
    Ten = 10,
    Jack = 11,
    Queen = 12,
    King = 13
};

class CardModel {
public:
    CardModel(Suit suit, Rank rank);

    Suit getSuit() const { return _suit; }
    Rank getRank() const { return _rank; }
    int getRankValue() const { return static_cast<int>(_rank); }
    bool isFaceUp() const { return _faceUp; }
    void setFaceUp(bool faceUp) { _faceUp = faceUp; }

    int getColumn() const { return _column; }
    void setColumn(int col) { _column = col; }
    int getRow() const { return _row; }
    void setRow(int row) { _row = row; }

    bool isRed() const;
    std::string getSuitImagePath() const;
    std::string getBigNumberImagePath() const;
    std::string getSmallNumberImagePath() const;
    std::string getRankString() const;

private:
    Suit _suit;
    Rank _rank;
    bool _faceUp;
    int _column;
    int _row;
};

#endif // __CARD_MODEL_H__
