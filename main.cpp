#include <windows.h>
#include <GL/glut.h>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstdio>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int NUM_STARS = 100;
const int MAX_ENEMIES = 6;
const int MAX_PLAYER_BULLETS = 24;
const int MAX_ENEMY_BULLETS = 48;
const int DEFAULT_LIVES = 10;
const int PLAYER_FIRE_COOLDOWN = 10;
const int BOSS_SPAWN_SCORE = 1000;
const int BOSS_MAX_HP = 250;
const int BOSS_WARNING_FRAMES = 120;
const int BOSS_DEFEAT_BONUS = 500;
const float PLAYER_HIT_RADIUS = 22.0f;
const float BASE_ENEMY_HIT_RADIUS = 24.0f;
const float BOSS_HIT_RADIUS = 58.0f;
const float PLAYER_BULLET_SPEED = 11.0f;
const float ENEMY_BULLET_SPEED = 6.0f;
const float BOSS_BULLET_SPEED = 5.5f;
const float PLAYER_BULLET_HIT_RADIUS = 10.0f;
const float ENEMY_BULLET_HIT_RADIUS = 9.0f;

float shipX = WINDOW_WIDTH / 2.0f;
float shipY = 100.0f;
float shipSpeed = 6.0f;
int fireCooldown = 0;
int playerHits = 0;
int hitFlashTimer = 0;
int score = 0;
int lives = DEFAULT_LIVES;
bool gameOver = false;
bool gameWon = false;

bool bossTriggered = false;
bool bossWarningActive = false;
bool bossActive = false;
int bossWarningTimer = 0;
int bossHp = BOSS_MAX_HP;
int bossHitFlashTimer = 0;
int bossFireCooldown = 0;
float bossX = WINDOW_WIDTH / 2.0f;
float bossY = WINDOW_HEIGHT + 90.0f;
float bossTargetY = WINDOW_HEIGHT - 135.0f;
float bossPhase = 0.0f;

bool keys[256] = {false};

float starX[NUM_STARS];
float starY[NUM_STARS];
float starSpeed[NUM_STARS];
float starSize[NUM_STARS];

float enemyX[MAX_ENEMIES];
float enemyY[MAX_ENEMIES];
float enemySpeedY[MAX_ENEMIES];
float enemyDriftAmp[MAX_ENEMIES];
float enemyDriftFreq[MAX_ENEMIES];
float enemyPhase[MAX_ENEMIES];
float enemyScale[MAX_ENEMIES];
int enemyFireTimer[MAX_ENEMIES];
bool enemyActive[MAX_ENEMIES];

float playerBulletX[MAX_PLAYER_BULLETS];
float playerBulletY[MAX_PLAYER_BULLETS];
bool playerBulletActive[MAX_PLAYER_BULLETS];

float enemyBulletX[MAX_ENEMY_BULLETS];
float enemyBulletY[MAX_ENEMY_BULLETS];
float enemyBulletVX[MAX_ENEMY_BULLETS];
float enemyBulletVY[MAX_ENEMY_BULLETS];
bool enemyBulletActive[MAX_ENEMY_BULLETS];

float randomFloat(float minVal, float maxVal)
{
    float t = (float)std::rand() / (float)RAND_MAX;
    return minVal + t * (maxVal - minVal);
}

void clearBullets()
{
    for (int i = 0; i < MAX_PLAYER_BULLETS; i++)
    {
        playerBulletActive[i] = false;
    }
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        enemyBulletActive[i] = false;
        enemyBulletVX[i] = 0.0f;
        enemyBulletVY[i] = -ENEMY_BULLET_SPEED;
    }
}

void deactivateAllEnemies()
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        enemyActive[i] = false;
    }
}

