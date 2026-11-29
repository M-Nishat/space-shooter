#include <windows.h>

#include <GL/glut.h>
 
void display()

{

    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_TRIANGLES);

        glColor3f(1.0f, 0.0f, 0.0f);

        glVertex2f(-0.5f, -0.5f);

        glVertex2f(0.0f, 0.5f);

        glVertex2f(0.5f, -0.5f);

    glEnd();
 
    glFlush();

}
 
int main(int argc, char** argv)

{

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowPosition(400, 100);

    glutInitWindowSize(700, 600);

    glutCreateWindow("Superstar");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glutDisplayFunc(display);

    glutMainLoop();

}
 