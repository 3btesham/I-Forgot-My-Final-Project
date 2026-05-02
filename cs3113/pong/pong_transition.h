#include "../scene.h"

#ifndef PONG_TRANSITION_H
#define PONG_TRANSITION_H

class PongTransition : public Scene {
private:
    Sound PongDestroyed;
public:
    PongTransition();
    ~PongTransition();

    void displayScore();
    void initialise();
    void update(float deltaTime);
    void render();
    void shutdown();
};

#endif