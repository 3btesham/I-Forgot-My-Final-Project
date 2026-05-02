#include "../entity.h"

#ifndef PLANET_H
#define PLANET_H

class Planet : public Entity {
    private:
        float mOrbitRadius;
        float mOrbitSpeed;
        float mAngle;

        enum state {ORBIT, THROWN, DESTROYED};
        state mState;
        Vector2 mVelocity;

        void updateOrbit(float deltaTime, Vector2 center);
    public:
        Planet(Vector2 position, Vector2 scale, Texture2D texture, float orbitRadius, float orbitSpeed);
        ~Planet();

        void update(float deltaTime, Vector2 center);
        void render();

        bool isOrbiting() const { return mState == ORBIT; }
        bool isThrown() const { return mState == THROWN; }
        bool isDestroyed() const { return mState == DESTROYED; }
        void setDestroyed() { mState = DESTROYED; }

        void throwTowardsSun(Vector2 center);
};

#endif