#include "GameController.h"
#include <cmath>

GameController::GameController(GameModel *model)
    : _model(model)
{
}

bool GameController::canMatch(CardModel *card) const
{
    if (!card || !_model->getTopCard())
        return false;
    if (!card->isFaceUp())
        return false;

    int diff = std::abs(card->getRankValue() - _model->getTopCard()->getRankValue());
    return diff == 1;
}

bool GameController::isTopOfColumn(CardModel *card) const
{
    if (card->getColumn() < 0)
        return false;

    auto &columns = _model->getTableColumns();
    int col = card->getColumn();
    if (col >= static_cast<int>(columns.size()))
        return false;
    if (columns[col].empty())
        return false;

    return columns[col].back() == card;
}

bool GameController::matchCard(CardModel *card)
{
    if (!canMatch(card))
        return false;
    if (!isTopOfColumn(card))
        return false;

    int fromCol = card->getColumn();
    int fromRow = card->getRow();
    CardModel *prevTop = _model->getTopCard();

    auto &column = _model->getTableColumns()[fromCol];
    column.pop_back();

    card->setColumn(-1);
    card->setRow(-1);
    _model->setTopCard(card);

    MoveRecord record;
    record.type = MoveRecord::Type::TableToTop;
    record.card = card;
    record.fromColumn = fromCol;
    record.fromRow = fromRow;
    record.prevTopCard = prevTop;
    record.flippedCard = false;
    record.flippedColumn = -1;

    if (!column.empty())
    {
        CardModel *newColumnTop = column.back();
        if (!newColumnTop->isFaceUp())
        {
            newColumnTop->setFaceUp(true);
            record.flippedCard = true;
            record.flippedColumn = fromCol;
            if (_onCardFlipped)
                _onCardFlipped(newColumnTop);
        }
    }

    _model->pushUndo(record);

    if (_onTopCardChanged)
        _onTopCardChanged(card, prevTop);
    return true;
}

bool GameController::drawFromStock()
{
    auto &stock = _model->getStockPile();
    if (stock.empty())
        return false;

    CardModel *card = stock.back();
    stock.pop_back();
    card->setFaceUp(true);

    CardModel *prevTop = _model->getTopCard();
    _model->setTopCard(card);

    MoveRecord record;
    record.type = MoveRecord::Type::StockToTop;
    record.card = card;
    record.fromColumn = -1;
    record.fromRow = -1;
    record.prevTopCard = prevTop;
    record.flippedCard = false;
    record.flippedColumn = -1;

    _model->pushUndo(record);

    if (_onStockDrawn)
        _onStockDrawn(card);
    if (_onTopCardChanged)
        _onTopCardChanged(card, prevTop);
    return true;
}

bool GameController::undo()
{
    if (!_model->canUndo())
        return false;

    MoveRecord record = _model->popUndo();

    if (record.type == MoveRecord::Type::TableToTop)
    {

        CardModel *card = record.card;

        if (record.flippedCard && record.flippedColumn >= 0)
        {
            auto &col = _model->getTableColumns()[record.flippedColumn];
            if (!col.empty())
            {
                col.back()->setFaceUp(false);
                if (_onUndoFlip)
                    _onUndoFlip(col.back());
            }
        }

        card->setColumn(record.fromColumn);
        card->setRow(record.fromRow);
        card->setFaceUp(true);
        _model->getTableColumns()[record.fromColumn].push_back(card);

        _model->setTopCard(record.prevTopCard);

        if (_onUndoMatch)
            _onUndoMatch(card, record.fromColumn, record.fromRow, record.prevTopCard);
    }
    else if (record.type == MoveRecord::Type::StockToTop)
    {

        CardModel *card = record.card;
        card->setFaceUp(false);
        _model->getStockPile().push_back(card);

        _model->setTopCard(record.prevTopCard);

        if (_onUndoStock)
            _onUndoStock(card, record.prevTopCard);
    }

    return true;
}
