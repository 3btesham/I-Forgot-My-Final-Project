#include "../entity.h"

#ifndef SWITCH_H
#define SWITCH_H

class Switch : public Entity {
    private:
        bool mIsOn = false;
        Texture2D mOnTexture;
        Sound mOnSound;
        Texture2D mOffTexture;
        Sound mOffSound;

    public:
        Switch(Vector2 position, Vector2 scale, Texture2D onTexture, Texture2D offTexture);
        ~Switch();

        void toggle();
        bool isOn() const { return mIsOn; }
        bool isPointInside(Vector2 mouse) const;
};

#endif