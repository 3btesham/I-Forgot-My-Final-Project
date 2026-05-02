#include "pong.h"
#include <string>
#include <math.h>  
#include <iostream>

Pong::Pong() : Scene({0.0f, 0.0f}, "#ffffff")  {}
Pong::~Pong() {
    shutdown();
}

void Pong::destroy_everything() {
    PlaySound(pong_score);
    PlaySound(paddle_break);
    mGameState.nextSceneID = 5;
}

void Pong::breakPaddle(Entity* ball, Entity* ai_paddle) {
    float linear = sqrt((ball->getVelocity().x * ball->getVelocity().x) + (ball->getVelocity().y * ball->getVelocity().y));

    if (ball->isColliding(ai_paddle) && (fabs(linear) > 1200.0f)) {
        if (initial_break == 3) {
            PlaySound(paddle_break);
            ai_paddle_break = true;
        }

        else {
            PlaySound(paddle_break);
            ai_paddle->setTexture(ai_breaks[initial_break]);
            initial_break++;
            if (initial_break == 1 && !paddle_first_break) {
                PlaySound(paddle_crack_reaction);
                paddle_first_break = true;
            }
            resetBall();
        }
    }
}

void Pong::displayScore() {
    float barWidth = 300.0f;
    float barHeight = 30.0f;

    std::string str_score_a = std::to_string(this->score_a);
    std::string str_score_b = std::to_string(this->score_b);

    Vector2 score_a_position = { 380.0f, 100.0f };
    Vector2 score_b_position = { 1280.0f, 100.0f };

    DrawText(str_score_a.c_str(), score_a_position.x, score_a_position.y, 200, WHITE);
    DrawText(str_score_b.c_str(), score_b_position.x, score_b_position.y, 200, WHITE);
}

void Pong::clampPaddle(Entity* paddle, float min, float max) {
    min += paddle->getColliderDimensions().y / 2.0f;
    max -= paddle->getColliderDimensions().y / 2.0f;

    if (paddle->getPosition().y < min) {
        paddle->setPosition({paddle->getPosition().x, min});
    } 
    
    else if (paddle->getPosition().y > max) {
        paddle->setPosition({paddle->getPosition().x, max});
    }
}

void Pong::BallWallCollision(Entity* ball) {
    if (ball->getPosition().y < 0.0f + ball->getColliderDimensions().y / 2.0f) {
        PlaySound(pong_bounce);
        ball->setMovement({ball->getMovement().x, ball->getMovement().y * -1});
    }
    
    else if (ball->getPosition().y > 1200.0f - ball->getColliderDimensions().y / 2.0f) {
        PlaySound(pong_bounce);
        ball->setMovement({ball->getMovement().x, ball->getMovement().y * -1});
    }
}

void Pong::BallCollision(Entity* ball, Entity* paddle) {
    if (ball->isColliding(paddle)) {
        PlaySound(pong_bounce);

        float ballY = ball->getPosition().y;
        float paddleY = paddle->getPosition().y;
        float paddleHeight = paddle->getScale().y;
        
        float hitPosition = (ballY - paddleY) / (paddleHeight / 2.0f);
        
        hitPosition = std::max(-1.0f, std::min(1.0f, hitPosition));
        
        float maxAngle = 75.0f * (3.14159f / 180.0f);
        float angle = hitPosition * maxAngle;
        
        float newXVelocity = (ball->getMovement().x > 0 ? -1.0f : 1.0f);
        float newYVelocity = sin(angle);
        
        Vector2 newMovement = {newXVelocity, newYVelocity};
        float length = sqrt(newMovement.x * newMovement.x + newMovement.y * newMovement.y);
        newMovement.x /= length;
        newMovement.y /= length;
        
        float currentSpeed = sqrt(ball->getMovement().x * ball->getMovement().x + 
                                  ball->getMovement().y * ball->getMovement().y);
        float newSpeed = std::min(currentSpeed + 0.5f, 15.0f);
        
        newMovement.x *= newSpeed;
        newMovement.y *= newSpeed;
        
        ball->setMovement(newMovement);
    }
}

