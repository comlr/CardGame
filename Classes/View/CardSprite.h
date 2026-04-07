#ifndef __CARD_SPRITE_H__
#define __CARD_SPRITE_H__

#include "cocos2d.h"
#include "../Model/CardModel.h"

class CardSprite : public cocos2d::Node {
public:
    static CardSprite* create(CardModel* model);
    bool initWithModel(CardModel* model);

    CardModel* getModel() const { return _model; }
    void updateDisplay();
    void setFaceUp(bool faceUp);

    static const float CARD_WIDTH;
    static const float CARD_HEIGHT;

private:
    CardModel* _model;
    cocos2d::Sprite* _bgSprite;
    cocos2d::Sprite* _bigNumber;
    cocos2d::Sprite* _smallNumber;
    cocos2d::Sprite* _suitIcon;
    cocos2d::LayerColor* _backCover;
};

#endif // __CARD_SPRITE_H__
