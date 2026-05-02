#include "../entity.h"

#ifndef FALLING_ASTEROID_H
#define FALLING_ASTEROID_H

class FallingAsteroid : public Entity {
    private:
        enum state {STATIONARY, THROWN, EXPLODING, DESTROYED};
        state mState;
        Vector2 mVelocity;

    public:
        FallingAsteroid(Vector2 position, Vector2 scale, Texture2D texture);
        ~FallingAsteroid();

        void update(float deltaTime);
        void render();

        bool isStationary() const { return mState == STATIONARY; }
        void setStationary() { mState = STATIONARY; }
        bool isThrown() const { return mState == THROWN; }
        bool isDestroyed() const { return mState == DESTROYED; }
        void setDestroyed() { mState = DESTROYED; }

        void throwTowardsRocket(Vector2 center);
};

#endif