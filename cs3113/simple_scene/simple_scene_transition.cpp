#include "simple_scene_transition.h"

SimpleSceneTransition::SimpleSceneTransition() : Scene({0.0f, 0.0f}, "#ffffff") {}

SimpleSceneTransition::~SimpleSceneTransition() {}

void SimpleSceneTransition::initialise() {
    mGameState.nextSceneID = 3;

    PlaySound(solar_system_destroyed);

    mGameState.background = new Entity(
        { 900.0f, 600.0f },
        { 1800.0f, 1200.0f },
        "assets/simple_scene/SKY.png"
    );

    mEffects = new Effects({ 900.0f, 600.0f }, (float) 1800 * 1.5f, (float) 1200 * 1.5f);
    mEffects->setEffectSpeed(0.2f);
    mEffects->start(FADEIN);
}

void SimpleSceneTransition::update(float deltaTime) {
    if (!IsSoundPlaying(solar_system_destroyed)) {
        mGameState.nextSceneID = 4;
    }

    mEffects->update(1.0f/60.0f, &ORIGIN);
}

void SimpleSceneTransition::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.background->render();
    mEffects->render();
}

void SimpleSceneTransition::shutdown() {
    delete mGameState.background;
    mGameState.background = nullptr;
}