void spawnEnemy(int i)
{
    enemyX[i] = randomFloat(60.0f, (float)WINDOW_WIDTH - 60.0f);
    enemyY[i] = randomFloat((float)WINDOW_HEIGHT + 40.0f, (float)WINDOW_HEIGHT + 220.0f);
    enemySpeedY[i] = randomFloat(2.0f, 4.9f);
    enemyDriftAmp[i] = randomFloat(15.0f, 49.0f);
    enemyDriftFreq[i] = randomFloat(0.02f, 0.039f);
    enemyPhase[i] = randomFloat(0.0f, 9.9f);
    enemyScale[i] = randomFloat(0.85f, 1.15f);
    enemyFireTimer[i] = (int)randomFloat(35.0f, 104.0f);
    enemyActive[i] = true;
}

void initEnemies()
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        spawnEnemy(i);
        enemyY[i] = (float)WINDOW_HEIGHT + 40.0f + i * 95.0f;
    }
}

void resetBossState()
{
    bossTriggered = false;
    bossWarningActive = false;
    bossActive = false;
    bossWarningTimer = 0;
    bossHp = BOSS_MAX_HP;
    bossHitFlashTimer = 0;
    bossFireCooldown = 45;
    bossX = WINDOW_WIDTH / 2.0f;
    bossY = WINDOW_HEIGHT + 90.0f;
    bossPhase = 0.0f;
}

void startBossWarning()
{
    bossTriggered = true;
    bossWarningActive = true;
    bossWarningTimer = BOSS_WARNING_FRAMES;
    deactivateAllEnemies();
}

void activateBossFight()
{
    bossWarningActive = false;
    bossActive = true;
    bossHp = BOSS_MAX_HP;
    bossHitFlashTimer = 0;
    bossFireCooldown = 40;
    bossX = WINDOW_WIDTH / 2.0f;
    bossY = WINDOW_HEIGHT + 90.0f;
    bossPhase = 0.0f;
}

void updateBossEncounter()
{
    if (!bossTriggered && !bossActive && !gameWon && score >= BOSS_SPAWN_SCORE)
    {
        startBossWarning();
    }

    if (bossWarningActive)
    {
        if (bossWarningTimer > 0)
        {
            bossWarningTimer--;
        }
        if (bossWarningTimer <= 0)
        {
            activateBossFight();
        }
    }
}

void resetGame()
{
    shipX = WINDOW_WIDTH / 2.0f;
    shipY = 100.0f;
    fireCooldown = 0;
    playerHits = 0;
    hitFlashTimer = 0;
    score = 0;
    lives = DEFAULT_LIVES;
    gameOver = false;
    gameWon = false;

    for (int i = 0; i < 256; i++)
    {
        keys[i] = false;
    }

    resetBossState();
    clearBullets();
    initEnemies();
}

void spawnPlayerBullet(float x, float y)
{
    for (int i = 0; i < MAX_PLAYER_BULLETS; i++)
    {
        if (!playerBulletActive[i])
        {
            playerBulletX[i] = x;
            playerBulletY[i] = y;
            playerBulletActive[i] = true;
            return;
        }
    }
}

void spawnEnemyBullet(float x, float y, float vx = 0.0f, float vy = -ENEMY_BULLET_SPEED)
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (!enemyBulletActive[i])
        {
            enemyBulletX[i] = x;
            enemyBulletY[i] = y;
            enemyBulletVX[i] = vx;
            enemyBulletVY[i] = vy;
            enemyBulletActive[i] = true;
            return;
        }
    }
}

void fireBossPattern()
{
    const float spreadAnglesDeg[3] = {-18.0f, 0.0f, 18.0f};
    const float degToRad = 3.14159265f / 180.0f;

    for (int k = 0; k < 3; k++)
    {
        float rad = spreadAnglesDeg[k] * degToRad;
        float vx = std::sin(rad) * BOSS_BULLET_SPEED;
        float vy = -std::cos(rad) * BOSS_BULLET_SPEED;
        spawnEnemyBullet(bossX + (k - 1) * 28.0f, bossY - 52.0f, vx, vy);
    }
}

