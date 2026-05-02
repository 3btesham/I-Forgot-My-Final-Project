#include "final_scene.h"

FinalScene::FinalScene() : Scene({0.0f, 0.0f}, "#ffffff") {}

FinalScene::~FinalScene() {}

void FinalScene::initialise() {
    mGameState.nextSceneID = 8;

    final_audio = LoadSound("assets/final_scenes/final_audio.mp3");
    PlaySound(final_audio);

    mGameState.background = new Entity(
        { 900.0f, 600.0f },
        { 1800.0f, 1200.0f },
        "assets/simple_scene/SKY.png"
    );

    mEffects = new Effects({ 900.0f, 600.0f }, (float) 1800 * 1.5f, (float) 1200 * 1.5f);
    mEffects->setEffectSpeed(0.2f);
    mEffects->start(FADEIN);
}

void FinalScene::update(float deltaTime) {
    if (IsKeyPressed(KEY_SPACE)) {
        mGameState.nextSceneID = 9;
    }

    mEffects->update(1.0f/60.0f, &ORIGIN);
}

void FinalScene::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.background->render();
    mEffects->render();
}

void FinalScene::shutdown() {
    delete mGameState.background;
    mGameState.background = nullptr;
}