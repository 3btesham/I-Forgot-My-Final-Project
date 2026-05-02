#include "player.h"
#include <iostream>

Player::Player(Vector2 position, Vector2 scale, const char *textureFilepath, 
        TextureType textureType, Vector2 spriteSheetDimensions, std::map<Direction, 
        std::vector<int>> animationAtlas) 
    : Entity(position, scale, textureFilepath, textureType, spriteSheetDimensions, animationAtlas), health(100.0f), max_health(100.0f) {}

Player::~Player() {}

void Player::update(float deltaTime) {
    if (!Alive) return;

    Entity::update(deltaTime);
}

void Player::render() {
    if (!Alive) return;

    Entity::render();
}