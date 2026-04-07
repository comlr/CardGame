#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "../Model/GameModel.h"
#include <functional>

class GameController
{
public:
    GameController(GameModel *model);

    bool canMatch(CardModel *card) const;
    bool isTopOfColumn(CardModel *card) const;

    bool matchCard(CardModel *card);
    bool drawFromStock();
    bool undo();

    using CardMovedCallback = std::function<void(CardModel *card, int toCol, int toRow)>;
    using CardFlippedCallback = std::function<void(CardModel *card)>;
    using TopCardChangedCallback = std::function<void(CardModel *newTop, CardModel *oldTop)>;
    using StockDrawnCallback = std::function<void(CardModel *card)>;
    using UndoMatchCallback = std::function<void(CardModel *card, int toCol, int toRow, CardModel *restoredTop)>;
    using UndoStockCallback = std::function<void(CardModel *card, CardModel *restoredTop)>;
    using UndoFlipCallback = std::function<void(CardModel *card)>;

    void setOnCardMatched(CardMovedCallback cb) { _onCardMatched = cb; }
    void setOnCardFlipped(CardFlippedCallback cb) { _onCardFlipped = cb; }
    void setOnTopCardChanged(TopCardChangedCallback cb) { _onTopCardChanged = cb; }
    void setOnStockDrawn(StockDrawnCallback cb) { _onStockDrawn = cb; }
    void setOnUndoMatch(UndoMatchCallback cb) { _onUndoMatch = cb; }
    void setOnUndoStock(UndoStockCallback cb) { _onUndoStock = cb; }
    void setOnUndoFlip(UndoFlipCallback cb) { _onUndoFlip = cb; }

private:
    GameModel *_model;

    CardMovedCallback _onCardMatched;
    CardFlippedCallback _onCardFlipped;
    TopCardChangedCallback _onTopCardChanged;
    StockDrawnCallback _onStockDrawn;
    UndoMatchCallback _onUndoMatch;
    UndoStockCallback _onUndoStock;
    UndoFlipCallback _onUndoFlip;
};

#endif // __GAME_CONTROLLER_H__
