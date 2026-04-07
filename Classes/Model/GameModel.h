#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include <vector>
#include "CardModel.h"

struct MoveRecord
{
    enum class Type
    {
        TableToTop, // 主牌区的牌匹配到底牌
        StockToTop  // 备用牌翻到底牌
    };

    Type type;
    CardModel *card;        // 被移动的牌
    int fromColumn;         // 来源列
    int fromRow;            // 来源行
    CardModel *prevTopCard; // 移动前的底牌
    bool flippedCard;       // 移动后是否有牌被翻开
    int flippedColumn;      // 被翻开的牌所在列
};

class GameModel
{
public:
    GameModel();
    ~GameModel();

    void initGame();

    std::vector<std::vector<CardModel *>> &getTableColumns() { return _tableColumns; }
    std::vector<CardModel *> &getStockPile() { return _stockPile; }
    CardModel *getTopCard() const { return _topCard; }
    void setTopCard(CardModel *card) { _topCard = card; }
    std::vector<MoveRecord> &getUndoStack() { return _undoStack; }

    void pushUndo(const MoveRecord &record);
    bool canUndo() const;
    MoveRecord popUndo();

    static const int TABLE_COLUMNS = 2;
    static const int CARDS_PER_COLUMN = 3;

private:
    void createDeck();
    void shuffleDeck();
    void dealCards();

    std::vector<CardModel *> _deck;
    std::vector<std::vector<CardModel *>> _tableColumns;
    std::vector<CardModel *> _stockPile;
    CardModel *_topCard;
    std::vector<MoveRecord> _undoStack;
};

#endif // __GAME_MODEL_H__
