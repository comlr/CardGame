#include "CardModel.h"

CardModel::CardModel(Suit suit, Rank rank)
    : _suit(suit)
    , _rank(rank)
    , _faceUp(false)
    , _column(-1)
    , _row(-1)
{
}

bool CardModel::isRed() const {
    return _suit == Suit::Diamond || _suit == Suit::Heart;
}

std::string CardModel::getSuitImagePath() const {
    switch (_suit) {
        case Suit::Club:    return "suits/club.png";
        case Suit::Diamond: return "suits/diamond.png";
        case Suit::Heart:   return "suits/heart.png";
        case Suit::Spade:   return "suits/spade.png";
    }
    return "";
}

std::string CardModel::getRankString() const {
    switch (_rank) {
        case Rank::Ace:   return "A";
        case Rank::Two:   return "2";
        case Rank::Three: return "3";
        case Rank::Four:  return "4";
        case Rank::Five:  return "5";
        case Rank::Six:   return "6";
        case Rank::Seven: return "7";
        case Rank::Eight: return "8";
        case Rank::Nine:  return "9";
        case Rank::Ten:   return "10";
        case Rank::Jack:  return "J";
        case Rank::Queen: return "Q";
        case Rank::King:  return "K";
    }
    return "";
}

std::string CardModel::getBigNumberImagePath() const {
    std::string color = isRed() ? "red" : "black";
    return "number/big_" + color + "_" + getRankString() + ".png";
}

std::string CardModel::getSmallNumberImagePath() const {
    std::string color = isRed() ? "red" : "black";
    return "number/small_" + color + "_" + getRankString() + ".png";
}
