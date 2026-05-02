#include "../scene.h"

#ifndef TITLE_SCENE_TRANSITION_H
#define TITLE_SCENE_TRANSITION_H

class TitleSceneTransition : public Scene {
    private:
        Sound title_screen_on;
    public:
        TitleSceneTransition();
        ~TitleSceneTransition();

        void initialise();
        void update(float deltaTime);
        void render();
        void shutdown();
};

#endif