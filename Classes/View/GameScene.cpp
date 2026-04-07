#include "GameScene.h"

USING_NS_CC;

const float GameScene::TABLE_AREA_HEIGHT = 1500.0f;
const float GameScene::BOTTOM_AREA_HEIGHT = 580.0f;
const float GameScene::CARD_OVERLAP_Y = 80.0f;
const float GameScene::ANIM_DURATION = 0.3f;

GameScene::~GameScene()
{
    delete _gameController;
    delete _gameModel;
}

Scene *GameScene::createScene()
{
    return GameScene::create();
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    _isAnimating = false;
    _topCardSprite = nullptr;
    _stockNode = nullptr;
    _stockBackSprite = nullptr;
    _stockCountLabel = nullptr;

    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("icon.plist");

    _gameModel = new GameModel();
    _gameModel->initGame();
    _gameController = new GameController(_gameModel);
    _gameController->setOnTopCardChanged(
        [this](CardModel *newTop, CardModel *oldTop)
        {
            this->onTopCardChanged(newTop, oldTop);
        });
    _gameController->setOnCardFlipped(
        [this](CardModel *card)
        {
            this->onCardFlipped(card);
        });
    _gameController->setOnUndoMatch(
        [this](CardModel *card, int toCol, int toRow, CardModel *restoredTop)
        {
            this->onUndoMatchAction(card, toCol, toRow, restoredTop);
        });
    _gameController->setOnUndoStock(
        [this](CardModel *card, CardModel *restoredTop)
        {
            this->onUndoStockAction(card, restoredTop);
        });
    _gameController->setOnUndoFlip(
        [this](CardModel *card)
        {
            this->onUndoFlipAction(card);
        });

    createBackground();
    createTableArea();
    createBottomArea();

    return true;
}

void GameScene::createBackground()
{
    auto visibleSize = Director::getInstance()->getVisibleSize();

    auto tableBg = LayerColor::create(Color4B(160, 120, 80, 255), 1080, TABLE_AREA_HEIGHT);
    tableBg->setPosition(Vec2(0, BOTTOM_AREA_HEIGHT));
    addChild(tableBg, 0);

    auto bottomBg = LayerColor::create(Color4B(140, 60, 140, 255), 1080, BOTTOM_AREA_HEIGHT);
    bottomBg->setPosition(Vec2(0, 0));
    addChild(bottomBg, 0);
}

void GameScene::createTableArea()
{
    _tableArea = Node::create();
    _tableArea->setPosition(Vec2(0, BOTTOM_AREA_HEIGHT));
    addChild(_tableArea, 1);

    auto &columns = _gameModel->getTableColumns();
    for (int col = 0; col < static_cast<int>(columns.size()); col++)
    {
        for (int row = 0; row < static_cast<int>(columns[col].size()); row++)
        {
            CardModel *model = columns[col][row];
            CardSprite *sprite = CardSprite::create(model);
            Vec2 pos = getTableCardPosition(col, row);
            sprite->setPosition(pos);
            _tableArea->addChild(sprite, row);

            _cardSpriteMap[model] = sprite;

            auto listener = EventListenerTouchOneByOne::create();
            listener->setSwallowTouches(true);
            listener->onTouchBegan = [this, sprite](Touch *touch, Event *event) -> bool
            {
                if (_isAnimating)
                    return false;
                if (!sprite->getModel()->isFaceUp())
                    return false;

                Vec2 locationInNode = sprite->convertToNodeSpace(touch->getLocation());
                Size s = sprite->getContentSize();
                Rect rect(0, 0, s.width, s.height);
                if (rect.containsPoint(locationInNode))
                {
                    this->onTouchCard(sprite);
                    return true;
                }
                return false;
            };
            _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, sprite);
        }
    }
}

