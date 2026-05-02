#include "falling_asteroid.h"

FallingAsteroid::FallingAsteroid(Vector2 position, Vector2 scale, Texture2D texture) : Entity(position, scale, texture), mState(STATIONARY) {}

FallingAsteroid::~FallingAsteroid() {}

void FallingAsteroid::render() {
    if (mState != DESTROYED) {
        Entity::render();
    }
}

void FallingAsteroid::update(float deltaTime) {
    switch (mState) {
        case STATIONARY:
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

void FallingAsteroid::throwTowardsRocket(Vector2 center) {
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
    
    float speed = 1000.0f;
    mVelocity = {direction.x * speed, direction.y * speed};
    mState = THROWN;
}