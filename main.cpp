#include <windows.h>
#include <GL/glut.h>
 
void display() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);


    glutSwapBuffers();

}
 
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowPosition(430, 95);
    glutInitWindowSize(700, 700);
    glutCreateWindow("Space Shooter");
    glutDisplayFunc(display);
    glutMainLoop();
}
 