void updateFiring()
{
    if (fireCooldown > 0)
    {
        fireCooldown--;
    }

    if (keys[' '] && fireCooldown == 0)
    {
        spawnPlayerBullet(shipX, shipY + 46.0f);
        fireCooldown = PLAYER_FIRE_COOLDOWN;
    }

    if (!bossActive && !bossWarningActive)
    {
        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (!enemyActive[i])
            {
                continue;
            }

            if (enemyFireTimer[i] > 0)
            {
                enemyFireTimer[i]--;
            }

            if (enemyFireTimer[i] <= 0 && enemyY[i] < (float)WINDOW_HEIGHT - 10.0f && enemyY[i] > 80.0f)
            {
                spawnEnemyBullet(enemyX[i], enemyY[i] - 36.0f * enemyScale[i]);
                enemyFireTimer[i] = (int)randomFloat(55.0f, 129.0f);
            }
        }
    }

    if (bossActive && bossY <= bossTargetY + 12.0f)
    {
        if (bossFireCooldown > 0)
        {
            bossFireCooldown--;
        }
        else
        {
            fireBossPattern();
            bossFireCooldown = (bossHp < BOSS_MAX_HP / 2) ? 38 : 58;
        }
    }
}

void animateBullets()
{
    for (int i = 0; i < MAX_PLAYER_BULLETS; i++)
    {
        if (!playerBulletActive[i])
        {
            continue;
        }

        playerBulletY[i] += PLAYER_BULLET_SPEED;
        if (playerBulletY[i] > (float)WINDOW_HEIGHT + 20.0f)
        {
            playerBulletActive[i] = false;
        }
    }

    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (!enemyBulletActive[i])
        {
            continue;
        }

        enemyBulletX[i] += enemyBulletVX[i];
        enemyBulletY[i] += enemyBulletVY[i];

        if (enemyBulletY[i] < -20.0f || enemyBulletX[i] < -20.0f || enemyBulletX[i] > WINDOW_WIDTH + 20.0f)
        {
            enemyBulletActive[i] = false;
        }
    }
}

void drawBullets()
{
    glColor3f(0.25f, 0.95f, 1.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < MAX_PLAYER_BULLETS; i++)
    {
        if (!playerBulletActive[i])
        {
            continue;
        }
        glVertex2f(playerBulletX[i] - 2.5f, playerBulletY[i] - 8.0f);
        glVertex2f(playerBulletX[i] + 2.5f, playerBulletY[i] - 8.0f);
        glVertex2f(playerBulletX[i] + 2.5f, playerBulletY[i] + 8.0f);
        glVertex2f(playerBulletX[i] - 2.5f, playerBulletY[i] + 8.0f);
    }
    glEnd();

    glColor3f(1.0f, 0.25f, 0.35f);
    glBegin(GL_QUADS);
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (!enemyBulletActive[i])
        {
            continue;
        }
        glVertex2f(enemyBulletX[i] - 3.5f, enemyBulletY[i] - 8.0f);
        glVertex2f(enemyBulletX[i] + 3.5f, enemyBulletY[i] - 8.0f);
        glVertex2f(enemyBulletX[i] + 3.5f, enemyBulletY[i] + 8.0f);
        glVertex2f(enemyBulletX[i] - 3.5f, enemyBulletY[i] + 8.0f);
    }
    glEnd();
}

