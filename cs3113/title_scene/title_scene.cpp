#include "title_scene.h"
#include <random>
#include <ctime>

TitleScene::TitleScene() : Scene({0.0f, 0.0f}, "#ffffff") {
}
TitleScene::~TitleScene() { 
    shutdown(); 
}

void TitleScene::PanCamera(Camera2D& camera, Vector2* target) {
    // Smooth follow behavior
    float smoothness = 0.1f;
    camera.target.x += ((*target).x - camera.target.x) * smoothness;
    camera.target.y += ((*target).y - camera.target.y) * smoothness;
}

void TitleScene::initialise() {
    mGameState.nextSceneID = 0;

    open_game_audio = LoadSound("assets/title_screen/open_game_audio.mp3");
    PlaySound(open_game_audio);

    mGameState.bgm = LoadMusicStream("assets/title_screen/title_screen_bgm.mp3");
    SetMusicVolume(mGameState.bgm, 0.5f);
    //PlayMusicStream(mGameState.bgm);

    mGameState.background = new Entity(
        { 900.0f, 600.0f },
        { 7200.0f, 4800.0f },
        "assets/title_screen/bg.png"
    );

    mGameState.title = new Entity(
        { 900.0f, 450.0f },
        { 7200.0f, 6300.0f },
        "assets/title_screen/title.png"
    );

    FlashlightOn = LoadSound("assets/title_screen/flashlight_on.mp3");
    FlashlightOff = LoadSound("assets/title_screen/flashlight_off.mp3");

    press_f = LoadSound("assets/title_screen/press_f.mp3");
    hide_switch = LoadSound("assets/title_screen/hide_switch.mp3");
    press_switch = LoadSound("assets/title_screen/press_switch.mp3");
    press_switch_2 = LoadSound("assets/title_screen/press_switch_2.mp3");

    Texture2D switchOnTexture = LoadTexture("assets/title_screen/switch_on.png");
    Texture2D switchOffTexture = LoadTexture("assets/title_screen/switch_off.png");
    
    mFlashLightOff.load("shaders/vertex.glsl", "shaders/fragment_2.glsl");
    mFlashLightOn.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    mCamera.offset = { 900.0f, 600.0f };
    mCamera.rotation = 0.0f;
    mCamera.zoom = 1.0f;

    srand(static_cast<unsigned int>(time(nullptr)));

    for (int i = 0; i < 3; ++i) {
        float x = -1500.0f + static_cast<float>(rand() % 4500);
        float y = -300.0f + static_cast<float>(rand() % 1800);
        switchPositions.push_back({ x, y });
    }

    mSwitch = new Switch(
        switchPositions[0],
        { 200.0f, 200.0f },
        switchOnTexture,
        switchOffTexture
    );

}

void TitleScene::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);

    mGameState.title->update(deltaTime);
    mSwitch->update(deltaTime);

    if (IsKeyPressed(KEY_SPACE)) {
        if (mSwitch->isPointInside(mLightPosition)) {
            mSwitch->toggle();
            switchPressed = true;
            isFlashOn = false;
            

            if (!firstSwitch) {
                PlaySound(press_switch);
                firstSwitch = true;
            }

            else if (firstSwitch && !secondSwitch) {
                PlaySound(press_switch_2);
                secondSwitch = true;
            }

        }
    }

    if (switchPressed && mSwitchToggleCount < 2) {
        if ((firstSwitch && !secondSwitch && !IsSoundPlaying(press_switch))
            || (firstSwitch && secondSwitch && !IsSoundPlaying(press_switch_2))) {
            mSwitch->toggle();
            switchPressed = false;
            mSwitchToggleCount += 1;
            mSwitch->setPosition(switchPositions[mSwitchToggleCount]);
        }

    }

    if (mSwitchToggleCount == 2 && switchPressed) {
        if (firstSwitch && secondSwitch && !IsSoundPlaying(press_switch) && !IsSoundPlaying(press_switch_2)) {
            mGameState.nextSceneID = 1;
        }
    }

    if (mLightPosition.x < -1800) {
        mLightPosition.x = -1800;
    }

    else if (mLightPosition.x > 3600) {
        mLightPosition.x = 3600;
    }

    if (mLightPosition.y < -600) {
        mLightPosition.y = -600;
    }

    else if (mLightPosition.y > 1800) {
        mLightPosition.y = 1800;
    }

    if (IsKeyPressed(KEY_F)) {
        if (isFlashOn) {
            PlaySound(FlashlightOff);
            isFlashOn = false;
        }
        else {
            PlaySound(FlashlightOn);
            isFlashOn = true;

            if (!firstF) {
                StopSound(open_game_audio);
                PlaySound(press_f);
                firstF = true;
            }
        }
    }

    if (IsKeyDown(KEY_A)) {
        mLightPosition.x -= 10.0f;
    }
    else if (IsKeyDown(KEY_D)) {
        mLightPosition.x += 10.0f;
    }
    else if (IsKeyDown(KEY_W)) {
        mLightPosition.y -= 10.0f;
    }
    else if (IsKeyDown(KEY_S)) {
        mLightPosition.y += 10.0f;
    }

    Vector2 cameraTarget = mLightPosition;
    PanCamera(mCamera, &cameraTarget);
    mEffects.update(deltaTime, &cameraTarget);
}

void TitleScene::render() { 
    ClearBackground(ColorFromHex(mBGColourHexCode));   
    BeginMode2D(mCamera);
    if (isFlashOn && !switchPressed) {
        mFlashLightOn.begin();
        mFlashLightOn.setVector2("lightPosition", mLightPosition);
    }
    else if (!isFlashOn && !switchPressed) {
        mFlashLightOff.begin();
        mFlashLightOff.setVector2("lightPosition", mLightPosition);
    }

    mGameState.background->render();
    mGameState.title->render();
    mSwitch->render();

    if (isFlashOn) {
        mFlashLightOn.end();
    }
    else {
        mFlashLightOff.end();
    }
    EndMode2D(); 
}

void TitleScene::shutdown() {
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    delete mGameState.title;
    mGameState.title = nullptr;
}
