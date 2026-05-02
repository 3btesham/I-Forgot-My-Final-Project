#include "simple_scene.h"
#include <random>
#include <iostream>

SimpleScene::SimpleScene() : Scene({0.0f, 0.0f}, "#ffffff") {}
SimpleScene::~SimpleScene() { shutdown(); }

void SimpleScene::checkPlanetAsteroidCollisions(Asteroid* asteroid) {
    for (Planet* planet : mPlanets) {
        if (asteroid->isColliding(planet) && asteroid->isThrown() && planet->isOrbiting()) {
            SetSoundVolume(asteroid_hit, 0.2f);
            PlaySound(asteroid_hit);
            planet->throwTowardsSun(mSun->getPosition());
            mExplosion.create(asteroid->getPosition(), 1.0f);
            asteroid->setDestroyed();
            break;
        }
    }
}

void SimpleScene::checkPlanetSunCollisions(Sun* sun) {
    for (Planet* planet : mPlanets) {
        if (planet->isColliding(sun) && planet->isThrown()) {
            SetSoundVolume(sun_hit, 1.0f);
            PlaySound(sun_hit);
            mPlanetExplosion.create(planet->getPosition(), 0.8f);
            planet->setDestroyed();
            sun->takeDamage(166.67f);
            break;
        }
    }
}

void SimpleScene::SunDeath(Sun* sun) {
    if (sun->isExploding() && sun->isAlive()) {
        SetSoundVolume(sun_explosion, 1.0f);
        PlaySound(sun_explosion);
        sun->setAlive(false);
        mGameState.nextSceneID = 3;
    }

    else {
        return;
    }
}

void SimpleScene::initialise() {
    mGameState.nextSceneID = 2;

    mGameState.bgm = LoadMusicStream("assets/simple_scene/audio/simple_scene_bgm.mp3");
    SetMusicVolume(mGameState.bgm, 1.0f);
    PlayMusicStream(mGameState.bgm);

    opening_sound = LoadSound("assets/simple_scene/simple_scene_opening.mp3");
    asteroid_hit_reaction = LoadSound("assets/simple_scene/asteroid_hit_reaction.mp3");
    PlaySound(opening_sound);

    asteroid_hit = LoadSound("assets/simple_scene/audio/asteroid_hit.wav");
    sun_hit = LoadSound("assets/simple_scene/audio/sun_hit.mp3");
    asteroid_throw = LoadSound("assets/simple_scene/audio/asteroid_throw.mp3");
    sun_explosion = LoadSound("assets/simple_scene/audio/sun_explosion.mp3");
    
    Texture2D skyTexture = LoadTexture("assets/simple_scene/SKY.png");
    Texture2D sunTexture = LoadTexture("assets/simple_scene/planets/SUN.png");
    Texture2D earthTexture = LoadTexture("assets/simple_scene/planets/EARTH.png");
    Texture2D pinkTexture = LoadTexture("assets/simple_scene/planets/PINK_PLANET.png");
    Texture2D greenTexture = LoadTexture("assets/simple_scene/planets/GREEN_PLANET.png");
    Texture2D velvetTexture = LoadTexture("assets/simple_scene/planets/VELVET_PLANET.png");
    Texture2D swirlyTexture = LoadTexture("assets/simple_scene/planets/SWIRLY_PLANET.png");
    Texture2D shimmeringTexture = LoadTexture("assets/simple_scene/planets/SHIMMERING_PLANET.png");
    
    std::vector<Texture2D> asteroidTextures;
    asteroidTextures.push_back(LoadTexture("assets/simple_scene/asteroids/asteroid_1.png"));
    asteroidTextures.push_back(LoadTexture("assets/simple_scene/asteroids/asteroid_2.png"));
    asteroidTextures.push_back(LoadTexture("assets/simple_scene/asteroids/asteroid_3.png"));

    mGameState.background = new Entity(
        { 900.0f, 600.0f },
        { 1800.0f, 1200.0f },
        skyTexture
    );

    mSun = new Sun(
        { 900.0f, 600.0f },
        { 200.0f, 200.0f },
        sunTexture
    );

    mPink = new Planet(
        { 900.0f, 600.0f },
        { 30.0f, 30.0f },
        pinkTexture,
        200.0f,
        0.5f
    );
    mPlanets.push_back(mPink);

    mGreen = new Planet(
        { 900.0f, 600.0f },
        { 45.0f, 45.0f },
        greenTexture,
        275.0f,
        0.25f
    );
    mPlanets.push_back(mGreen);

    mEarth = new Planet(
        { 900.0f, 600.0f },
        { 40.0f, 40.0f },
        earthTexture, 
        350.0f,
        0.15f
    );
    mPlanets.push_back(mEarth);

    mVelvet = new Planet(
        { 900.0f, 600.0f },
        { 40.0f, 40.0f },
        velvetTexture,
        425.0f,
        0.2f
    );
    mPlanets.push_back(mVelvet);

    mSwirly = new Planet(
        { 900.0f, 600.0f },
        { 50.0f, 50.0f },
        swirlyTexture,
        500.0f,
        0.35f
    );
    mPlanets.push_back(mSwirly);

    mShimmering = new Planet(
        { 900.0f, 600.0f },
        { 60.0f, 60.0f },
        shimmeringTexture,
        575.0f,
        0.15f
    );
    mPlanets.push_back(mShimmering);

    for (int i = 0; i < 100; ++i) {
        float orbitRadius = 650.0f + static_cast<float>(rand() % 300);
        float orbitSpeed = 0.05f + static_cast<float>(rand() % 50) / 1000.0f;
        float initAngle = static_cast<float>(rand() % 360) * (3.14159f / 180.0f);
        float size = 15.0f + static_cast<float>(rand() % 20);
        
        Texture2D selectedTexture = asteroidTextures[rand() % asteroidTextures.size()];
        
        mAsteroids.push_back(new Asteroid(
            { 900.0f, 600.0f },
            { size, size },
            selectedTexture,
            orbitRadius,
            orbitSpeed,
            initAngle
        ));
    }

    mExplosion.initialise("assets/simple_scene/explosion.png", 24, 8, 0.8f);
    mPlanetExplosion.initialise("assets/simple_scene/planet_explosion.png", 6, 3, 1.0f);
}

