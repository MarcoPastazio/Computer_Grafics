#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

#define PI 3.14159265

// Numero di vertici e raggio delle basi
const int vertices_count = 8;
const float radius = 0.5;

// Dimensioni iniziali del Volume di Vista
float view_width = 2.0;
float view_height = 2.0;
float view_depth = 4.0;

// Parametro selezionato dal mouse
// 0 = larghezza, 1 = altezza, 2 = profondità
int parametroSelezionato = 0;

// Disegna il prisma ottagonale
void drawPrisma()
{
    float center_z_bottom = -0.5;
    float center_z_top = -1.5;

    // Disegna la base inferiore
    glBegin(GL_TRIANGLE_FAN);

        glColor3f(0.2, 0.5, 1.0);

        glVertex3f(0.0, 0.0, center_z_bottom);

        for (int i = 0; i <= vertices_count; i++)
        {
            float angle = i * 2.0 * PI / vertices_count;

            float x = radius * cos(angle);
            float y = radius * sin(angle);

            glVertex3f(x, y, center_z_bottom);
        }

    glEnd();

    // Disegna la base superiore
    glBegin(GL_TRIANGLE_FAN);

        glColor3f(1.0, 0.2, 0.2);

        glVertex3f(0.0, 0.0, center_z_top);

        for (int i = 0; i <= vertices_count; i++)
        {
            float angle = i * 2.0 * PI / vertices_count;

            float x = radius * cos(angle);
            float y = radius * sin(angle);

            glVertex3f(x, y, center_z_top);
        }

    glEnd();

    // Disegna le facce laterali
    glBegin(GL_QUAD_STRIP);

        glColor3f(1.0, 1.0, 1.0);

        for (int i = 0; i <= vertices_count; i++)
        {
            float angle = i * 2.0 * PI / vertices_count;

            float x = radius * cos(angle);
            float y = radius * sin(angle);

            glVertex3f(x, y, center_z_bottom);
            glVertex3f(x, y, center_z_top);
        }

    glEnd();
}

// Visualizzazione
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Imposta la proiezione ortografica
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(-view_width / 2.0, view_width / 2.0, -view_height / 2.0, view_height / 2.0, 1.0, 1.0 + view_depth);

    // Imposta la posizione del prisma
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    //traslazione per allontanare il prisma dalla telecamera e per centrarlo
    glTranslatef(0.0, 0.0, -3.0);
    //questo translate serve per centrare il prisma nella finestra, altrimenti si vedrebbe solo una parte del prisma
    glTranslatef(0.2, 0.2, 0.0);

    //glRotatef per vedere anche le facce laterali del prisma, altrimenti si vedrebbero solo le basi
    glRotatef(30.0, 1.0, 0.0, 0.0);

    drawPrisma();

    glFinish();
}

// Il mouse sceglie quale dimensione modificare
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

// La tastiera modifica la dimensione selezionata
void keyboard(unsigned char key, int x, int y)
{
    float incremento = 0.1;

    if (key == 27)
        exit(0);

    if (key == '+' || key == '=')
    {
        if (parametroSelezionato == 0)
            //stai aumentando la larghezza del volume di vista, non quella del prisma 
            view_width += incremento;

        else if (parametroSelezionato == 1)
            //stai aumentando la altezza del volume di vista, non quella del prisma 
            view_height += incremento;
        else
            //stai aumentando la profondità del volume di vista, non quella del prisma 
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

    return 0;
}

/*
 * Esercizio 1:
 * Si utilizza glOrtho() per definire un volume di vista
 * con proiezione ortografica.
 *
 * Modificando larghezza, altezza e profondità con mouse
 * e tastiera, si osservano gli effetti sulla visualizzazione
 * del prisma ottagonale.
 *
 * Con la proiezione ortografica, le dimensioni apparenti
 * degli oggetti non dipendono dalla loro distanza
 * dalla telecamera.
 */