void GameScene::createBottomArea()
{
    _bottomArea = Node::create();
    _bottomArea->setPosition(Vec2(0, 0));
    addChild(_bottomArea, 1);

    _stockNode = Node::create();
    _stockNode->setPosition(getStockPosition());
    _bottomArea->addChild(_stockNode, 1);

    for (int i = 0; i < 3; i++)
    {
        auto cardBack = Sprite::createWithSpriteFrameName("card_general.png");
        if (cardBack)
        {
            auto backOverlay = LayerColor::create(Color4B(70, 130, 180, 240),
                                                  CardSprite::CARD_WIDTH - 6, CardSprite::CARD_HEIGHT - 6);
            backOverlay->setPosition(Vec2(3 - CardSprite::CARD_WIDTH / 2, 3 - CardSprite::CARD_HEIGHT / 2));
            cardBack->addChild(backOverlay);
            cardBack->setPosition(Vec2(-i * 3, i * 2));
            _stockNode->addChild(cardBack, i);
        }
    }

    _stockBackSprite = Sprite::createWithSpriteFrameName("card_general.png");
    if (_stockBackSprite)
    {
        auto backOverlay = LayerColor::create(Color4B(70, 130, 180, 240),
                                              CardSprite::CARD_WIDTH - 6, CardSprite::CARD_HEIGHT - 6);
        backOverlay->setPosition(Vec2(3 - CardSprite::CARD_WIDTH / 2, 3 - CardSprite::CARD_HEIGHT / 2));
        _stockBackSprite->addChild(backOverlay);
        _stockBackSprite->setPosition(Vec2(0, 0));
        _stockNode->addChild(_stockBackSprite, 10);

        int stockCount = static_cast<int>(_gameModel->getStockPile().size());
        _stockCountLabel = Label::createWithSystemFont(std::to_string(stockCount), "Arial", 30);
        _stockCountLabel->setPosition(Vec2(getStockPosition().x, getStockPosition().y - CardSprite::CARD_HEIGHT / 2 - 25));
        _stockCountLabel->setTextColor(Color4B::WHITE);
        _bottomArea->addChild(_stockCountLabel, 2);

        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);
        listener->onTouchBegan = [this](Touch *touch, Event *event) -> bool
        {
            if (_isAnimating)
                return false;
            Vec2 locationInNode = _stockBackSprite->convertToNodeSpace(touch->getLocation());
            Size s = _stockBackSprite->getContentSize();
            Rect rect(0, 0, s.width, s.height);
            if (rect.containsPoint(locationInNode))
            {
                this->onTouchStock();
                return true;
            }
            return false;
        };
        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, _stockBackSprite);
    }

    CardModel *topModel = _gameModel->getTopCard();
    if (topModel)
    {
        _topCardSprite = CardSprite::create(topModel);
        _topCardSprite->setPosition(getTopCardPosition());
        _bottomArea->addChild(_topCardSprite, 2);
        _cardSpriteMap[topModel] = _topCardSprite;
    }

    auto undoLabel = Label::createWithSystemFont("回退", "SimHei", 48);
    undoLabel->setTextColor(Color4B::WHITE);
    auto undoItem = MenuItemLabel::create(undoLabel, [this](Ref *sender)
                                          {
        if (!_isAnimating) {
            this->onTouchUndo();
        } });
    undoItem->setPosition(Vec2(900, BOTTOM_AREA_HEIGHT / 2));
    auto menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    _bottomArea->addChild(menu, 2);
}

Vec2 GameScene::getTableCardPosition(int col, int row)
{
    float startX = 270.0f;
    float gapX = 540.0f;
    float startY = TABLE_AREA_HEIGHT - 200.0f;

    float x = startX + col * gapX;
    float y = startY - row * CARD_OVERLAP_Y;
    return Vec2(x, y);
}

Vec2 GameScene::getTopCardPosition()
{
    return Vec2(400, BOTTOM_AREA_HEIGHT / 2);
}

Vec2 GameScene::getStockPosition()
{
    return Vec2(180, BOTTOM_AREA_HEIGHT / 2);
}

void GameScene::onTouchCard(CardSprite *cardSprite)
{
    CardModel *card = cardSprite->getModel();
    if (_gameController->canMatch(card) && _gameController->isTopOfColumn(card))
    {
        _isAnimating = true;

        cardSprite->setLocalZOrder(100);

        Vec2 targetWorld = _bottomArea->convertToWorldSpace(getTopCardPosition());
        Vec2 targetLocal = cardSprite->getParent()->convertToNodeSpace(targetWorld);

        auto moveTo = MoveTo::create(ANIM_DURATION, targetLocal);
        auto callback = CallFunc::create([this, card]()
                                         {
            _gameController->matchCard(card);
            _isAnimating = false; });
        cardSprite->runAction(Sequence::create(moveTo, callback, nullptr));
    }
}

void GameScene::onTouchStock()
{
    auto &stock = _gameModel->getStockPile();
    if (stock.empty())
        return;

    _isAnimating = true;

    CardModel *card = stock.back();

    CardModel *prevTop = _gameModel->getTopCard();
    _gameController->drawFromStock();
    updateStockDisplay();
    if (_topCardSprite)
    {
        _topCardSprite->setVisible(false);
    }

    CardSprite *animSprite = CardSprite::create(card);
    animSprite->setPosition(getStockPosition());
    _bottomArea->addChild(animSprite, 3);

    Vec2 targetPos = getTopCardPosition();
    auto moveTo = MoveTo::create(ANIM_DURATION, targetPos);
    auto callback = CallFunc::create([this, animSprite]()
                                     {
        animSprite->removeFromParent();
        if (_topCardSprite) {
            _topCardSprite->setVisible(true);
        }
        _isAnimating = false; });
    animSprite->runAction(Sequence::create(moveTo, callback, nullptr));
}

