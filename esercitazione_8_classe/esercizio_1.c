
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

// 7 punti di controllo
GLfloat punti[4][3] = {
    {-4.0, -4.0, 0.0},  // P0
    {-2.0, 4.0, 0.0},  // P1
    {2.0, -4.0, 0.0},  // P2
    {4.0, 4.0, 0.0}   // P3
};

// Vettore dei nodi
GLfloat nodi[8] = {
    0.0, 0.0, 0.0, 0.0,
    1.0, 1.0, 1.0, 1.0
};


GLUnurbsObj *nurb;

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

    /* Poligono di controllo */
    glColor3f(0.0f, 0.0f, 1.0f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < 4; i++)
        glVertex3fv(punti[i]);
    glEnd();

    /* Punti di controllo */
    glColor3f(1.0f, 0.0f, 0.0f);
    glPointSize(8.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 4; i++)
        glVertex3fv(punti[i]);
    glEnd();

    /* Curva B-Spline */
    glColor3f(0.0f, 0.6f, 0.0f);
    glLineWidth(3.0f);

    gluBeginCurve(nurb);
    gluNurbsCurve(nurb, 8, nodi, 3, &punti[0][0], 4, GL_MAP1_VERTEX_3);
    gluEndCurve(nurb);

    glutSwapBuffers();
}

// Gestione della finestra
void reshape(int w, int h)
{
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(-7, 7, -7, 7, -1, 1);
    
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

    glutCreateWindow("Esercizio 1 - Curva NURBS");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}
