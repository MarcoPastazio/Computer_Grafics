#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265358979323846

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Disegna il disco con gradiente
    glBegin(GL_TRIANGLE_FAN);

        // Centro: bianco
        glColor3f(1.0, 1.0, 1.0);
        glVertex2f(0.0, 0.0);

        // Bordo: azzurro
        glColor3f(0.0, 0.7, 1.0);
        glVertex2f(0.0, 0.0);

        for (int i = 0; i <= 360; i++) {
            float angle = 2.0 * PI * i / 360.0;

            float x = 0.5 * cos(angle);
            float y = 0.5 * sin(angle);

            glVertex2f(x, y);
        }

    glEnd();

    glBegin(GL_TRIANGLE_FAN);

        glColor3f(0.0, 0.0, 0.0);

        for (int i = 0; i <= 360; i++) {
            float angle = 2.0 * PI * i / 360.0;

            float x = 0.42 * cos(angle) + 0.2;
            float y = 0.42 * sin(angle);

            glVertex2f(x, y);
    
        }
    glEnd();

    glFinish();
}


int main(int argc, char **argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);

    glutCreateWindow(argv[0]);


    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}