void GameScene::onTouchUndo()
{
    _gameController->undo();
}

void GameScene::onTopCardChanged(CardModel *newTop, CardModel *oldTop)
{
    auto it = _cardSpriteMap.find(newTop);
    if (it != _cardSpriteMap.end())
    {
        CardSprite *oldSprite = it->second;
        oldSprite->removeFromParent();
        _cardSpriteMap.erase(it);
    }

    if (_topCardSprite)
    {
        _cardSpriteMap.erase(oldTop);
        _topCardSprite->removeFromParent();
    }

    _topCardSprite = CardSprite::create(newTop);
    _topCardSprite->setPosition(getTopCardPosition());
    _bottomArea->addChild(_topCardSprite, 2);
    _cardSpriteMap[newTop] = _topCardSprite;
}

void GameScene::onCardFlipped(CardModel *card)
{
    auto sprite = findCardSprite(card);
    if (sprite)
    {
        sprite->updateDisplay();
    }
}

void GameScene::onUndoMatchAction(CardModel *card, int toCol, int toRow, CardModel *restoredTop)
{
    _isAnimating = true;

    if (_topCardSprite)
    {
        _topCardSprite->removeFromParent();
        _cardSpriteMap.erase(_gameModel->getTopCard());
    }

    _topCardSprite = CardSprite::create(restoredTop);
    _topCardSprite->setPosition(getTopCardPosition());
    _bottomArea->addChild(_topCardSprite, 2);
    _cardSpriteMap[restoredTop] = _topCardSprite;

    CardSprite *cardSprite = CardSprite::create(card);

    Vec2 startWorld = _bottomArea->convertToWorldSpace(getTopCardPosition());
    Vec2 startLocal = _tableArea->convertToNodeSpace(startWorld);
    cardSprite->setPosition(startLocal);
    _tableArea->addChild(cardSprite, 100);
    _cardSpriteMap[card] = cardSprite;

    Vec2 targetPos = getTableCardPosition(toCol, toRow);
    auto moveTo = MoveTo::create(ANIM_DURATION, targetPos);
    auto callback = CallFunc::create([this, cardSprite, toRow]()
                                     {
         cardSprite->setLocalZOrder(toRow);
        _isAnimating = false; });
    cardSprite->runAction(Sequence::create(moveTo, callback, nullptr));

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this, cardSprite](Touch *touch, Event *event) -> bool
    {
        if (_isAnimating)
            return false;
        if (!cardSprite->getModel()->isFaceUp())
            return false;
        Vec2 locationInNode = cardSprite->convertToNodeSpace(touch->getLocation());
        Size s = cardSprite->getContentSize();
        Rect rect(0, 0, s.width, s.height);
        if (rect.containsPoint(locationInNode))
        {
            this->onTouchCard(cardSprite);
            return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, cardSprite);
}

void GameScene::onUndoStockAction(CardModel *card, CardModel *restoredTop)
{
    _isAnimating = true;

    if (_topCardSprite)
    {
        _topCardSprite->removeFromParent();
    }
    auto it = _cardSpriteMap.find(card);
    if (it != _cardSpriteMap.end())
    {
        _cardSpriteMap.erase(it);
    }

    CardSprite *animSprite = CardSprite::create(card);
    animSprite->setPosition(getTopCardPosition());
    _bottomArea->addChild(animSprite, 3);

    _topCardSprite = CardSprite::create(restoredTop);
    _topCardSprite->setPosition(getTopCardPosition());
    _topCardSprite->setVisible(false);
    _bottomArea->addChild(_topCardSprite, 2);
    _cardSpriteMap[restoredTop] = _topCardSprite;

    Vec2 targetPos = getStockPosition();
    auto moveTo = MoveTo::create(ANIM_DURATION, targetPos);
    auto callback = CallFunc::create([this, animSprite]()
                                     {
        animSprite->removeFromParent();
        if (_topCardSprite) {
            _topCardSprite->setVisible(true);
        }
        updateStockDisplay();
        _isAnimating = false; });
    animSprite->runAction(Sequence::create(moveTo, callback, nullptr));
}

void GameScene::onUndoFlipAction(CardModel *card)
{
    auto sprite = findCardSprite(card);
    if (sprite)
    {
        sprite->updateDisplay();
    }
}

CardSprite *GameScene::findCardSprite(CardModel *model)
{
    auto it = _cardSpriteMap.find(model);
    if (it != _cardSpriteMap.end())
    {
        return it->second;
    }
    return nullptr;
}

void GameScene::updateStockDisplay()
{
    int count = static_cast<int>(_gameModel->getStockPile().size());
    if (_stockCountLabel)
    {
        _stockCountLabel->setString(std::to_string(count));
    }
    if (_stockNode)
    {
        _stockNode->setVisible(count > 0);
    }
}
