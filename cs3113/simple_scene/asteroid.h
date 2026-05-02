#include "../entity.h"

#ifndef ASTEROID_H
#define ASTEROID_H

class Asteroid : public Entity {
    private:
        float mOrbitRadius;
        float mOrbitSpeed;
        float mAngle;

        enum state {ORBIT, THROWN, EXPLODING, DESTROYED};
        state mState;
        Vector2 mVelocity;

        int mFrame = 0;


        void updateOrbit(float deltaTime, Vector2 center);
    public:
        Asteroid(Vector2 position, Vector2 scale, Texture2D texture, float orbitRadius, float orbitSpeed, float initAngle);
        ~Asteroid();

        void update(float deltaTime, Vector2 center);
        void render();

        bool isOrbiting() const { return mState == ORBIT; }
        bool isThrown() const { return mState == THROWN; }
        bool isDestroyed() const { return mState == DESTROYED; }
        void setDestroyed() { mState = DESTROYED; }

        bool isPointInside(Vector2 mouse) const;
        void throwTowardsSun(Vector2 center);
};

#endif