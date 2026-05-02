#include "../entity.h"

#ifndef BOSS_MONSTER_H
#define BOSS_MONSTER_H
class BossMonster : public Entity {
    private:
        float health;
        float max_health;

        bool Alive = true;
        bool Laughing = true;
    public:
        BossMonster(Vector2 position, Vector2 scale, const char *textureFilepath, 
            TextureType textureType, Vector2 spriteSheetDimensions, 
            std::map<Direction, std::vector<int>> animationAtlas);
        ~BossMonster();

        float getHealth() const { return health; }
        float getMaxHealth() const { return max_health; }

        bool isAlive() const { return Alive; }
        bool isLaughing() const {return Alive;}

        void damage(float damage) { health -= damage; }
        void setAlive(bool alive) { Alive = alive; }
        void setLaughing(bool laughing) { Laughing = laughing; }

        void update(float deltaTime);
        void render();
};

#endif