void drawEnemyShip(int i)
{
    if (!enemyActive[i])
    {
        return;
    }

    glPushMatrix();
    glTranslatef(enemyX[i], enemyY[i], 0.0f);
    glScalef(enemyScale[i], enemyScale[i], 1.0f);

    // Swept dark-purple/crimson outer wings (pointing downward)
    glColor3f(0.32f, 0.12f, 0.28f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-10.0f, 14.0f);
    glVertex2f(-42.0f, 22.0f);
    glVertex2f(-14.0f, -12.0f);

    glVertex2f(10.0f, 14.0f);
    glVertex2f(42.0f, 22.0f);
    glVertex2f(14.0f, -12.0f);
    glEnd();

    // Inner wing accent panels
    glColor3f(0.75f, 0.18f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(-10.0f, 8.0f);
    glVertex2f(-28.0f, 14.0f);
    glVertex2f(-24.0f, 2.0f);
    glVertex2f(-10.0f, -4.0f);

    glVertex2f(10.0f, 8.0f);
    glVertex2f(28.0f, 14.0f);
    glVertex2f(24.0f, 2.0f);
    glVertex2f(10.0f, -4.0f);
    glEnd();

    // Main hull body (nose pointing down toward -Y)
    glColor3f(0.48f, 0.42f, 0.56f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, -34.0f);
    glVertex2f(-13.0f, -6.0f);
    glVertex2f(-10.0f, 20.0f);
    glVertex2f(10.0f, 20.0f);
    glVertex2f(13.0f, -6.0f);
    glEnd();

    // Glowing cockpit / sensor core
    glColor3f(0.95f, 0.75f, 0.15f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, -18.0f);
    glVertex2f(-6.0f, -4.0f);
    glVertex2f(6.0f, -4.0f);
    glEnd();

    // Rear thruster vents (at top +Y)
    glColor3f(1.0f, 0.35f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2f(-8.0f, 20.0f);
    glVertex2f(-3.0f, 20.0f);
    glVertex2f(-4.0f, 26.0f);
    glVertex2f(-7.0f, 26.0f);

    glVertex2f(3.0f, 20.0f);
    glVertex2f(8.0f, 20.0f);
    glVertex2f(7.0f, 26.0f);
    glVertex2f(4.0f, 26.0f);
    glEnd();

    glPopMatrix();
}

void drawEnemies()
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        drawEnemyShip(i);
    }
}

void animateEnemies()
{
    if (bossActive || bossWarningActive)
    {
        return;
    }

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!enemyActive[i])
        {
            continue;
        }

        enemyY[i] -= enemySpeedY[i];
        enemyPhase[i] += enemyDriftFreq[i];
        enemyX[i] += cosf(enemyPhase[i]) * (enemyDriftAmp[i] * 0.04f);

        // Keep enemy horizontally inside screen bounds
        if (enemyX[i] < 45.0f)
        {
            enemyX[i] = 45.0f;
        }
        if (enemyX[i] > WINDOW_WIDTH - 45.0f)
        {
            enemyX[i] = WINDOW_WIDTH - 45.0f;
        }

        // Respawn at top after passing bottom edge without awarding score
        if (enemyY[i] < -45.0f)
        {
            spawnEnemy(i);
        }
    }
}

void animateBoss()
{
    if (!bossActive)
    {
        return;
    }

    if (bossHitFlashTimer > 0)
    {
        bossHitFlashTimer--;
    }

    if (bossY > bossTargetY)
    {
        bossY -= 2.4f;
        if (bossY < bossTargetY)
        {
            bossY = bossTargetY;
        }
    }
    else
    {
        bossPhase += 0.022f;
        bossX = (WINDOW_WIDTH / 2.0f) + std::cos(bossPhase) * 230.0f;
    }
}

void drawBoss()
{
    if (!bossActive)
    {
        return;
    }

    bool flashing = (bossHitFlashTimer > 0);

    glPushMatrix();
    glTranslatef(bossX, bossY, 0.0f);

    // Outer dreadnought wings
    glColor3f(flashing ? 1.0f : 0.28f, flashing ? 0.5f : 0.08f, flashing ? 0.5f : 0.22f);
    glBegin(GL_POLYGON);
    glVertex2f(-120.0f, 25.0f);
    glVertex2f(-55.0f, 52.0f);
    glVertex2f(55.0f, 52.0f);
    glVertex2f(120.0f, 25.0f);
    glVertex2f(82.0f, -38.0f);
    glVertex2f(-82.0f, -38.0f);
    glEnd();

    // Central armored hull
    glColor3f(flashing ? 1.0f : 0.55f, flashing ? 0.7f : 0.20f, flashing ? 0.7f : 0.32f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, -68.0f);
    glVertex2f(-58.0f, -15.0f);
    glVertex2f(-42.0f, 44.0f);
    glVertex2f(42.0f, 44.0f);
    glVertex2f(58.0f, -15.0f);
    glEnd();

    // Glowing reactor core
    glColor3f(1.0f, 0.82f, 0.15f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, -38.0f);
    glVertex2f(-22.0f, 4.0f);
    glVertex2f(22.0f, 4.0f);
    glEnd();

    // Wing cannons
    glColor3f(0.85f, 0.88f, 0.94f);
    glBegin(GL_QUADS);
    glVertex2f(-88.0f, -54.0f);
    glVertex2f(-74.0f, -54.0f);
    glVertex2f(-74.0f, -10.0f);
    glVertex2f(-88.0f, -10.0f);

    glVertex2f(74.0f, -54.0f);
    glVertex2f(88.0f, -54.0f);
    glVertex2f(88.0f, -10.0f);
    glVertex2f(74.0f, -10.0f);
    glEnd();

    glPopMatrix();
}

