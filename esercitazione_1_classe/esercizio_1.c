#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265358979323846

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Disegna il disco con gradiente
    glBegin(GL_TRIANGLE_FAN);

        // Centro: giallo
        glColor3f(1.0, 1.0, 0.0);
        glVertex2f(0.0, 0.0);

        // Bordo: aranacione
        glColor3f(1.0, 0.2, 0.0);

        for (int i = -60; i <= 60; i++)
        {
            float angle = 2 * PI * i / 360; // Converti gradi in radianti

            float x = 0.5 * cos(angle); //dato che il diametro ha lunghezza 1, il raggio è 0.5, quindi raggio per il coseno dell'angolo per ottenere la coordinata x
            float y = 0.5 * sin(angle); //dato che il diametro ha lunghezza 1, il raggio è 0.5, quindi raggio per il seno dell'angolo per ottenere la coordinata y

            glVertex2f(x, y);
        }

    glEnd();

    //glutSwapBuffers();
    glFinish();
}


int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow(argv[0]);
    glutDisplayFunc(display);
    glutMainLoop();
}