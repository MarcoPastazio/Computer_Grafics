#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

// 4x4 punti di controllo
GLfloat ctrlpoints[4][4][3] = {
    {{0, 0, 0}, {1, 0, 0.5}, {2, 0, 1},   {3, 0, 0}},
    {{0, 1, 0}, {1, 1, 3},   {2, 1, 3},   {3, 1, 0}},
    {{0, 2, 0}, {1, 2, 3},   {2, 2, 3},   {3, 2, 0}},
    {{0, 3, 0}, {1, 3, 1},   {2, 3, 0.5}, {3, 3, 0}}
};

// Matrice dei pesi
GLfloat pesi[4][4] = {
    {1, 0.5, 0.5, 1},
    {1, 0.5, 0.5, 1},
    {1, 0.5, 0.5, 1},
    {1, 0.5, 0.5, 1}
};

// Punti di controllo in coordinate omogenee
GLfloat cw[4][4][4];

// Modalita di visualizzazione
int modalita = GL_FILL;


// Aggiornamento delle coordinate omogenee
void aggiornaSuperficie()
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            cw[i][j][0] = ctrlpoints[i][j][0] * pesi[i][j];
            cw[i][j][1] = ctrlpoints[i][j][1] * pesi[i][j];
            cw[i][j][2] = ctrlpoints[i][j][2] * pesi[i][j];
            cw[i][j][3] = pesi[i][j];
        }
    }

    // Aggiornamento della superficie razionale
    glMap2f(GL_MAP2_VERTEX_4,
            0, 1, 4, 4,
            0, 1, 16, 4,
            &cw[0][0][0]);
}


// Inizializzazione
void init()
{
    glClearColor(0, 0, 0, 1);

    // Calcolo delle coordinate omogenee
    aggiornaSuperficie();

    // Definizione della superficie razionale
    glMap2f(GL_MAP2_VERTEX_4,
            0, 1, 4, 4,
            0, 1, 16, 4,
            &cw[0][0][0]);

    // Abilitazione del valutatore
    glEnable(GL_MAP2_VERTEX_4);

    // Calcolo automatico delle normali
    glEnable(GL_AUTO_NORMAL);

    // Griglia di campionamento
    glMapGrid2f(30, 0, 1, 30, 0, 1);

    glEnable(GL_DEPTH_TEST);

    // Illuminazione
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
}

//Disegno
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


// Gestione della tastiera
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case '1':
            pesi[1][1] = 0.25;
            break;

        case '2':
            pesi[1][1] = 1.0;
            break;

        case '3':
            pesi[1][1] = 4.0;
            break;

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

    glutCreateWindow("Esercizio 2 - Bezier razionale");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
