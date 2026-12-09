#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>

#define M 100   // numero di suddivisioni della griglia di valutazione

typedef struct {
    float x;
    float y;
    float z;
} Punto;

Punto *punti = NULL;
int numPunti = 0;
int capacitaPunti = 0;

int *iniziCurve = NULL;   // indice del primo punto di ogni curva
int numCurve = 0;
int capacitaCurve = 0;

int larghezza = 800;
int altezza = 600;
int maxOrdine = 8;        // verrà letto da GL_MAX_EVAL_ORDER


void aggiungiPunto(float x, float y)
{
    if (numPunti == capacitaPunti) {
        capacitaPunti = (capacitaPunti == 0) ? 4 : capacitaPunti * 2;

        Punto *temp = realloc(punti, capacitaPunti * sizeof(Punto));
        if (temp == NULL) {
            printf("Errore allocazione punti!\n");
            exit(1);
        }
        punti = temp;
    }

    punti[numPunti].x = x;
    punti[numPunti].y = y;
    punti[numPunti].z = 0.0f;
    numPunti++;
}

void aggiungiInizioCurva(int indice)
{
    if (numCurve == capacitaCurve) {
        capacitaCurve = (capacitaCurve == 0) ? 4 : capacitaCurve * 2;

        int *temp = realloc(iniziCurve, capacitaCurve * sizeof(int));
        if (temp == NULL) {
            printf("Errore allocazione curve!\n");
            exit(1);
        }
        iniziCurve = temp;
    }

    iniziCurve[numCurve] = indice;
    numCurve++;
}

void reset()
{
    free(punti);
    free(iniziCurve);

    punti = NULL;
    iniziCurve = NULL;
    numPunti = capacitaPunti = 0;
    numCurve = capacitaCurve = 0;
}

// Indice dell'ultimo punto della curva c (estremo incluso)
int fineCurva(int c)
{
    if (c < numCurve - 1)
        return iniziCurve[c + 1];   // l'ultimo punto è condiviso con la curva successiva
    return numPunti - 1;
}

void disegnaPunti()
{
    int c, i;

    // Poligoni di controllo
    glColor3f(0.6f, 0.6f, 0.6f);
    glLineWidth(1);

    for (c = 0; c < numCurve; c++) {
        glBegin(GL_LINE_STRIP);
        for (i = iniziCurve[c]; i <= fineCurva(c); i++)
            glVertex3f(punti[i].x, punti[i].y, punti[i].z);
        glEnd();
    }

    // Punti di controllo (le giunzioni tra curve sono rosse)
    glPointSize(8);
    glBegin(GL_POINTS);
    for (i = 0; i < numPunti; i++) {
        int giunzione = 0;
        for (c = 1; c < numCurve; c++)
            if (iniziCurve[c] == i)
                giunzione = 1;

        if (giunzione) glColor3f(1.0f, 0.0f, 0.0f);
        else           glColor3f(0.0f, 0.0f, 1.0f);

        glVertex3f(punti[i].x, punti[i].y, punti[i].z);
    }
    glEnd();
}

void disegnaCurve()
{
    int c;

    glColor3f(0.0f, 0.7f, 0.0f);
    glLineWidth(3);

    glEnable(GL_MAP1_VERTEX_3);

    for (c = 0; c < numCurve; c++) {
        int inizio = iniziCurve[c];
        int n = fineCurva(c) - inizio + 1;   // numero di punti = ordine della curva

        if (n < 2)
            continue;   // servono almeno 2 punti

        // I punti sono contigui in memoria: stride = 3 float, ordine = n
        glMap1f(GL_MAP1_VERTEX_3, 0.0f, 1.0f, 3, n, &punti[inizio].x);

        glMapGrid1f(M, 0.0f, 1.0f);
        glEvalMesh1(GL_LINE, 0, M);
    }

    glDisable(GL_MAP1_VERTEX_3);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    disegnaPunti();
    disegnaCurve();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h < 1) h = 1;
    if (w < 1) w = 1;
    larghezza = w;
    altezza = h;
    glViewport(0, 0, w, h);
    double a = (double)w / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (a >= 1.0) glOrtho(-a, a, -1, 1, -1, 1);
    else          glOrtho(-1, 1, -1/a, 1/a, -1, 1);
    glMatrixMode(GL_MODELVIEW);
}
void mouse(int button, int state, int x, int y)
{
    if (state != GLUT_DOWN)
        return;

    // TASTO SINISTRO: aggiunge un punto alla curva corrente
    if (button == GLUT_LEFT_BUTTON) {

        double a = (double)larghezza / altezza;
        double xmax = (a >= 1.0) ? a : 1.0;
        double ymax = (a >= 1.0) ? 1.0 : 1.0 / a;

        float px = (float)(xmax * (2.0 * x / larghezza - 1.0));
        float py = (float)(ymax * (1.0 - 2.0 * y / altezza));

        // Se la curva corrente ha già il massimo ordine supportato da OpenGL,
        // ne inizia automaticamente una nuova dall'ultimo punto
        if (numCurve > 0 &&
            numPunti - iniziCurve[numCurve - 1] >= maxOrdine)
            aggiungiInizioCurva(numPunti - 1);

        aggiungiPunto(px, py);

        if (numCurve == 0)
            aggiungiInizioCurva(0);
    }

    // TASTO DESTRO: chiude la curva corrente e ne inizia una nuova
    // a partire dall'ultimo punto (continuità C0)
    else if (button == GLUT_RIGHT_BUTTON) {
        if (numCurve > 0) {
            int ultimo = numPunti - 1;

            if (ultimo - iniziCurve[numCurve - 1] >= 1)
                aggiungiInizioCurva(ultimo);
        }
    }

    // TASTO CENTRALE: reset
    else if (button == GLUT_MIDDLE_BUTTON) {
        reset();
    }

    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y)
{
    if (key == 'r' || key == 'R') {   // alternativa al tasto centrale
        reset();
        glutPostRedisplay();
    }
}

void init()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(larghezza, altezza);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Curve di Bezier composite");

    init();   // dopo glutCreateWindow, serve il contesto OpenGL per glGetIntegerv

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}