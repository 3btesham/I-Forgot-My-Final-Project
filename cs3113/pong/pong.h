#include "../scene.h"

class Pong : public Scene {
    private:
        int score_a = 0;
        int score_b = 0;

        Entity* ball;
        Entity* player_paddle;
        Entity* ai_paddle;

        bool paddle_first_break = false;
        bool ai_paddle_break = false;
        float reset_value = 0.5f;

        Sound pong_opening;
        Sound paddle_crack_reaction;

        Sound pong_bounce;
        Sound pong_score;
        Sound paddle_break;

        std::vector<Texture2D> ai_breaks;
        int initial_break = 0;

        void clampPaddle(Entity* paddle, float min, float max);
        void breakPaddle(Entity* ball, Entity* ai_paddle);
        void BallWallCollision(Entity* ball);
        void BallCollision(Entity* ball, Entity* paddle);
        void resetBall();
        void scoreBall(Entity* ball);
        void displayScore();
        void destroy_everything();
    public:
        Pong();
        ~Pong();
        
        void initialise();
        void update(float deltaTime);
        void render();
        void shutdown();
};
