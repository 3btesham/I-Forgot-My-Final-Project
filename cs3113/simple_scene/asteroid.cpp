#include "asteroid.h"
#include <iostream>

Asteroid::Asteroid(Vector2 position, Vector2 scale, Texture2D texture, float orbitRadius, float orbitSpeed, float initAngle)
    : Entity(position, scale, texture), mOrbitRadius(orbitRadius), mOrbitSpeed(orbitSpeed), mAngle(initAngle) {
        Vector2 newPosition = {
            position.x + orbitRadius * cos(initAngle),
            position.y + orbitRadius * sin(initAngle)
        };
        setPosition(newPosition);
        mState = ORBIT;
    }

Asteroid::~Asteroid() {}


void Asteroid::render() {
    if (mState != DESTROYED) {
        Entity::render();
    }
}

void Asteroid::update(float deltaTime, Vector2 center) {
    switch (mState) {
        case ORBIT:
            updateOrbit(deltaTime, center);
            Entity::update(deltaTime);
            break;
        case THROWN:
            setPosition({ getPosition().x + mVelocity.x * deltaTime, getPosition().y + mVelocity.y * deltaTime });
            Entity::update(deltaTime);
            break;
        case DESTROYED:
            break;
    }
}

void Asteroid::updateOrbit(float deltaTime, Vector2 center) {
    mAngle += mOrbitSpeed * deltaTime;
    Vector2 newPosition = {
        center.x + mOrbitRadius * cos(mAngle),
        center.y + mOrbitRadius * sin(mAngle)
    };
    setPosition(newPosition);
    Entity::update(deltaTime);
}

void Asteroid::throwTowardsSun(Vector2 center) {
    Vector2 asteroidPos = getPosition();
    Vector2 direction = {
        center.x - asteroidPos.x,
        center.y - asteroidPos.y 
    };
    
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0) {
        direction.x /= length;
        direction.y /= length;
    }
    
    float speed = 300.0f;
    mVelocity = {direction.x * speed, direction.y * speed};
    mState = THROWN;
}

bool Asteroid::isPointInside(Vector2 mouse) const {
    Vector2 asteroid_pos = getPosition();
    float radius = getColliderDimensions().x / 2.0f;

    float dx = mouse.x - asteroid_pos.x;
    float dy = mouse.y - asteroid_pos.y;
    float distance = sqrt(dx * dx + dy * dy);

    return distance <= radius;
}
