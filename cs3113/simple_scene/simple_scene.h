#include "../scene.h"
#include "planet.h"
#include "asteroid.h"
#include "Sun.h"
#include "Explosion.h"

class SimpleScene : public Scene {
    private:

        Sun *mSun = nullptr;
        Planet *mEarth = nullptr;
        Planet *mPink = nullptr;
        Planet *mGreen = nullptr;
        Planet *mVelvet = nullptr;
        Planet *mSwirly = nullptr;
        Planet *mShimmering = nullptr;

        Explosion mExplosion;
        Explosion mPlanetExplosion;

        Sound opening_sound;
        Sound asteroid_hit_reaction;

        Sound asteroid_hit; 
        Sound sun_hit;
        Sound asteroid_throw;
        Sound sun_explosion;

        std::vector<Planet*> mPlanets;
        std::vector<Asteroid*> mAsteroids;

        void checkPlanetAsteroidCollisions(Asteroid* asteroid);
        void checkPlanetSunCollisions(Sun* sun);
        void SunDeath(Sun* sun);

        bool firstAsteroidhit = false;
    public:
        SimpleScene();
        ~SimpleScene();

        void initialise() override;
        void update(float deltaTime) override;
        void render() override;
        void shutdown() override;
};