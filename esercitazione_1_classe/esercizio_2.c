#include <stdio.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265358979323846

int gradi = 120;

void drawText(float x, float y, char *text)
{
    //per mettere il colore del testo a bianco
    glColor3f(1.0, 1.0, 1.0);

    //serve per posizionare il testo nella finestra, specificando le coordinate x e y in cui iniziare a disegnare il testo. In questo caso, x e y sono le coordinate normalizzate della finestra OpenGL, dove (0,0) è il centro della finestra.
    glRasterPos2f(x, y);

    for (int i = 0; text[i] != '\0'; i++)
    {
        //serve per disegnare ogni carattere della stringa text. GLUT_BITMAP_HELVETICA_18 è il font utilizzato, e text[i] è il carattere corrente da disegnare.
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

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

        for (int i = -gradi / 2; i <= gradi / 2; i++)
        {
            float angle = 2 * PI * i / 360; // Converti gradi in radianti

            float x = 0.5 * cos(angle); //dato che il diametro ha lunghezza 1, il raggio è 0.5, quindi raggio per il coseno dell'angolo per ottenere la coordinata x
            float y = 0.5 * sin(angle); //dato che il diametro ha lunghezza 1, il raggio è 0.5, quindi raggio per il seno dell'angolo per ottenere la coordinata y

            glVertex2f(x, y);
        }

    glEnd();

    char testo[20];

    //sprintf serve per formattare una stringa e memorizzarla in un array di caratteri.
    sprintf(testo, "Gradi: %d", gradi);

    drawText(0.55, 0.85, testo);

    //glutSwapBuffers();
    glFinish();
}

void keyboard(int key, int x, int y)
{
    if (key == GLUT_KEY_RIGHT)
    {
        gradi+=10;

        if (gradi >= 180)
            gradi = 180;
    }

    if (key == GLUT_KEY_LEFT)
    {
        gradi-=10;

        if (gradi <= 30)
            gradi = 30;
    }

    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowSize(500, 500);

    glutCreateWindow( argv[0] );

    glutDisplayFunc(display);
    glutSpecialFunc(keyboard);

    glutMainLoop();
}