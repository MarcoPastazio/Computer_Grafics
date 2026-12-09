
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

// 6 punti di controllo
GLfloat punti[6][4] = {
    {-4.0,  0.0, 0.0, 1.0},  // P0
    {-3.0,  3.0, 0.0, 1.0},  // P1
    {-1.0, -2.0, 0.0, 1.0},  // P2
    { 1.0,  3.0, 0.0, 1.0},  // P3
    { 3.0, -2.0, 0.0, 1.0},  // P4
    { 4.0,  0.0, 0.0, 1.0}   // P5
};

// Primo vettore di nodi: A
GLfloat nodiA[10] = {
    0.0, 0.0, 0.0, 0.0,
    1.0, 2.0,
    3.0, 3.0, 3.0, 3.0
};

// Secondo vettore di nodi: B
GLfloat nodiB[10] = {
    0.0, 0.0, 0.0, 0.0,
    0.5, 2.5,
    3.0, 3.0, 3.0, 3.0
};

// Puntatore al vettore di nodi attualmente selezionato
GLfloat *nodiAttuali = nodiA;

GLUnurbsObj *nurb;


// Disegno della curva B-Spline
void creazioneCurvaBSpline(GLfloat *nodi)
{
    glColor3f(0.0f, 0.6f, 0.0f);
    glLineWidth(3.0f);

    gluBeginCurve(nurb);

    gluNurbsCurve(
        nurb,
        10,
        nodi,
        4,
        &punti[0][0],
        4,
        GL_MAP1_VERTEX_4
    );

    gluEndCurve(nurb);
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
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Poligono di controllo
    glColor3f(0.0f, 0.0f, 1.0f);
    glLineWidth(1.5f);

    glBegin(GL_LINE_STRIP);

    for (int i = 0; i < 6; i++)
        glVertex3fv(punti[i]);

    glEnd();


    // Punti di controllo
    glColor3f(1.0f, 0.0f, 0.0f);
    glPointSize(8.0f);

    glBegin(GL_POINTS);

    for (int i = 0; i < 6; i++)
        glVertex3fv(punti[i]);

    glEnd();


    // Curva B-Spline con il vettore selezionato
    creazioneCurvaBSpline(nodiAttuali);

    glutSwapBuffers();
}


// Gestione della finestra
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(-7, 7, -7, 7, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// Gestione della tastiera
void tastiera(unsigned char tasto, int x, int y)
{
    switch (tasto)
    {
        case 'a':
        case 'A':
            // Seleziono il vettore A
            nodiAttuali = nodiA;
            break;

        case 'b':
        case 'B':
            // Seleziono il vettore B
            nodiAttuali = nodiB;
            break;

        case 27: // ESC
            gluDeleteNurbsRenderer(nurb);
            exit(0);
            break;
    }

    glutPostRedisplay();
}


// Main
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Esercizio 4 - Curva NURBS");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(tastiera);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}
