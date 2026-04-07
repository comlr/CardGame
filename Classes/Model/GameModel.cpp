#include "GameModel.h"
#include <algorithm>
#include <ctime>
#include <cstdlib>

GameModel::GameModel()
    : _topCard(nullptr)
{
}

GameModel::~GameModel()
{
    for (auto card : _deck)
    {
        delete card;
    }
    _deck.clear();
}

void GameModel::initGame()
{
    _tableColumns.clear();
    _stockPile.clear();
    _undoStack.clear();
    _topCard = nullptr;

    createDeck();
    shuffleDeck();
    dealCards();
}

void GameModel::createDeck()
{
    for (auto card : _deck)
    {
        delete card;
    }
    _deck.clear();

    for (int s = 0; s < 4; s++)
    {
        for (int r = 1; r <= 13; r++)
        {
            auto card = new CardModel(static_cast<Suit>(s), static_cast<Rank>(r));
            _deck.push_back(card);
        }
    }
}

void GameModel::shuffleDeck()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    for (int i = static_cast<int>(_deck.size()) - 1; i > 0; i--)
    {
        int j = std::rand() % (i + 1);
        std::swap(_deck[i], _deck[j]);
    }
}

void GameModel::dealCards()
{
    int cardIndex = 0;

    _tableColumns.resize(TABLE_COLUMNS);
    for (int col = 0; col < TABLE_COLUMNS; col++)
    {
        for (int row = 0; row < CARDS_PER_COLUMN; row++)
        {
            CardModel *card = _deck[cardIndex++];
            card->setColumn(col);
            card->setRow(row);

            if (row == CARDS_PER_COLUMN - 1)
            {
                card->setFaceUp(true);
            }
            _tableColumns[col].push_back(card);
        }
    }
    _topCard = _deck[cardIndex++];
    _topCard->setFaceUp(true);
    _topCard->setColumn(-1);
    _topCard->setRow(-1);

    for (int i = cardIndex; i < static_cast<int>(_deck.size()); i++)
    {
        _stockPile.push_back(_deck[i]);
    }
}

void GameModel::pushUndo(const MoveRecord &record)
{
    _undoStack.push_back(record);
}

bool GameModel::canUndo() const
{
    return !_undoStack.empty();
}

MoveRecord GameModel::popUndo()
{
    MoveRecord record = _undoStack.back();
    _undoStack.pop_back();
    return record;
}