void damagePlayer()
{
    playerHits++;
    hitFlashTimer = 10;

    if (lives > 0)
    {
        lives--;
    }

    if (lives <= 0)
    {
        lives = 0;
        gameOver = true;
    }
}

void handleBossDefeated()
{
    bossActive = false;
    score += BOSS_DEFEAT_BONUS;
    clearBullets();
    gameWon = true;
}

void checkCollisions()
{
    if (hitFlashTimer > 0)
    {
        hitFlashTimer--;
    }

    // Player bullets hitting enemies or boss
    for (int b = 0; b < MAX_PLAYER_BULLETS; b++)
    {
        if (!playerBulletActive[b])
        {
            continue;
        }

        if (bossActive)
        {
            float dx = playerBulletX[b] - bossX;
            float dy = playerBulletY[b] - bossY;
            float hitRadius = PLAYER_BULLET_HIT_RADIUS + BOSS_HIT_RADIUS;

            if ((dx * dx + dy * dy) <= (hitRadius * hitRadius))
            {
                playerBulletActive[b] = false;
                bossHp -= 10;
                bossHitFlashTimer = 4;
                score += 15;

                if (bossHp <= 0)
                {
                    bossHp = 0;
                    handleBossDefeated();
                    return;
                }
                continue;
            }
        }

        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (!enemyActive[i])
            {
                continue;
            }

            float dx = playerBulletX[b] - enemyX[i];
            float dy = playerBulletY[b] - enemyY[i];
            float hitRadius = PLAYER_BULLET_HIT_RADIUS + (BASE_ENEMY_HIT_RADIUS * enemyScale[i]);

            if ((dx * dx + dy * dy) <= (hitRadius * hitRadius))
            {
                playerBulletActive[b] = false;
                score += 10;
                spawnEnemy(i);
                break;
            }
        }
    }

    // Enemy ships colliding with player
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!enemyActive[i])
        {
            continue;
        }

        float dx = shipX - enemyX[i];
        float dy = shipY - enemyY[i];
        float hitRadius = PLAYER_HIT_RADIUS + (BASE_ENEMY_HIT_RADIUS * enemyScale[i]);

        if ((dx * dx + dy * dy) <= (hitRadius * hitRadius))
        {
            spawnEnemy(i);
            damagePlayer();
            if (gameOver)
            {
                return;
            }
        }
    }

    // Boss colliding with player
    if (bossActive)
    {
        float dx = shipX - bossX;
        float dy = shipY - bossY;
        float hitRadius = PLAYER_HIT_RADIUS + BOSS_HIT_RADIUS;

        if ((dx * dx + dy * dy) <= (hitRadius * hitRadius))
        {
            damagePlayer();
            if (gameOver)
            {
                return;
            }
        }
    }

    // Enemy/boss bullets hitting player
    for (int b = 0; b < MAX_ENEMY_BULLETS; b++)
    {
        if (!enemyBulletActive[b])
        {
            continue;
        }

        float dx = enemyBulletX[b] - shipX;
        float dy = enemyBulletY[b] - shipY;
        float hitRadius = ENEMY_BULLET_HIT_RADIUS + PLAYER_HIT_RADIUS;

        if ((dx * dx + dy * dy) <= (hitRadius * hitRadius))
        {
            enemyBulletActive[b] = false;
            damagePlayer();
            if (gameOver)
            {
                return;
            }
        }
    }
}

