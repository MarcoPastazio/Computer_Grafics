#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265

// Numero di vertici e raggio delle basi
const int vertices_count = 8;
const float radius = 0.5;

// Valori iniziali del Volume di Vista
float view_width = 2.0;
float view_height = 2.0;
float view_depth = 4.0;

// Parametro selezionato dal mouse
// 0 = larghezza, 1 = altezza, 2 = profondità
int parametroSelezionato = 0;

// Disegna il prisma ottagonale
void drawPrisma()
{
    float zBottom = -0.5;
    float zTop = -1.5;

    // Base inferiore
    glBegin(GL_TRIANGLE_FAN);

        glColor3f(0.2, 0.0, 1.0);
        glVertex3f(0.0, 0.0, zBottom);

        for (int i = 0; i <= vertices_count; i++)
        {
            float angle = i * 2.0 * PI / vertices_count;

            float x = radius * cos(angle);
            float y = radius * sin(angle);

            glVertex3f(x, y, zBottom);
        }

    glEnd();

    // Base superiore
    glBegin(GL_TRIANGLE_FAN);

        glColor3f(1.0, 0.2, 0.2);
        glVertex3f(0.0, 0.0, zTop);

        for (int i = 0; i <= vertices_count; i++)
        {
            float angle = i * 2.0 * PI / vertices_count;

            float x = radius * cos(angle);
            float y = radius * sin(angle);

            glVertex3f(x, y, zTop);
        }

    glEnd();

    // Facce laterali
    glBegin(GL_QUAD_STRIP);

        glColor3f(1.0, 1.0, 1.0);

        for (int i = 0; i <= vertices_count; i++)
        {
            float angle = i * 2.0 * PI / vertices_count;

            float x = radius * cos(angle);
            float y = radius * sin(angle);

            glVertex3f(x, y, zBottom);
            glVertex3f(x, y, zTop);
        }

    glEnd();
}

// Visualizzazione
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Imposta la proiezione prospettica
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Distanza del piano vicino e del piano lontano
    float zNear = 1.0;
    float zFar = zNear + view_depth;

    // Verifica che il volume di vista sia valido
    if (zNear > 0 && zFar > zNear &&
        view_width > 0 && view_height > 0)
    {
        glFrustum(
            -view_width / 2.0, view_width / 2.0,
            -view_height / 2.0, view_height / 2.0,
            zNear, zFar
        );
    }

    // Imposta la posizione del prisma
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0, 0.0, -3.0);
    glTranslatef(0.2, 0.2, 0.0);

    glRotatef(30.0, 1.0, 0.0, 0.0);

    drawPrisma();

    glFinish();
}

// Il mouse sceglie la dimensione da modificare
void mouse(int button, int state, int x, int y)
{
    if (state != GLUT_DOWN)
        return;

    if (button == GLUT_LEFT_BUTTON)
        parametroSelezionato = 0;

    else if (button == GLUT_MIDDLE_BUTTON)
        parametroSelezionato = 1;

    else if (button == GLUT_RIGHT_BUTTON)
        parametroSelezionato = 2;

    printf("Parametro selezionato: %s\n",
        parametroSelezionato == 0 ? "larghezza" :
        parametroSelezionato == 1 ? "altezza" :
                                    "profondita");
}

// La tastiera modifica il parametro selezionato
void keyboard(unsigned char key, int x, int y)
{
    float incremento = 0.1;

    if (key == 27)
        exit(0);

    if (key == '+' || key == '=')
    {
        if (parametroSelezionato == 0)
            view_width += incremento;

        else if (parametroSelezionato == 1)
            view_height += incremento;

        else
            view_depth += incremento;
    }
    else if (key == '-')
    {
        if (parametroSelezionato == 0 && view_width > incremento)
            view_width -= incremento;

        else if (parametroSelezionato == 1 && view_height > incremento)
            view_height -= incremento;

        else if (parametroSelezionato == 2 && view_depth > incremento)
            view_depth -= incremento;
    }

    glutPostRedisplay();
}

// Inizializzazione
void init()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_DEPTH_TEST);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH);

    glutInitWindowSize(512, 512);
    glutCreateWindow(argv[0]);
    init();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
}

/*
 * Esercizio 2:
 * Si sostituisce glOrtho() con glFrustum() per utilizzare
 * una proiezione prospettica.
 *
 * Modificando larghezza, altezza e profondità con mouse
 * e tastiera, si osservano gli effetti sulla visualizzazione
 * del prisma ottagonale.
 *
 * A differenza di glOrtho(), la proiezione prospettica
 * fa apparire più piccoli gli oggetti più lontani.
 *
 * Osservare gli effetti modificando i valori:
 * - Aumentando la larghezza, il prisma appare più piccolo.
 * - Diminuendo la larghezza, il prisma appare più grande.
 * - Aumentando l'altezza, aumenta l'estensione verticale
 *   del volume di vista.
 * - Diminuendo l'altezza, il prisma appare più grande
 *   verticalmente.
 * - Aumentando la profondità, aumenta la distanza del piano
 *   lontano, ampliando il volume di vista lungo la profondità.
 *
 * Accettare solo volumi con 0 < near < far:
 * - near rappresenta la distanza del piano vicino.
 * - far rappresenta la distanza del piano lontano.
 * - Per avere un volume valido, near deve essere positivo
 *   e far deve essere maggiore di near.
 * - Nel programma, near = 1.0 e far = near + view_depth.
 * - Si controlla la validità dei valori prima di chiamare
 *   glFrustum().
 */