void Pong::resetBall() {
    ball->setPosition({900.0f, 600.0f});
    ball->setMovement({-1.0f, reset_value});
    reset_value *= -1.0f;
}

void Pong::scoreBall(Entity* ball) {
    if (ball->getPosition().x < 0.0f) {
        PlaySound(pong_score);
        score_b += 1;
        resetBall();
    }
    
    else if (ball->getPosition().x > 1800.0f) {
        PlaySound(pong_score);
        score_a += 1;
        resetBall();
    }
}

void Pong::initialise() {
    mGameState.nextSceneID = 4;

    mGameState.bgm = LoadMusicStream("assets/pong/pong_bgm.mp3");
    SetMusicVolume(mGameState.bgm, 0.5f);
    PlayMusicStream(mGameState.bgm);

    pong_opening = LoadSound("assets/pong/pong_opening.mp3");
    paddle_crack_reaction = LoadSound("assets/pong/paddle_crack_reaction.mp3");
    PlaySound(pong_opening);

    Texture2D background = LoadTexture("assets/pong/bg.png");
    pong_bounce = LoadSound("assets/pong/pong_bounce.ogg");
    pong_score = LoadSound("assets/pong/pong_score.ogg");
    paddle_break = LoadSound("assets/pong/paddle_break.mp3");

    Texture2D first_break = LoadTexture("assets/pong/ai_paddle_1.png");
    ai_breaks.push_back(first_break);
    Texture2D second_break = LoadTexture("assets/pong/ai_paddle_2.png");
    ai_breaks.push_back(second_break);
    Texture2D third_break = LoadTexture("assets/pong/ai_paddle_3.png");
    ai_breaks.push_back(third_break);

    mGameState.background = new Entity(
        {900.0f, 600.0f},
        {1800.0f,1200.0f},
        background
    );

    ball = new Entity(
        {900.0f, 600.0f},
        {50.0f, 50.0f},
        "assets/pong/ball.png"
    );

    ball->setMovement({-1.0f, reset_value});
    reset_value *= -1.0f;

    player_paddle = new Entity(
        {50.0f, 600.0f},
        {150.0f, 150.0f},
        "assets/pong/player_paddle.png"
    );

    ai_paddle = new Entity(
        {1750.0f, 600.0f},
        {150.0f, 150.0f},
        "assets/pong/ai_paddle_0.png"
    );
}

void Pong::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);

    if(IsKeyPressed(KEY_SPACE)) {
        mGameState.nextSceneID = 5;
    }

    if (IsKeyDown(KEY_W)) {
        player_paddle->setMovement({0.0, -10.0f});
    }

    else if (IsKeyDown(KEY_S)) {
        player_paddle->setMovement({0.0f, 10.0f});
    }

    else {
        player_paddle->setMovement({0.0f, 0.0f});
    }

    if (!ai_paddle_break) ai_paddle->setPosition({ai_paddle->getPosition().x, ball->getPosition().y});

    BallCollision(ball, player_paddle);
    if (!ai_paddle_break) BallCollision(ball, ai_paddle);
    breakPaddle(ball, ai_paddle);

    clampPaddle(player_paddle, 0.0f, 1200.0f);
    if (!ai_paddle_break) clampPaddle(ai_paddle, 0.0f, 1200.0f);

    BallWallCollision(ball);
    scoreBall(ball);

    ball->update(deltaTime);
    player_paddle->update(deltaTime);
    if (!ai_paddle_break) ai_paddle->update(deltaTime);

    if (score_a == 1) {
        destroy_everything();
    }
}

void Pong::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.background->render();
    ball->render();
    player_paddle->render();
    if (!ai_paddle_break) ai_paddle->render();

    displayScore();
}

void Pong::shutdown() {
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    delete mGameState.background;
    mGameState.background = nullptr;
}

