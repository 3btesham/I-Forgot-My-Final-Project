#include "../entity.h"

#ifndef SUN_H
#define SUN_H

class Sun : public Entity {
    private:
        float mMaxHealth;
        float mCurrentHealth;
        bool mIsAlive;
        bool Exploding=false;
    public:
        Sun(Vector2 position, Vector2 scale, Texture2D texture);
        ~Sun();

        void takeDamage(float damage);
        float getHealth() const { return (mCurrentHealth); }
        float getMaxHealth() const { return (mMaxHealth); }
        bool isAlive() const { return mIsAlive; }
        bool isExploding() const { return Exploding; }
        void setAlive(bool alive) { mIsAlive = alive; }

        void render();
        void draw_health_bar();
};

#endif
