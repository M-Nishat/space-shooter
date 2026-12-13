#include <windows.h>
#include <GL/glut.h>
#include <cstdlib>
#include <ctime>
#include <cmath>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int NUM_STARS = 100;
const int MAX_ENEMIES = 6;

float shipX = WINDOW_WIDTH / 2.0f;
float shipY = 100.0f;
float shipSpeed = 6.0f;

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
bool enemyActive[MAX_ENEMIES];

void spawnEnemy(int i)
{
    enemyX[i] = 60.0f + (float)(rand() % (WINDOW_WIDTH - 120));
    enemyY[i] = (float)WINDOW_HEIGHT + 40.0f + (float)(rand() % 180);
    enemySpeedY[i] = 2.0f + (float)(rand() % 3) + (rand() % 10) * 0.1f;
    enemyDriftAmp[i] = 15.0f + (float)(rand() % 35);
    enemyDriftFreq[i] = 0.02f + (float)(rand() % 20) * 0.001f;
    enemyPhase[i] = (float)(rand() % 100) * 0.1f;
    enemyScale[i] = 0.85f + (float)(rand() % 4) * 0.1f;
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

        // Respawn at top after passing bottom edge
        if (enemyY[i] < -45.0f)
        {
            spawnEnemy(i);
        }
    }
}

void initStars()
{
    srand((unsigned int)time(0));
    for (int i = 0; i < NUM_STARS; i++)
    {
        starX[i] = (float)(rand() % WINDOW_WIDTH);
        starY[i] = (float)(rand() % WINDOW_HEIGHT);
        starSpeed[i] = 1.0f + (float)(rand() % 4);
        starSize[i] = 1.0f + (float)(rand() % 2);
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
            starX[i] = (float)(rand() % WINDOW_WIDTH);
        }
    }
}

void drawPlayerShip()
{
    glPushMatrix();
    glTranslatef(shipX, shipY, 0.0f);

    glColor3f(0.18f, 0.25f, 0.38f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-12.0f, 12.0f);
    glVertex2f(-48.0f, -22.0f);
    glVertex2f(-12.0f, -24.0f);

    glVertex2f(12.0f, 12.0f);
    glVertex2f(48.0f, -22.0f);
    glVertex2f(12.0f, -24.0f);
    glEnd();

    glColor3f(0.85f, 0.22f, 0.25f);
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

    glColor3f(0.90f, 0.92f, 0.96f);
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

void keyDown(unsigned char key, int x, int y)
{
    keys[key] = true;
}

void keyUp(unsigned char key, int x, int y)
{
    keys[key] = false;
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawStars();
    drawEnemies();
    drawPlayerShip();

    glutSwapBuffers();
}

void timer(int value)
{
    animateStars();
    animateEnemies();
    animatePlayerShip();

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