void SimpleScene::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mousePos = GetMousePosition();

        for (Asteroid* asteroid : mAsteroids) {
           if (asteroid->isPointInside(mousePos) && asteroid->isOrbiting()) {
                PlaySound(asteroid_throw);
                asteroid->throwTowardsSun(mSun->getPosition());

                if (!firstAsteroidhit) {
                    SetSoundVolume(asteroid_hit_reaction, 0.2f);
                    PlaySound(asteroid_hit_reaction);
                    firstAsteroidhit = true;
                }
                break;
            }
        }
    }

    mGameState.background->update(deltaTime);
    for (int i = 0; i < mAsteroids.size(); ++i) {
        mAsteroids[i]->update(deltaTime, mSun->getPosition());

        if (mAsteroids[i]->isThrown() && mAsteroids[i]->isColliding(mSun)) {
            mExplosion.create(mAsteroids[i]->getPosition(), 1.0f);
            SetSoundVolume(asteroid_hit, 0.2f);
            PlaySound(asteroid_hit);
            mSun->takeDamage(0.01f);

            mAsteroids[i]->setDestroyed();
        }

        checkPlanetAsteroidCollisions(mAsteroids[i]);
    }

    checkPlanetSunCollisions(mSun);

    mSun->update(deltaTime);

    mEarth->update(deltaTime, mSun->getPosition());
    mPink->update(deltaTime, mSun->getPosition());
    mGreen->update(deltaTime, mSun->getPosition());
    mVelvet->update(deltaTime, mSun->getPosition());
    mSwirly->update(deltaTime, mSun->getPosition());
    mShimmering->update(deltaTime, mSun->getPosition());

    mExplosion.update(deltaTime);
    mPlanetExplosion.update(deltaTime);
    
    SunDeath(mSun);
}

void SimpleScene::render() 
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.background->render();
    mSun->render();
    mEarth->render();
    mPink->render();
    mGreen->render();
    mVelvet->render();
    mSwirly->render();
    mShimmering->render();

    mExplosion.render();
    mPlanetExplosion.render();

    for (Asteroid* asteroid : mAsteroids) {
        asteroid->render();
    }
}

void SimpleScene::shutdown() 
{
    UnloadMusicStream(mGameState.bgm);
    mExplosion.shutdown();
    mPlanetExplosion.shutdown();
    mGameState.bgm = {};
    delete mGameState.background;
    mGameState.background = nullptr;
    delete mSun;
    mSun = nullptr;
    delete mEarth;
    mEarth = nullptr;
    delete mPink;
    mPink = nullptr;
    delete mGreen;
    mGreen = nullptr;
    delete mVelvet;
    mVelvet = nullptr;
    delete mSwirly;
    mSwirly = nullptr;
    delete mShimmering;
    mShimmering = nullptr;

    for (int i = 0; i < mAsteroids.size(); ++i) {
        delete mAsteroids[i];
        mAsteroids[i] = nullptr;
    }
}