void initStars()
{
    std::srand((unsigned int)std::time(0));
    for (int i = 0; i < NUM_STARS; i++)
    {
        starX[i] = randomFloat(0.0f, (float)WINDOW_WIDTH);
        starY[i] = randomFloat(0.0f, (float)WINDOW_HEIGHT);
        starSpeed[i] = randomFloat(1.0f, 4.0f);
        starSize[i] = randomFloat(1.0f, 2.0f);
    }
}

void drawStars()
{
    for (int i = 0; i < NUM_STARS; i++)
    {
        if (starSpeed[i] > 3.0f)
        {
            glColor3f(1.0f, 1.0f, 1.0f);
        }
        else if (starSpeed[i] > 2.0f)
        {
            glColor3f(0.7f, 0.8f, 1.0f);
        }
        else
        {
            glColor3f(0.4f, 0.4f, 0.5f);
        }

        glPointSize(starSize[i]);
        glBegin(GL_POINTS);
        glVertex2f(starX[i], starY[i]);
        glEnd();
    }
}

void animateStars()
{
    for (int i = 0; i < NUM_STARS; i++)
    {
        starY[i] -= starSpeed[i];
        if (starY[i] < 0.0f)
        {
            starY[i] = (float)WINDOW_HEIGHT;
            starX[i] = randomFloat(0.0f, (float)WINDOW_WIDTH);
        }
    }
}

