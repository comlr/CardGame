#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "CardSprite.h"
#include "../Model/GameModel.h"
#include "../Controller/GameController.h"
#include <map>

class GameScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene *createScene();
    virtual bool init() override;
    virtual ~GameScene();
    CREATE_FUNC(GameScene);

private:
    void createBackground();
    void createTableArea();
    void createBottomArea();
    void onTouchCard(CardSprite *cardSprite);
    void onTouchStock();
    void onTouchUndo();
    void onTopCardChanged(CardModel *newTop, CardModel *oldTop);
    void onCardFlipped(CardModel *card);
    void onUndoMatchAction(CardModel *card, int toCol, int toRow, CardModel *restoredTop);
    void onUndoStockAction(CardModel *card, CardModel *restoredTop);
    void onUndoFlipAction(CardModel *card);
    CardSprite *findCardSprite(CardModel *model);
    cocos2d::Vec2 getTableCardPosition(int col, int row);
    cocos2d::Vec2 getTopCardPosition();
    cocos2d::Vec2 getStockPosition();
    void updateStockDisplay();
    GameModel *_gameModel;
    GameController *_gameController;
    std::map<CardModel *, CardSprite *> _cardSpriteMap;
    CardSprite *_topCardSprite;
    cocos2d::Node *_tableArea;
    cocos2d::Node *_bottomArea;
    cocos2d::Node *_stockNode;
    cocos2d::Sprite *_stockBackSprite;
    cocos2d::Label *_stockCountLabel;
    bool _isAnimating;

    static const float TABLE_AREA_HEIGHT;
    static const float BOTTOM_AREA_HEIGHT;
    static const float CARD_OVERLAP_Y;
    static const float ANIM_DURATION;
};

#endif // __GAME_SCENE_H__
