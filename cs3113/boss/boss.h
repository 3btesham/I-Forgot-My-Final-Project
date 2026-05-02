#include "../scene.h"
#include "player.h"
#include "boss_monster.h"

#ifndef BOSS_H
#define BOSS_H

class Boss : public Scene {
private:
    Player *mPlayer = nullptr;
    float gravity = 2.0f;
    
    float laughTimer;
    Texture2D boss_idle;
    Texture2D boss_laugh;
    Texture2D boss_defeat;
    BossMonster *mBossMonster = nullptr;

    Sound player_running;
    Sound player_shoot;

    void clampPlayerPositionX(Player* player, float min, float max);
    void clampPlayerPositionY(Player* player, float min, float max);

public:
    Boss();
    ~Boss();

    void initialise();
    void update(float deltaTime);
    void render();
    void shutdown();
};
#endif