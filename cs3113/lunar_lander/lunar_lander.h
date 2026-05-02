#include "../scene.h"
#include "rocket.h"
#include "../simple_scene/Explosion.h"
#include "falling_asteroid.h"

#ifndef LUNAR_LANDER_H
#define LUNAR_LANDER_H

constexpr int LEVEL_WIDTH = 18;
constexpr int LEVEL_HEIGHT = 12;

class LunarLander : public Scene {
    private:
        unsigned int level[LEVEL_HEIGHT][LEVEL_WIDTH] = {
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 2, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
            0, 0, 0, 0, 2, 2, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2,
            0, 1, 1, 0, 2, 2, 2, 2, 2, 1, 0, 0, 0, 0, 1, 1, 0, 2,
            1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 0, 2, 2, 2, 2,
            2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
            2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2
        };

        float gravity;
        Rocket* player_rocket;
        Entity* Landscape;
        Explosion rocket_explosion;
        FallingAsteroid* falling_asteroid;

        Entity* console;
        bool firstLanding = false;

        Sound LunarLanderOpening;
        Sound FirstLandingReaction;

        Sound rocket_flying;
        Sound rocket_crashing;

        bool isExploding = false;
        float explosionTimer = 0.0f;
        float explosionDuration = 1.0f;

        void draw_level_layout();
        void touchconsole();
        void resetRocket(Rocket* rocket);
        void asteroidrocket_collision(FallingAsteroid* falling_asteroid, Rocket* rocket);
        void resetFallingAsteroid(FallingAsteroid* falling_asteroid);

    public:
        LunarLander();
        ~LunarLander();
        void initialise();
        void update(float deltaTime);
        void display_fuel();
        void checkTileCollision();
        void handleTileCollision(int tileType, float xDistance, float yDistance, Vector2 tilePos);
        void render();
        void shutdown();
};

#endif