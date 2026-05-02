#include "../scene.h"
#include "../Effects.h"

#ifndef FINAL_SCENE_H
#define FINAL_SCENE_H

class FinalScene : public Scene {
    private:
        Effects *mEffects = nullptr;

        Sound final_audio;

        Vector2 ORIGIN = {1800 / 2.0f, 1200 / 2.0f};

    public:
        FinalScene();
        ~FinalScene();

        void initialise();
        void update(float deltaTime);
        void render();
        void shutdown();
};

#endif