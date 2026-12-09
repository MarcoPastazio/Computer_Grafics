#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265

//coordinate del mouse
int oldX = 0;
int oldY = 0;
int pressedButton = -1;
float angoloPrecedente = 0.0;
int centroX = 300;
int centroY = 300;

// Disegna una freccia con la punta nell'origine
void drawArrow()
{
    glBegin(GL_TRIANGLE_FAN);

        // Centro della figura
        glVertex2f(0.0, 0.0);

        // Contorno della freccia
        glVertex2f(-0.70,  0.10);
        glVertex2f(-0.70, -0.10);
        glVertex2f(-0.25, -0.10);
        glVertex2f(-0.25, -0.25);
        glVertex2f( 0.00,  0.00);
        glVertex2f(-0.25,  0.25);
        glVertex2f(-0.25,  0.10);
        glVertex2f(-0.70,  0.10);

    glEnd();
}


// Visualizzazione
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0, 1.0, 1.0);

    //per evitare problemi di buffer, dichiaro le varie trasformazioni di modellazione solo una volta, e non dentro la funzione di disegno, facendo così se devo chiamare ad esempio una traslazione, uso solo glTranslatef() e non tocco le altre due funzioni di modellazione, che rimangono invariate

    drawArrow();

    glFlush();
}

// Gestione dei click
void mouse(int button, int state, int x, int y)
{
    if (state == GLUT_DOWN)
    {
        pressedButton = button;

        oldX = x;
        oldY = y;
    }
    else if (state == GLUT_UP)
    {
        pressedButton = -1;
    }
}

void mouseMotion(int x, int y)
{
    int dx = x - oldX;
    int dy = y - oldY;

    // Tasto sinistro: traslazione
    if (pressedButton == GLUT_LEFT_BUTTON)
    {
        glTranslatef(dx * 0.003, -dy * 0.003, 0.0);
    }

    // Tasto destro: rotazione
    else if (pressedButton == GLUT_RIGHT_BUTTON)
    {
        // Calcolo l'angolo della posizione precedente del mouse rispetto al centro
        float angoloPrecedente = atan2(centroY - oldY, oldX - centroX);

        // Calcolo l'angolo della posizione attuale del mouse rispetto al centro
        float angoloAttuale = atan2(centroY - y, x - centroX);

        // Calcolo la variazione dell'angolo tra le due posizioni del mouse
        float deltaAngolo = angoloAttuale - angoloPrecedente;

        // Converto la variazione da radianti a gradi e ruoto attorno all'asse Z
        glRotatef(deltaAngolo * 180.0 / PI, 0.0, 0.0, 1.0);
    }

    // Tasto centrale: scaling
    else if (pressedButton == GLUT_MIDDLE_BUTTON)
    {
        if (dy < 0)
            glScalef(1.1, 1.1, 1.0);
        else if (dy > 0)
            glScalef(0.9, 0.9, 1.0);
    }

    oldX = x;
    oldY = y;

    glutPostRedisplay();
}


// Main
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow(argv[0]);

    // Sfondo nero
    glClearColor(0.0, 0.0, 0.0, 1.0);

    // Callback
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotion);

    glutMainLoop();

    return 0;
}