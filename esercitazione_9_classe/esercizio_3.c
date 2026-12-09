#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

// 4x4 punti di controllo
GLfloat cp[4][4][3] = {
    {{-3, -3, -3}, {-3, -1, -3}, {-3,  1, -3}, {-3,  3, -3}},
    {{-1, -3, -3}, {-1, -1,  3}, {-1,  1,  3}, {-1,  3, -3}},
    {{ 1, -3, -3}, { 1, -1,  3}, { 1,  1,  3}, { 1,  3, -3}},
    {{ 3, -3, -3}, { 3, -1,  3}, { 3,  1,  3}, { 3,  3, -3}}
};

// Vettori dei nodi
GLfloat U[9] = {
    0, 0, 0, 0,
    0.5,
    1, 1, 1, 1
};

GLfloat V[8] = {
    0, 0, 0, 0,
    1, 1, 1, 1
};

GLUnurbsObj *nurb;

// Gestione degli errori
void errorCallback(GLenum errorCode)
{
    const GLubyte *es;

    es = gluErrorString(errorCode);

    fprintf(stderr, "Errore NURBS: %s\n", es);
}

// Inizializzazione
void init()
{
    glClearColor(1, 1, 1, 1);

    glEnable(GL_DEPTH_TEST);

    
    // Generazione automatica delle normali
    glEnable(GL_AUTO_NORMAL);

    // Illuminazione
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Creazione dell'oggetto NURBS
    nurb = gluNewNurbsRenderer();

    // Gestione degli errori
    gluNurbsCallback(nurb, GLU_ERROR,
                     (void (*)()) errorCallback);

    // Impostazione del campionamento
    gluNurbsProperty(nurb, GLU_U_STEP, 30);
    gluNurbsProperty(nurb, GLU_V_STEP, 30);

    gluNurbsProperty(nurb, GLU_SAMPLING_METHOD,
                     GLU_DOMAIN_DISTANCE);

    // Visualizzazione con poligoni pieni
    gluNurbsProperty(nurb, GLU_DISPLAY_MODE, GLU_FILL);
}

// Disegno
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        8.0, 7.0, 12.0,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0
    );

    // Inizio della superficie B-Spline
    gluBeginSurface(nurb);

    gluNurbsSurface(
        nurb,
        9, U,
        8, V,
        4 * 3, 3,
        &cp[0][0][0],
        4, 4,
        GL_MAP2_VERTEX_3
    );

    // Fine della superficie
    gluEndSurface(nurb);

    glutSwapBuffers();
}

// Gestione della tastiera
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case '+':
            cp[0][1][2] += 0.25;
            break;

        case '-':
            cp[0][1][2] -= 0.25;
            break;
    }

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

    glutCreateWindow("Esercizio 3 - Superficie B-Spline");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
