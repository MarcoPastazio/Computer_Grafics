#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <stdio.h>

#define MAX_PUNTI 20
#define M 100 //numero di intervalli

// Struttura per rappresentare un punto 2D
typedef struct {
    float x;
    float y;
    float z;
    float w; // Coordinata omogenea
} Punto;

// Numero di punti di controllo
// Il grado della curva è numPunti - 1
int numPunti = 4;

// Punti di controllo della curva
Punto punti[MAX_PUNTI] = {
    {-0.8, -0.5, 0.0, 1.0},
    {-2.5,  4, 0.0, 5.0}, //ho moltiplicato per 5 i miei punti iniziali dato che w è uguale a 5
    { 0.4, -0.8, 0.0, 1.0},
    { 0.8,  0.5, 0.0, 1.0},
};

Punto deCasteljau(float t)
{
    Punto lavoro[MAX_PUNTI];

    int i, r;

    // Passo 0:
    // Copiamo i punti di controllo nell'array di lavoro
    for (i = 0; i < numPunti; i++) {
        lavoro[i] = punti[i];
    }

    // Passi successivi dell'algoritmo
    for (r = 1; r < numPunti; r++) {

        for (i = 0; i < numPunti - r; i++) {

            // Interpolazione lineare tra due punti
            lavoro[i].x =
                (1 - t) * lavoro[i].x +
                t * lavoro[i + 1].x;

            lavoro[i].y =
                (1 - t) * lavoro[i].y +
                t * lavoro[i + 1].y;
        }
    }

    // Il punto finale è il punto sulla curva C(t)
    return lavoro[0];
}

void disegnaPuntiControllo()
{
    int i;

    // Disegniamo il poligono di controllo
    glColor3f(0.5, 0.5, 0.5);

    glBegin(GL_LINE_STRIP);

    for (i = 0; i < numPunti; i++) {
        glVertex4f(punti[i].x, punti[i].y, punti[i].z, punti[i].w);
    }

    glEnd();

    // Disegniamo i singoli punti di controllo
    glColor3f(0.0, 0.0, 1.0);

    glPointSize(8);

    glBegin(GL_POINTS);

    for (i = 0; i < numPunti; i++) {
        glVertex4f(punti[i].x, punti[i].y, punti[i].z, punti[i].w);
    }

    glEnd();
}


void disegnaCurvaOpenGL()
{
    glMap1f(GL_MAP1_VERTEX_4, 0.0, 1.0, 4, numPunti, &punti[0].x);

    glEnable(GL_MAP1_VERTEX_4);

        glColor3f(0.0, 0.7, 0.0); // Verde
        glLineWidth(3);

        glMapGrid1f(M, 0.0, 1.0);
        glEvalMesh1(GL_LINE, 0, M);
    
    glDisable(GL_MAP1_VERTEX_4);
}



void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    disegnaPuntiControllo();

    disegnaCurvaOpenGL();

    glutSwapBuffers();
}


void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(800, 600);

    glutCreateWindow("Curva di Bezier - De Casteljau e OpenGL con coordinate omogenee");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
