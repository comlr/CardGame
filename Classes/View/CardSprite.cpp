#include "CardSprite.h"

USING_NS_CC;

const float CardSprite::CARD_WIDTH = 182.0f;
const float CardSprite::CARD_HEIGHT = 282.0f;

CardSprite *CardSprite::create(CardModel *model)
{
    auto sprite = new (std::nothrow) CardSprite();
    if (sprite && sprite->initWithModel(model))
    {
        sprite->autorelease();
        return sprite;
    }
    CC_SAFE_DELETE(sprite);
    return nullptr;
}

bool CardSprite::initWithModel(CardModel *model)
{
    if (!Node::init())
    {
        return false;
    }

    _model = model;
    setContentSize(Size(CARD_WIDTH, CARD_HEIGHT));
    setAnchorPoint(Vec2(0.5f, 0.5f));

    _bgSprite = Sprite::createWithSpriteFrameName("card_general.png");
    if (_bgSprite)
    {
        _bgSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
        _bgSprite->setPosition(Vec2(CARD_WIDTH / 2, CARD_HEIGHT / 2));
        addChild(_bgSprite, 0);
    }

    _smallNumber = Sprite::createWithSpriteFrameName(model->getSmallNumberImagePath());
    if (_smallNumber)
    {
        _smallNumber->setAnchorPoint(Vec2(0, 1));
        _smallNumber->setPosition(Vec2(8, CARD_HEIGHT - 8));
        addChild(_smallNumber, 1);
    }

    _suitIcon = Sprite::createWithSpriteFrameName(model->getSuitImagePath());
    if (_suitIcon)
    {
        _suitIcon->setAnchorPoint(Vec2(0, 1));
        float suitY = CARD_HEIGHT - 8 - 46 - 2; // below small number
        _suitIcon->setPosition(Vec2(10, suitY));
        _suitIcon->setScale(0.7f);
        addChild(_suitIcon, 1);
    }

    _bigNumber = Sprite::createWithSpriteFrameName(model->getBigNumberImagePath());
    if (_bigNumber)
    {
        _bigNumber->setAnchorPoint(Vec2(0.5f, 0.5f));
        _bigNumber->setPosition(Vec2(CARD_WIDTH / 2 + 10, CARD_HEIGHT / 2 - 10));
        addChild(_bigNumber, 1);
    }

    _backCover = LayerColor::create(Color4B(70, 130, 180, 240), CARD_WIDTH - 6, CARD_HEIGHT - 6);
    if (_backCover)
    {
        _backCover->setPosition(Vec2(3, 3));
        addChild(_backCover, 2);
    }

    updateDisplay();
    return true;
}

void CardSprite::updateDisplay()
{
    bool faceUp = _model->isFaceUp();
    if (_smallNumber)
        _smallNumber->setVisible(faceUp);
    if (_suitIcon)
        _suitIcon->setVisible(faceUp);
    if (_bigNumber)
        _bigNumber->setVisible(faceUp);
    if (_backCover)
        _backCover->setVisible(!faceUp);
}

void CardSprite::setFaceUp(bool faceUp)
{
    _model->setFaceUp(faceUp);
    updateDisplay();
}
