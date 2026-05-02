#include "../scene.h"
#include "../Effects.h"

#ifndef SIMPLE_SCENE_TRANSITION_H
#define SIMPLE_SCENE_TRANSITION_H

class SimpleSceneTransition : public Scene {
    private:
        Effects *mEffects = nullptr;
        Sound solar_system_destroyed = LoadSound("assets/simple_scene/simple_scene_destroyed.mp3");
        

        Vector2 ORIGIN = {1800 / 2.0f, 1200 / 2.0f};

    public:
        SimpleSceneTransition();
        ~SimpleSceneTransition();

        void initialise();
        void update(float deltaTime);
        void render();
        void shutdown();
};

#endif