#include "../scene.h"
#include "switch.h"
#include "shader.h"
#include "../effects.h"

class TitleScene : public Scene {
    private:
        Switch *mSwitch = nullptr;
        int mSwitchToggleCount = 0;
        std::vector<Vector2> switchPositions;

        Effects mEffects = Effects({ 900.0f, 600.0f }, 1800.0f * 1.5f, 1200.0f * 1.5f);
        bool isFlashOn = false;
        bool switchPressed = false;
        bool firstF = false;
        bool firstSwitch = false;
        bool firstHide = false;
        bool secondSwitch = false;

        Sound FlashlightOn;
        Sound FlashlightOff;
        Sound open_game_audio;
        Sound press_f;
        Sound hide_switch;
        Sound press_switch;
        Sound press_switch_2;

        ShaderProgram mFlashLightOn;
        ShaderProgram mFlashLightOff;
        Vector2 mLightPosition = {0.0f, 0.0f};
        Camera2D mCamera = {0};
    public:
        TitleScene();
        ~TitleScene();

        void PanCamera(Camera2D& camera, Vector2* target);
        void initialise() override;
        void update(float deltaTime) override;
        void render() override;
        void shutdown() override;
};