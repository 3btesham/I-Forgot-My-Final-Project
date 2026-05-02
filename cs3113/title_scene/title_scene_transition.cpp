#include "title_scene_transition.h"

TitleSceneTransition::TitleSceneTransition() : Scene({0.0f, 0.0f}, "#ffffff") {}

TitleSceneTransition::~TitleSceneTransition() {}

void TitleSceneTransition::initialise() {
    mGameState.nextSceneID = 1;

    title_screen_on = LoadSound("assets/title_screen/title_screen_lights_on.mp3");
    PlaySound(title_screen_on);

    mGameState.background = new Entity(
        { 900.0f, 600.0f },
        { 1800.0f, 1200.0f },
        "assets/title_screen/bg.png"
    );

    mGameState.title = new Entity(
        { 900.0f, 450.0f },
        { 1800.0f, 1200.0f },
        "assets/title_screen/title.png"
    );
}

void TitleSceneTransition::update(float deltaTime) {
    if (!IsSoundPlaying(title_screen_on)) {
        mGameState.nextSceneID = 2;
    }
}

void TitleSceneTransition::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.background->render();
    mGameState.title->render();
}

void TitleSceneTransition::shutdown() {
    delete mGameState.background;
    mGameState.background = nullptr;
    delete mGameState.title;
    mGameState.title = nullptr;
}
