#include "planet.h"

Planet::Planet(Vector2 position, Vector2 scale, Texture2D texture, float orbitRadius, float orbitSpeed) : Entity(position, scale, texture),  
               mOrbitRadius(orbitRadius), mOrbitSpeed(orbitSpeed), mAngle(0.0f) {

    Vector2 newPosition = {
        position.x + orbitRadius * cos(mAngle),
        position.y + orbitRadius * sin(mAngle)
    };

    setPosition(newPosition);
    mState = ORBIT;
}

Planet::~Planet() {}

void Planet::update(float deltaTime, Vector2 center) {
    switch (mState) {
        case ORBIT:
            updateOrbit(deltaTime, center);
            break;
        case THROWN:
            setPosition({ getPosition().x + mVelocity.x * deltaTime, getPosition().y + mVelocity.y * deltaTime });
            Entity::update(deltaTime);
            break;
        case DESTROYED:
            break;
    }
}

void Planet::updateOrbit(float deltaTime, Vector2 center) {
    mAngle += mOrbitSpeed * deltaTime;
    Vector2 newPosition = {
        center.x + mOrbitRadius * cos(mAngle),
        center.y + mOrbitRadius * sin(mAngle)
    };
    setPosition(newPosition);
    Entity::update(deltaTime);
}

void Planet::render() {
    if (mState != DESTROYED) {
        Entity::render();
    }
}

void Planet::throwTowardsSun(Vector2 center) {
    Vector2 planetPos = getPosition();
    Vector2 direction = {
        center.x - planetPos.x,
        center.y - planetPos.y 
    };
    
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0) {
        direction.x /= length;
        direction.y /= length;
    }
    
    float speed = 300.0f;
    mVelocity = { direction.x * speed, direction.y * speed };
    mState = THROWN;
}

