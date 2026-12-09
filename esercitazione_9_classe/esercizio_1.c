//non va bene più glOrtho, ma devi usare gluPerspective oppure glFrustum

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

// 16 punti di controllo
GLfloat ctrlpoints[4][4][3] = {
    {{0, 0, 0}, {1, 0, 0.5}, {2, 0, 1},   {3, 0, 0}},
    {{0, 1, 0}, {1, 1, 3},   {2, 1, 3},   {3, 1, 0}},
    {{0, 2, 0}, {1, 2, 3},   {2, 2, 3},   {3, 2, 0}},
    {{0, 3, 0}, {1, 3, 1},   {2, 3, 0.5}, {3, 3, 0}}
};

int modalita = GL_FILL;

void aggiornaSuperficie()
{
    glMap2f(
        GL_MAP2_VERTEX_3,
        0.0, 1.0, 3, 4,
        0.0, 1.0, 12, 4,
        &ctrlpoints[0][0][0]
    );
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 'p':
            modalita = GL_POINT;
            break;

        case 'l':
            modalita = GL_LINE;
            break;

        case 'f':
            modalita = GL_FILL;
            break;

        case '+':
            ctrlpoints[1][1][2] += 0.25;
            break;

        case '-':
            ctrlpoints[1][1][2] -= 0.25;
            break;
    }

    aggiornaSuperficie();

    glutPostRedisplay();
}

// Inizializzazione
void init()
{
    // Sfondo nero
    glClearColor(0.0, 0.0, 0.0, 1.0);

    // Definizione della superficie di Bezier
    glMap2f(
        GL_MAP2_VERTEX_3,
        0.0, 1.0, 3, 4,
        0.0, 1.0, 12, 4,
        &ctrlpoints[0][0][0]
    );

    if (modalita == GL_FILL)
    {
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
    }
    else
    {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
    }

    // Abilitazione del valutatore
    glEnable(GL_MAP2_VERTEX_3);

    // Calcolo automatico delle normali
    glEnable(GL_AUTO_NORMAL);

    // Impostazione del campionamento
    glMapGrid2f(30, 0.0, 1.0, 30, 0.0, 1.0);

    // Buffer di profondita
    glEnable(GL_DEPTH_TEST);
}

// Disegno
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        6.0, -8.0, 7.0,  // Posizione osservatore
        0.0, 0.0, 0.0,   // Punto osservato
        0.0, 0.0, 1.0   // Direzione verso l'alto
    );

    glEvalMesh2(modalita, 0, 30, 0, 30);
    glutSwapBuffers();
}

// Gestione della finestra
void reshape(int w, int h)
{
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(60, (float)w / h, 1, 30);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Esercizio 1 - Superficie Bezier");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}
