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
const int MAX_ENEMY_BULLETS = 36;
const int DEFAULT_LIVES = 10;
const int PLAYER_FIRE_COOLDOWN = 10;
const float PLAYER_HIT_RADIUS = 22.0f;
const float BASE_ENEMY_HIT_RADIUS = 24.0f;
const float PLAYER_BULLET_SPEED = 11.0f;
const float ENEMY_BULLET_SPEED = 6.0f;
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

    for (int i = 0; i < 256; i++)
    {
        keys[i] = false;
    }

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

void spawnEnemyBullet(float x, float y)
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        if (!enemyBulletActive[i])
        {
            enemyBulletX[i] = x;
            enemyBulletY[i] = y;
            enemyBulletActive[i] = true;
            return;
        }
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

        enemyBulletY[i] -= ENEMY_BULLET_SPEED;
        if (enemyBulletY[i] < -20.0f)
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
        glVertex2f(enemyBulletX[i] - 3.0f, enemyBulletY[i] - 8.0f);
        glVertex2f(enemyBulletX[i] + 3.0f, enemyBulletY[i] - 8.0f);
        glVertex2f(enemyBulletX[i] + 3.0f, enemyBulletY[i] + 8.0f);
        glVertex2f(enemyBulletX[i] - 3.0f, enemyBulletY[i] + 8.0f);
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

void checkCollisions()
{
    if (hitFlashTimer > 0)
    {
        hitFlashTimer--;
    }

    // Player bullets hitting enemies -> increase score and respawn enemy
    for (int b = 0; b < MAX_PLAYER_BULLETS; b++)
    {
        if (!playerBulletActive[b])
        {
            continue;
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

    // Enemy ships colliding with player -> decrease life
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

    // Enemy bullets hitting player -> decrease life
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

    if (gameOver)
    {
        // Dark translucent backdrop box
        glColor3f(0.08f, 0.08f, 0.14f);
        glBegin(GL_QUADS);
        glVertex2f(WINDOW_WIDTH / 2.0f - 210.0f, WINDOW_HEIGHT / 2.0f + 85.0f);
        glVertex2f(WINDOW_WIDTH / 2.0f + 210.0f, WINDOW_HEIGHT / 2.0f + 85.0f);
        glVertex2f(WINDOW_WIDTH / 2.0f + 210.0f, WINDOW_HEIGHT / 2.0f - 85.0f);
        glVertex2f(WINDOW_WIDTH / 2.0f - 210.0f, WINDOW_HEIGHT / 2.0f - 85.0f);
        glEnd();

        // Border frame
        glColor3f(0.95f, 0.25f, 0.35f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(WINDOW_WIDTH / 2.0f - 210.0f, WINDOW_HEIGHT / 2.0f + 85.0f);
        glVertex2f(WINDOW_WIDTH / 2.0f + 210.0f, WINDOW_HEIGHT / 2.0f + 85.0f);
        glVertex2f(WINDOW_WIDTH / 2.0f + 210.0f, WINDOW_HEIGHT / 2.0f - 85.0f);
        glVertex2f(WINDOW_WIDTH / 2.0f - 210.0f, WINDOW_HEIGHT / 2.0f - 85.0f);
        glEnd();

        glColor3f(1.0f, 0.25f, 0.3f);
        drawBitmapText(WINDOW_WIDTH / 2.0f - 62.0f, WINDOW_HEIGHT / 2.0f + 35.0f, GLUT_BITMAP_HELVETICA_18, "GAME OVER");

        glColor3f(1.0f, 1.0f, 1.0f);
        std::snprintf(buffer, sizeof(buffer), "FINAL SCORE: %d", score);
        drawBitmapText(WINDOW_WIDTH / 2.0f - 82.0f, WINDOW_HEIGHT / 2.0f - 2.0f, GLUT_BITMAP_9_BY_15, buffer);

        glColor3f(0.95f, 0.82f, 0.25f);
        drawBitmapText(WINDOW_WIDTH / 2.0f - 108.0f, WINDOW_HEIGHT / 2.0f - 42.0f, GLUT_BITMAP_9_BY_15, "PRESS [R] TO RESTART");
    }
}

void keyDown(unsigned char key, int x, int y)
{
    keys[key] = true;

    if (gameOver && (key == 'r' || key == 'R'))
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
    if (!gameOver)
    {
        drawPlayerShip();
    }
    drawHUD();

    glutSwapBuffers();
}

void timer(int value)
{
    animateStars();

    if (!gameOver)
    {
        updateFiring();
        animateBullets();
        animateEnemies();
        animatePlayerShip();
        checkCollisions();
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void initOpenGL()
{
    glClearColor(0.03f, 0.03f, 0.08f, 1.0f);
    //glMatrixMode(GL_PROJECTION);
    //glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    //glMatrixMode(GL_MODELVIEW);
    //glLoadIdentity();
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