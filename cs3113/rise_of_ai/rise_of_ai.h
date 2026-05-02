#include "../scene.h"

#ifndef RISE_OF_AI_H
#define RISE_OF_AI_H

class RiseOfAI : public Scene {
public:
    RiseOfAI() : Scene({0.0f, 0.0f}, "#ffffff") {};
    ~RiseOfAI() {};
};

#endif