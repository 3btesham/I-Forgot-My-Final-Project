#include "pong_transition.h"

PongTransition::PongTransition() : Scene({0.0f, 0.0f}, "#ffffff") {}
PongTransition::~PongTransition() {}

void PongTransition::displayScore() {
    float barWidth = 300.0f;
    float barHeight = 30.0f;

    Vector2 score_a_position = { 380.0f, 100.0f };
    Vector2 score_b_position = { 1280.0f, 100.0f };

    DrawText("0", score_a_position.x, score_a_position.y, 200, WHITE);
    DrawText("0", score_b_position.x, score_b_position.y, 200, WHITE);
}

void PongTransition::initialise() {
    mGameState.nextSceneID = 5;

    PongDestroyed = LoadSound("assets/pong/pong_broken.mp3");
    PlaySound(PongDestroyed);

    mGameState.background = new Entity(
        { 900.0f, 600.0f },
        { 1800.0f, 1200.0f },
        "assets/pong/bg.png"
    );
}

void PongTransition::update(float deltaTime) {
    if (!IsSoundPlaying(PongDestroyed)) {
        mGameState.nextSceneID = 6;
    }
}

void PongTransition::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.background->render();
    displayScore();
}

void PongTransition::shutdown() {
    delete mGameState.background;
    mGameState.background = nullptr;
}