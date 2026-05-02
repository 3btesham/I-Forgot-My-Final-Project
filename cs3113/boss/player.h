#include "../entity.h"

#ifndef PLAYER_H
#define PLAYER_H
class Player : public Entity {
    private:
        float health;
        float max_health;

        bool isGrounded = true;
        bool isJumping = false;
        bool isFalling;

        bool Alive = true;
    public:
        Player(Vector2 position, Vector2 scale, const char *textureFilepath, 
            TextureType textureType, Vector2 spriteSheetDimensions, 
            std::map<Direction, std::vector<int>> animationAtlas);
        ~Player();

        float getHealth() const { return health; }
        float getMaxHealth() const { return max_health; }

        bool isAlive() const { return Alive; }

        void damage(float damage) { health -= damage; }
        void setAlive(bool alive) { Alive = alive; }

        void update(float deltaTime);
        void render();
};

#endif