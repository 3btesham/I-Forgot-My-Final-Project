#include "boss.h"
#include <iostream>

Boss::Boss() : Scene({0.0f, 0.0f}, "#ffffff") {}
Boss::~Boss() {}

void Boss::clampPlayerPositionX(Player* player, float min, float max) {
    min += player->getColliderDimensions().x / 2.0f;
    max -= player->getColliderDimensions().x / 2.0f;

    if (player->getPosition().x < min) {
        player->setPosition({min, player->getPosition().y});
    } 
    
    else if (player->getPosition().x > max) {
        player->setPosition({max, player->getPosition().y});
    }
}

void Boss::clampPlayerPositionY(Player* player, float min, float max) {
    min += player->getColliderDimensions().y / 2.0f;
    max -= player->getColliderDimensions().y / 2.0f;

    if (player->getPosition().y < min) {
        player->setPosition({player->getPosition().x, min});
    } 
    
    else if (player->getPosition().y > max) {
        player->setPosition({player->getPosition().x, max});
    }
}

void Boss::initialise() {
    mGameState.nextSceneID = 7;

    player_running = LoadSound("assets/boss/running.mp3");
    player_shoot = LoadSound("assets/boss/player_attack.mp3");

    boss_laugh = LoadTexture("assets/boss/sprite_sheets/LAUGH_SPRITES.png");
    boss_idle = LoadTexture("assets/boss/sprite_sheets/IDLE_SPRITES.png");
    boss_defeat = LoadTexture("assets/boss/sprite_sheets/DEFEAT_SPRITES.png");

    mGameState.background = new Entity(
        {900.0f, 600.0f},
        {1800.0f, 1200.0f},
        "assets/boss/bg.png"
    );

    std::map<Direction, std::vector<int>> PlayerAnimationAtlas = {
        {UP, {9, 9, 9}},
        {DOWN, {0, 0, 0}},
        {LEFT, {12, 13, 14}},
        {ATTACK_LEFT, {15, 16, 17}},
        {ATTACK_FACE_LEFT, {16, 16, 16}},
        {RIGHT, {6, 7, 8}},
        {ATTACK_RIGHT, {9, 10, 11}},
        {ATTACK_FACE_RIGHT, {10, 10, 10}}

    };

    std::map<Direction, std::vector<int>> BossAnimationAtlas = {
        {DOWN, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}},
        {UP, {0, 1, 2, 3, 4, 5, 6, 7, 8, 8}},
    };

    mPlayer = new Player(
        {50.0f, 1150.0f},
        {120.0f, 150.0f},
        "assets/boss/player_sheet.png",
        ATLAS,
        {6, 3},
        PlayerAnimationAtlas
    );

    mBossMonster = new BossMonster(
        {1500.0f, 850.0f},
        {300.0f, 750.0f},
        "assets/boss/sprite_sheets/LAUGH_SPRITES.png",
        ATLAS,
        {10, 1},
        BossAnimationAtlas
    );
    Sound boss_laugh_audio = LoadSound("assets/boss/boss_laugh.mp3");
    SetSoundPitch(boss_laugh_audio, 2.0f);
    SetSoundVolume(boss_laugh_audio, 0.7f);
    PlaySound(boss_laugh_audio);

    mBossMonster->setAlwaysAnimate(true);
    mBossMonster->setFrameSpeed(3);

    laughTimer = 0.0f;
    mGameState.bgm = LoadMusicStream("assets/boss/boss_bgm.mp3");
    PlayMusicStream(mGameState.bgm);
}

void Boss::update(float deltaTime) {
    mGameState.background->update(deltaTime);

    clampPlayerPositionY(mPlayer, 0.0f, 1200.0f);
    clampPlayerPositionX(mPlayer, 0.0f, 1800.0f);

    if (laughTimer < 3.33f) laughTimer += deltaTime / 2;

    if (laughTimer >= 3.33f && (mBossMonster->isLaughing())) {
        mBossMonster->setLaughing(false);
        mBossMonster->setTexture(boss_idle, ATLAS);
        mBossMonster->setSpriteSheetDimensions({8, 1});
        mBossMonster->setFrameSpeed(7);
        mBossMonster->setDirection(UP);
    }

    if (mBossMonster->getHealth() <= 0) {
        Sound boss_defeat_audio = LoadSound("assets/boss/boss_defeat.mp3");
        if (!IsSoundPlaying(boss_defeat_audio)) PlaySound(boss_defeat_audio);
        mBossMonster->setTexture(boss_defeat, ATLAS);
        mBossMonster->setSpriteSheetDimensions({10, 1});
        mBossMonster->setFrameSpeed(7);
        mBossMonster->setDirection(DOWN);
        mGameState.nextSceneID = 8;
        StopSound(player_running);
    }

    if (IsKeyDown(KEY_A)) {
        if (!IsSoundPlaying(player_running)) {
            SetSoundVolume(player_running, 0.1f);
            PlaySound(player_running);
        }

        mPlayer->setMovement({-5.0f, 0.0f});
        if (IsKeyDown(KEY_SPACE)) {

            if (!IsSoundPlaying(player_shoot)) {
                SetSoundVolume(player_shoot, 0.3f);
                SetSoundPitch(player_shoot, 2.0f);
                PlaySound(player_shoot);
            }

            mPlayer->setDirection(ATTACK_LEFT);
        }

        else {
            mPlayer->setDirection(LEFT);
        }
    }

    else if (IsKeyDown(KEY_D)) {
        if (!IsSoundPlaying(player_running)) {
            SetSoundVolume(player_running, 0.1f);
            PlaySound(player_running);
        }
        mPlayer->setMovement({5.0f, 0.0f});

        if (IsKeyDown(KEY_SPACE)) {
            if (!IsSoundPlaying(player_shoot)) {
                SetSoundVolume(player_shoot, 0.3f);
                SetSoundPitch(player_shoot, 2.0f);
                PlaySound(player_shoot);
            }
            mPlayer->setDirection(ATTACK_RIGHT);
        }

        else {
            mPlayer->setDirection(RIGHT);
        }
    }

    else if (IsKeyDown(KEY_SPACE)) {
        if (!IsSoundPlaying(player_shoot)) {
            SetSoundVolume(player_shoot, 0.3f);
            SetSoundPitch(player_shoot, 2.0f);
            PlaySound(player_shoot);
        }

        StopSound(player_running);
        mPlayer->setMovement({0.0f, 0.0f});
        mPlayer->setDirection(ATTACK_FACE_RIGHT);
    }

    else {
        StopSound(player_running);
        mPlayer->setMovement({0.0f, gravity});
        mPlayer->setDirection(DOWN);
    }

    if (mPlayer->isColliding(mBossMonster)) {
        mPlayer->setPosition({50.0f, 0.0f});
        mBossMonster->damage(100);
    }

    mPlayer->update(deltaTime);
    mBossMonster->update(deltaTime);
    UpdateMusicStream(mGameState.bgm);

}

void Boss::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.background->render();

    mPlayer->render();
    mBossMonster->render();
}

void Boss::shutdown() {
    delete mGameState.background;
    mGameState.background = nullptr;
}