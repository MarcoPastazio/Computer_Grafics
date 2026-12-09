#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <stdio.h>

#define MAX_PUNTI 20
#define M 100 //numero di intervalli

int metodo = 0; // 0 = de Casteljau, 1 = OpenGL

// Struttura per rappresentare un punto 2D
typedef struct {
    float x;
    float y;
    float z;
} Punto;

// Numero di punti di controllo
// Il grado della curva è numPunti - 1
int numPunti = 4;

// Punti di controllo della curva
Punto punti[MAX_PUNTI] = {
    {-0.8, -0.5, 0.0},
    {-0.5,  0.8, 0.0},
    { 0.4, -0.8, 0.0},
    { 0.8,  0.5, 0.0},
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

void disegnaTesto(float x, float y, char *testo)
{
    glColor3f(0.0, 0.0, 0.0);

    glRasterPos2f(x, y);

    while (*testo) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *testo);
        testo++;
    }
}

void disegnaPuntiControllo()
{
    int i;

    // Disegniamo il poligono di controllo
    glColor3f(0.5, 0.5, 0.5);

    glBegin(GL_LINE_STRIP);

    for (i = 0; i < numPunti; i++) {
        glVertex3f(punti[i].x, punti[i].y, punti[i].z);
    }

    glEnd();

    // Disegniamo i singoli punti di controllo
    glColor3f(0.0, 0.0, 1.0);

    glPointSize(8);

    glBegin(GL_POINTS);

    for (i = 0; i < numPunti; i++) {
        glVertex3f(punti[i].x, punti[i].y, punti[i].z);
    }

    glEnd();
}


void disegnaCurvaOpenGL()
{
    glMap1f(GL_MAP1_VERTEX_3, 0.0, 1.0, 3, numPunti, &punti[0].x);

    glEnable(GL_MAP1_VERTEX_3);

        glColor3f(0.0, 0.7, 0.0); // Verde
        glLineWidth(3);

        glMapGrid1f(M, 0.0, 1.0);
        glEvalMesh1(GL_LINE, 0, M);
    
    glDisable(GL_MAP1_VERTEX_3);
}

void disegnaCurva()
{
    if (metodo == 0) {

        // Metodo de Casteljau
        int i;
        float t;
        Punto p;

        glColor3f(1.0, 0.0, 0.0); // Rosso
        glLineWidth(3);

        glBegin(GL_LINE_STRIP);

        for (i = 0; i <= M; i++) {

            t = (float)i / M;

            p = deCasteljau(t);

            glVertex3f(p.x, p.y, p.z);
        }

        glEnd();
    }
    else {

        // Metodo OpenGL
        disegnaCurvaOpenGL();
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    disegnaPuntiControllo();

    disegnaCurva();

    if (metodo == 0) {
        disegnaTesto(-0.95, 0.90, "Metodo: de Casteljau (tasto 1)");
    }
    else {
        disegnaTesto(-0.95, 0.90, "Metodo: OpenGL (tasto 2)");
    }

    glutSwapBuffers();
}

void keyboard(unsigned char tasto, int x, int y)
{
    switch (tasto) {

        case '1':
            metodo = 0;
            break;

        case '2':
            metodo = 1;
            break;
    }

    glutPostRedisplay();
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

    glutCreateWindow("Curva di Bezier - De Casteljau e OpenGL");

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
