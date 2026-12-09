#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

// Punti di controllo della superficie
GLfloat ctlpoints[4][4][3] = {
    {
        {-3, -3, -3}, {-3, -1, -3},
        {-3,  1, -3}, {-3,  3, -3}
    },
    {
        {-1, -3, -3}, {-1, -1,  3},
        {-1,  1,  3}, {-1,  3, -3}
    },
    {
        { 1, -3, -3}, { 1, -1,  3},
        { 1,  1,  3}, { 1,  3, -3}
    },
    {
        { 3, -3, -3}, { 3, -1, -3},
        { 3,  1, -3}, { 3,  3, -3}
    }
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


GLfloat V[8] = {
    0, 0, 0, 0,
    1, 1, 1, 1
};

// Vettore dei nodi del foro curvo
GLfloat trimKnots[10] = {
    0, 0, 0,
    0.25, 0.5, 0.5, 0.75,
    1, 1, 1
};

// Contorno esterno
GLfloat E[5][2] = {
    {0, 0},
    {1, 0},
    {1, 1},
    {0, 1},
    {0, 0}
};

// Contorno interno quadrato
GLfloat P[5][2] = {
    {0.3, 0.3},
    {0.3, 0.7},
    {0.7, 0.7},
    {0.7, 0.3},
    {0.3, 0.3}
};

// Contorno interno curvo
GLfloat Pcurva[7][2] = {
    {0.3, 0.5},
    {0.3, 0.8},
    {0.6, 0.8},
    {0.6, 0.5},
    {0.6, 0.2},
    {0.3, 0.2},
    {0.3, 0.5}
};

GLUnurbsObj *nurb;

// 1 = senza foro
// 2 = foro quadrato
// 3 = foro curvo
int tipoForo = 1;

// Modalità di visualizzazione
int modalitaVisualizzazione = GLU_FILL;


// Gestione errori
void errorCallback(GLenum errorCode) {
    const GLubyte *estring;

    estring = gluErrorString(errorCode);

    fprintf(stderr, "Errore NURBS: %s\n", estring);
}


void init() {

    glClearColor(1, 1, 1, 1);

    glEnable(GL_DEPTH_TEST);

    
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_AUTO_NORMAL);

    // Calcolo coordinate omogenee
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            cw[i][j][0] = ctlpoints[i][j][0] * pesi[i][j];
            cw[i][j][1] = ctlpoints[i][j][1] * pesi[i][j];
            cw[i][j][2] = ctlpoints[i][j][2] * pesi[i][j];

            cw[i][j][3] = pesi[i][j];
        }
    }

    // Creazione renderer NURBS
    nurb = gluNewNurbsRenderer();

    gluNurbsCallback(
        nurb,
        GLU_ERROR,
        (void (*)()) errorCallback
    );

    // Precisione di campionamento
    gluNurbsProperty(nurb, GLU_U_STEP, 30);
    gluNurbsProperty(nurb, GLU_V_STEP, 30);

    gluNurbsProperty(
        nurb,
        GLU_SAMPLING_METHOD,
        GLU_DOMAIN_DISTANCE
    );

    // Modalità iniziale: superficie piena
    gluNurbsProperty(
        nurb,
        GLU_DISPLAY_MODE,
        GLU_FILL
    );
}


// Disegno della superficie
void display() {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        8.0, 7.0, 12.0,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0
    );

    // Impostazione modalità di visualizzazione
    gluNurbsProperty(
        nurb,
        GLU_DISPLAY_MODE,
        modalitaVisualizzazione
    );

    gluBeginSurface(nurb);

        // Definizione superficie NURBS
        gluNurbsSurface(
            nurb,
            8, V,
            8, V,
            4*4, 4,
            &cw[0][0][0],
            4, 4,
            GL_MAP2_VERTEX_4
        );

        // Contorno esterno
        gluBeginTrim(nurb);

            gluPwlCurve(
                nurb,
                5,
                &E[0][0],
                2,
                GLU_MAP1_TRIM_2
            );

        gluEndTrim(nurb);


        // Foro quadrato
        if (tipoForo == 2) {

            gluBeginTrim(nurb);

                gluPwlCurve(
                    nurb,
                    5,
                    &P[0][0],
                    2,
                    GLU_MAP1_TRIM_2
                );

            gluEndTrim(nurb);
        }


        // Foro curvo
        else if (tipoForo == 3) {

            gluBeginTrim(nurb);

                gluNurbsCurve(
                    nurb,
                    10,
                    trimKnots,
                    2,
                    &Pcurva[0][0],
                    3,
                    GLU_MAP1_TRIM_2
                );

            gluEndTrim(nurb);
        }

    gluEndSurface(nurb);

    glutSwapBuffers();
}


// Gestione tastiera
void keyboard(unsigned char key, int x, int y) {

    switch (key) {

        // Superficie senza foro
        case '1':
            tipoForo = 1;
            break;

        // Superficie con foro quadrato
        case '2':
            tipoForo = 2;
            break;

        // Superficie con foro curvo
        case '3':
            tipoForo = 3;
            break;

        // Visualizzazione piena
        case 'f':
            modalitaVisualizzazione = GLU_FILL;
            break;

        // Visualizzazione contorni dei poligoni
        case 'o':
            modalitaVisualizzazione = GLU_OUTLINE_POLYGON;
            break;
    }

    glutPostRedisplay();
}


// Ridimensionamento finestra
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

int main(int argc, char **argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH
    );

    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Esercizio 5 - NURBS Trimming");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
