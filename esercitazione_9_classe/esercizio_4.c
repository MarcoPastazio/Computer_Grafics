#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

GLfloat cp[4][4][3] = {
    {{-3, -3, -3}, {-3, -1, -3}, {-3,  1, -3}, {-3,  3, -3}},
    {{-1, -3, -3}, {-1, -1,  3}, {-1,  1,  3}, {-1,  3, -3}},
    {{ 1, -3, -3}, { 1, -1,  3}, { 1,  1,  3}, { 1,  3, -3}},
    {{ 3, -3, -3}, { 3, -1,  3}, { 3,  1,  3}, { 3,  3, -3}}
};

// Vettori dei nodi
GLfloat U[8] = {
    0, 0, 0, 0,
    1, 1, 1, 1
};

GLfloat V[8] = {
    0, 0, 0, 0,
    1, 1, 1, 1
};

// Pesi
GLfloat pesi[4][4] = {
    {1, 0.5, 0.5, 1},
    {1, 0.5, 0.5, 1},
    {1, 0.5, 0.5, 1},
    {1, 0.5, 0.5, 1}
};

// Coordinate omogenee
GLfloat cw[4][4][4];

// Vettore dei nodi
GLfloat nodi[8] = {
    0, 0, 0, 0,
    1, 1, 1, 1
};

GLUnurbsObj *nurb;

// Aggiornamento coordinate omogenee
void aggiornaSuperficie()
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            cw[i][j][0] = cp[i][j][0] * pesi[i][j];
            cw[i][j][1] = cp[i][j][1] * pesi[i][j];
            cw[i][j][2] = cp[i][j][2] * pesi[i][j];
            cw[i][j][3] = pesi[i][j];

        }
    }
}

// Gestione errori
void errorCallback(GLenum errorCode)
{
    const GLubyte *estring;

    estring = gluErrorString(errorCode);
    fprintf(stderr, "Errore NURBS: %s\n", estring);
}

// Inizializzazione
void init()
{
    glClearColor(1, 1, 1, 1);

    glEnable(GL_DEPTH_TEST);

    
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_AUTO_NORMAL);

    // Calcolo delle coordinate omogenee
    aggiornaSuperficie();

    // Creazione renderer NURBS
    nurb = gluNewNurbsRenderer();

    gluNurbsCallback(nurb, GLU_ERROR,
                     (void (*)()) errorCallback);

    gluNurbsProperty(nurb, GLU_U_STEP, 30);
    gluNurbsProperty(nurb, GLU_V_STEP, 30);

    gluNurbsProperty(nurb, GLU_SAMPLING_METHOD,
                     GLU_DOMAIN_DISTANCE);

    gluNurbsProperty(nurb, GLU_DISPLAY_MODE, GLU_FILL);
}

// Disegno
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        10.0, 9.0, 15.0,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0
    );

    gluBeginSurface(nurb);

    gluNurbsSurface(
        nurb,
        8, U,
        8, V,
        4*4, 4,
        &cw[0][0][0],
        4, 4,
        GL_MAP2_VERTEX_4
    );

    gluEndSurface(nurb);

    glutSwapBuffers();
}

// Gestione tastiera
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case '1':
            pesi[0][1] = 0.25;
            break;

        case '2':
            pesi[0][1] = 1.0;
            break;

        case '3':
            pesi[0][1] = 4.0;
            break;
        case '+':
            cp[0][1][2] += 0.25;
            break;

        case '-':
            cp[0][1][2] -= 0.25;
            break;
    }

    // Aggiornamento coordinate omogenee
    aggiornaSuperficie();

    glutPostRedisplay();
}

// Gestione finestra
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(60, (float)w / h, 1, 50);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH
    );

    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Esercizio 4 - Superficie NURBS");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
