#include "boss_monster.h"

BossMonster::BossMonster(Vector2 position, Vector2 scale, const char *textureFilepath, 
        TextureType textureType, Vector2 spriteSheetDimensions, std::map<Direction, 
        std::vector<int>> animationAtlas) 
    : Entity(position, scale, textureFilepath, textureType, spriteSheetDimensions, animationAtlas), health(100.0f), max_health(100.0f) {}

BossMonster::~BossMonster() {}

void BossMonster::update(float deltaTime) {
    if (!Alive) return;

    Entity::update(deltaTime);
}

void BossMonster::render() {
    if (!Alive) return;

    Entity::render();
}