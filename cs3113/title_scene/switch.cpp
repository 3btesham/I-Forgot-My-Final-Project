#include "switch.h"

Switch::Switch(Vector2 position, Vector2 scale, Texture2D onTexture, Texture2D offTexture) : Entity(position, scale, offTexture), mIsOn(false) {
    mOnTexture = onTexture;
    mOffTexture = offTexture;
    mOnSound = LoadSound("assets/title_screen/light_switch_on.mp3");
    mOffSound = LoadSound("assets/title_screen/light_switch_off.mp3");
}
Switch::~Switch() {}

void Switch::toggle() 
{
    mIsOn = !mIsOn;
    if (mIsOn) {
        setTexture(mOnTexture);
        PlaySound(mOnSound);
    } 
    
    else {
        setTexture(mOffTexture);
        PlaySound(mOffSound);
    }
}

bool Switch::isPointInside(Vector2 mouse) const {
    Vector2 switch_pos = getPosition();
    float radius = getColliderDimensions().x / 2.0f;

    float dx = mouse.x - switch_pos.x;
    float dy = mouse.y - switch_pos.y;
    float distance = sqrt(dx * dx + dy * dy);

    return distance <= radius;
}