void drawPlayerShip()
{
    glPushMatrix();
    glTranslatef(shipX, shipY, 0.0f);

    bool flashing = (hitFlashTimer > 0);

    glColor3f(flashing ? 1.0f : 0.18f, flashing ? 0.2f : 0.25f, flashing ? 0.2f : 0.38f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-12.0f, 12.0f);
    glVertex2f(-48.0f, -22.0f);
    glVertex2f(-12.0f, -24.0f);

    glVertex2f(12.0f, 12.0f);
    glVertex2f(48.0f, -22.0f);
    glVertex2f(12.0f, -24.0f);
    glEnd();

    glColor3f(flashing ? 1.0f : 0.85f, flashing ? 0.4f : 0.22f, flashing ? 0.2f : 0.25f);
    glBegin(GL_POLYGON);
    glVertex2f(-10.0f, 5.0f);
    glVertex2f(-32.0f, -18.0f);
    glVertex2f(-32.0f, -24.0f);
    glVertex2f(-10.0f, -20.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(10.0f, 5.0f);
    glVertex2f(32.0f, -18.0f);
    glVertex2f(32.0f, -24.0f);
    glVertex2f(10.0f, -20.0f);
    glEnd();

    glColor3f(0.75f, 0.78f, 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(-46.0f, -24.0f);
    glVertex2f(-42.0f, -24.0f);
    glVertex2f(-42.0f, -6.0f);
    glVertex2f(-46.0f, -6.0f);

    glVertex2f(42.0f, -24.0f);
    glVertex2f(46.0f, -24.0f);
    glVertex2f(46.0f, -6.0f);
    glVertex2f(42.0f, -6.0f);
    glEnd();

    glColor3f(1.0f, 0.55f, 0.1f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-46.0f, -6.0f);
    glVertex2f(-42.0f, -6.0f);
    glVertex2f(-44.0f, 2.0f);

    glVertex2f(42.0f, -6.0f);
    glVertex2f(46.0f, -6.0f);
    glVertex2f(44.0f, 2.0f);
    glEnd();

    glColor3f(0.25f, 0.28f, 0.32f);
    glBegin(GL_QUADS);
    glVertex2f(-14.0f, -24.0f);
    glVertex2f(-5.0f, -24.0f);
    glVertex2f(-7.0f, -32.0f);
    glVertex2f(-12.0f, -32.0f);

    glVertex2f(5.0f, -24.0f);
    glVertex2f(14.0f, -24.0f);
    glVertex2f(12.0f, -32.0f);
    glVertex2f(7.0f, -32.0f);
    glEnd();

    glColor3f(flashing ? 1.0f : 0.90f, flashing ? 0.5f : 0.92f, flashing ? 0.5f : 0.96f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 42.0f);
    glVertex2f(-10.0f, 18.0f);
    glVertex2f(-14.0f, -24.0f);
    glVertex2f(14.0f, -24.0f);
    glVertex2f(10.0f, 18.0f);
    glEnd();

    glColor3f(0.85f, 0.22f, 0.25f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, 45.0f);
    glVertex2f(-5.0f, 28.0f);
    glVertex2f(5.0f, 28.0f);
    glEnd();

    glColor3f(0.35f, 0.45f, 0.62f);
    glBegin(GL_QUADS);
    glVertex2f(-8.0f, -4.0f);
    glVertex2f(-5.0f, -4.0f);
    glVertex2f(-7.0f, -22.0f);
    glVertex2f(-10.0f, -22.0f);

    glVertex2f(5.0f, -4.0f);
    glVertex2f(8.0f, -4.0f);
    glVertex2f(10.0f, -22.0f);
    glVertex2f(7.0f, -22.0f);
    glEnd();

    glPopMatrix();
}

void animatePlayerShip()
{
    if (keys['w'] || keys['W'])
    {
        shipY += shipSpeed;
    }
    if (keys['s'] || keys['S'])
    {
        shipY -= shipSpeed;
    }
    if (keys['a'] || keys['A'])
    {
        shipX -= shipSpeed;
    }
    if (keys['d'] || keys['D'])
    {
        shipX += shipSpeed;
    }

    if (shipX < 50.0f)
    {
        shipX = 50.0f;
    }
    if (shipX > WINDOW_WIDTH - 50.0f)
    {
        shipX = WINDOW_WIDTH - 50.0f;
    }
    if (shipY < 40.0f)
    {
        shipY = 40.0f;
    }
    if (shipY > WINDOW_HEIGHT - 50.0f)
    {
        shipY = WINDOW_HEIGHT - 50.0f;
    }
}

void drawBitmapText(float x, float y, void* font, const char* text)
{
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++)
    {
        glutBitmapCharacter(font, *c);
    }
}

void drawBossHealthBar()
{
    const float barWidth = 360.0f;
    const float barHeight = 16.0f;
    const float left = (WINDOW_WIDTH - barWidth) / 2.0f;
    const float top = WINDOW_HEIGHT - 24.0f;
    const float bottom = top - barHeight;
    float hpRatio = (float)bossHp / (float)BOSS_MAX_HP;
    if (hpRatio < 0.0f)
    {
        hpRatio = 0.0f;
    }

    glColor3f(0.16f, 0.08f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(left, top);
    glVertex2f(left + barWidth, top);
    glVertex2f(left + barWidth, bottom);
    glVertex2f(left, bottom);
    glEnd();

    glColor3f(0.95f, 0.22f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(left, top);
    glVertex2f(left + barWidth * hpRatio, top);
    glVertex2f(left + barWidth * hpRatio, bottom);
    glVertex2f(left, bottom);
    glEnd();

    glColor3f(1.0f, 0.85f, 0.88f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(left, top);
    glVertex2f(left + barWidth, top);
    glVertex2f(left + barWidth, bottom);
    glVertex2f(left, bottom);
    glEnd();

    drawBitmapText(left, top + 5.0f, GLUT_BITMAP_9_BY_15, "BOSS HP");
}

void drawEndBanner(const char* title, float titleR, float titleG, float titleB, float borderR, float borderG, float borderB)
{
    char buffer[128];

    glColor3f(0.08f, 0.08f, 0.14f);
    glBegin(GL_QUADS);
    glVertex2f(WINDOW_WIDTH / 2.0f - 220.0f, WINDOW_HEIGHT / 2.0f + 90.0f);
    glVertex2f(WINDOW_WIDTH / 2.0f + 220.0f, WINDOW_HEIGHT / 2.0f + 90.0f);
    glVertex2f(WINDOW_WIDTH / 2.0f + 220.0f, WINDOW_HEIGHT / 2.0f - 90.0f);
    glVertex2f(WINDOW_WIDTH / 2.0f - 220.0f, WINDOW_HEIGHT / 2.0f - 90.0f);
    glEnd();

    glColor3f(borderR, borderG, borderB);
    glBegin(GL_LINE_LOOP);
    glVertex2f(WINDOW_WIDTH / 2.0f - 220.0f, WINDOW_HEIGHT / 2.0f + 90.0f);
    glVertex2f(WINDOW_WIDTH / 2.0f + 220.0f, WINDOW_HEIGHT / 2.0f + 90.0f);
    glVertex2f(WINDOW_WIDTH / 2.0f + 220.0f, WINDOW_HEIGHT / 2.0f - 90.0f);
    glVertex2f(WINDOW_WIDTH / 2.0f - 220.0f, WINDOW_HEIGHT / 2.0f - 90.0f);
    glEnd();

    glColor3f(titleR, titleG, titleB);
    drawBitmapText(WINDOW_WIDTH / 2.0f - 78.0f, WINDOW_HEIGHT / 2.0f + 36.0f, GLUT_BITMAP_HELVETICA_18, title);

    glColor3f(1.0f, 1.0f, 1.0f);
    std::snprintf(buffer, sizeof(buffer), "FINAL SCORE: %d", score);
    drawBitmapText(WINDOW_WIDTH / 2.0f - 82.0f, WINDOW_HEIGHT / 2.0f - 4.0f, GLUT_BITMAP_9_BY_15, buffer);

    glColor3f(0.95f, 0.82f, 0.25f);
    drawBitmapText(WINDOW_WIDTH / 2.0f - 110.0f, WINDOW_HEIGHT / 2.0f - 46.0f, GLUT_BITMAP_9_BY_15, "PRESS [R] TO RESTART");
}

void drawHUD()
{
    char buffer[128];

    glColor3f(1.0f, 1.0f, 1.0f);
    std::snprintf(buffer, sizeof(buffer), "SCORE: %d", score);
    drawBitmapText(20.0f, (float)WINDOW_HEIGHT - 30.0f, GLUT_BITMAP_9_BY_15, buffer);

    if (lives <= 5)
    {
        glColor3f(1.0f, 0.3f, 0.3f);
    }
    else
    {
        glColor3f(0.4f, 0.95f, 0.6f);
    }
    std::snprintf(buffer, sizeof(buffer), "LIVES: %d", lives);
    drawBitmapText(20.0f, (float)WINDOW_HEIGHT - 52.0f, GLUT_BITMAP_9_BY_15, buffer);

    if (bossActive)
    {
        drawBossHealthBar();
    }
    else if (bossWarningActive && (bossWarningTimer / 12) % 2 == 0)
    {
        glColor3f(1.0f, 0.35f, 0.25f);
        drawBitmapText(WINDOW_WIDTH / 2.0f - 95.0f, WINDOW_HEIGHT / 2.0f + 90.0f, GLUT_BITMAP_HELVETICA_18, "WARNING: BOSS!");
    }

    if (gameOver)
    {
        drawEndBanner("GAME OVER", 1.0f, 0.25f, 0.3f, 0.95f, 0.25f, 0.35f);
    }
    else if (gameWon)
    {
        drawEndBanner("YOU WIN!", 0.35f, 1.0f, 0.65f, 0.35f, 0.95f, 0.70f);
    }
}

void keyDown(unsigned char key, int x, int y)
{
    keys[key] = true;

    if ((gameOver || gameWon) && (key == 'r' || key == 'R'))
    {
        resetGame();
    }
}

void keyUp(unsigned char key, int x, int y)
{
    keys[key] = false;
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawStars();
    drawBullets();
    drawEnemies();
    drawBoss();
    if (!gameOver && !gameWon)
    {
        drawPlayerShip();
    }
    drawHUD();

    glutSwapBuffers();
}

void timer(int value)
{
    animateStars();

    if (!gameOver && !gameWon)
    {
        updateBossEncounter();
        updateFiring();
        animateBullets();
        animateEnemies();
        animateBoss();
        animatePlayerShip();
        checkCollisions();
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void initOpenGL()
{
    glClearColor(0.03f, 0.03f, 0.08f, 1.0f);
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Space Shooter");

    initOpenGL();
    initStars();
    initEnemies();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}