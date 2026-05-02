#include "Sun.h"

Sun::Sun(Vector2 position, Vector2 scale, Texture2D texture) : Entity(position, scale, texture), mMaxHealth(1000.0f), mCurrentHealth(1000.0f), mIsAlive(true) {}
Sun::~Sun() {}

void Sun::takeDamage(float damage) {
    if (!mIsAlive) return;

    mCurrentHealth -= damage;
    if (mCurrentHealth <= 0.0f) {
        mCurrentHealth = 0.0f;
        Exploding = true;
    }
}

void Sun::render() {
    if (mIsAlive) {
        Entity::render();
        draw_health_bar();
    }
}

void Sun::draw_health_bar() {
    if (!mIsAlive) return;

    if (mCurrentHealth >= mMaxHealth) return;

    float barWidth = 100.0f;
    float barHeight = 10.0f;
    float healthRatio = mCurrentHealth / mMaxHealth;

    Vector2 barPosition = { getPosition().x - barWidth / 2, getPosition().y + getScale().y / 2 - 10 };

    DrawRectangle(barPosition.x, barPosition.y, barWidth, barHeight, GRAY);
    DrawRectangle(barPosition.x, barPosition.y, barWidth * healthRatio, barHeight, RED);
}
