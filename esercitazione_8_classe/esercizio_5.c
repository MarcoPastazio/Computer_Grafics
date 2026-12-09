
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

// 7 punti di controllo
GLfloat punti[7][3] = {
    {1.0, 2.0, 0.0},  // P0
    {1.0, 3.0, 0.0},  // P1
    {3.0, 3.0, 0.0},  // P2
    {3.0, 2.0, 0.0},  // P3
    {3.0, 1.0, 0.0},  // P4
    {1.0, 1.0, 0.0},  // P5
    {1.0, 2.0, 0.0}   // P6 = P0
};

// Pesi presi dalla slide
GLfloat pesi[7] = {
    1.0, 0.5, 0.5, 1.0, 0.5, 0.5, 1.0
};

// Vettore dei nodi
GLfloat nodi[10] = {
    0.0, 0.0, 0.0,
    0.25,
    0.5, 0.5,
    0.75,
    1.0, 1.0, 1.0
};

// Coordinate omogenee
GLfloat puntiOmogenei[7][4];

GLUnurbsObj *nurb;

// Trasformazione dei punti in coordinate omogenee
void calcolaPuntiOmogenei()
{
    for (int i = 0; i < 7; i++) {
        puntiOmogenei[i][0] = punti[i][0] * pesi[i];
        puntiOmogenei[i][1] = punti[i][1] * pesi[i];
        puntiOmogenei[i][2] = punti[i][2] * pesi[i];
        puntiOmogenei[i][3] = pesi[i];
    }
}

// Gestione degli errori
void CALLBACK nurbsError(GLenum errorCode)
{
    const GLubyte *errore;

    errore = gluErrorString(errorCode);

    fprintf(stderr, "Errore NURBS: %s\n", errore);

    exit(1);
}

// Inizializzazione
void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);

    calcolaPuntiOmogenei();

    // Creazione dell'oggetto NURBS
    nurb = gluNewNurbsRenderer();

    // Associazione della funzione per gli errori
    gluNurbsCallback(
        nurb,
        GLU_ERROR,
        (void (CALLBACK *)())nurbsError
    );

    // Impostazione del campionamento
    gluNurbsProperty(nurb, GLU_U_STEP, 50);

    gluNurbsProperty(
        nurb,
        GLU_SAMPLING_METHOD,
        GLU_DOMAIN_DISTANCE
    );
}

// Disegno
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glColor3f(0.0, 0.0, 1.0);

    // Inizio della curva
    gluBeginCurve(nurb);

        gluNurbsCurve(
            nurb,
            10,                    // Numero nodi
            nodi,                  // Vettore dei nodi
            4,                     // Stride
            &puntiOmogenei[0][0],  // Punti omogenei
            3,                     // Ordine = grado + 1
            GL_MAP1_VERTEX_4
        );

    // Fine della curva
    gluEndCurve(nurb);

    glFlush();
}

// Gestione della finestra
void reshape(int w, int h)
{
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0.0, 4.0, 0.0, 4.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Circonferenza NURBS");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}
