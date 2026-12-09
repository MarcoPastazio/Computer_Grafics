
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265

const int vertices_count = 8;
const float radius = 0.5;

// Parametri della vista
float view_width = 2.0;
float view_height = 2.0;
float view_depth = 4.0;

// Angolo di campo visivo verticale
float fov = 70.0;

// Distanza del piano vicino
float pianoVicino = 1.0;

// Parametro selezionato dal mouse:
// 1 = larghezza, 2 = altezza, 3 = profondita
int parametroSelezionato = 1;


// Disegna il prisma ottagonale
void drawPrisma()
{
    float zBottom = -0.5;
    float zTop = -1.5;

    // Base inferiore
    glBegin(GL_TRIANGLE_FAN);

        glColor3f(1.0, 0.0, 0.0);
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


// Disegna la scena
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Imposta la proiezione prospettica
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Piano lontano: maggiore del piano vicino
    float pianoLontano = pianoVicino + view_depth;

    // Imposta FOV, aspect, near e far
    gluPerspective(fov, view_width / view_height, pianoVicino, pianoLontano);

    // Imposta la posizione dell'oggetto
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0, 0.0, -3.0);
    glTranslatef(0.2, 0.2, 0.0);

    glRotatef(30.0, 1.0, 0.0, 0.0);

    drawPrisma();

    glutSwapBuffers();
}


// Seleziona il parametro da modificare con il mouse
void mouse(int button, int state, int x, int y)
{
    if (state != GLUT_DOWN)
        return;

    if (button == GLUT_LEFT_BUTTON)
        parametroSelezionato = 1;
    else if (button == GLUT_MIDDLE_BUTTON)
        parametroSelezionato = 2;
    else if (button == GLUT_RIGHT_BUTTON)
        parametroSelezionato = 3;

    printf("Parametro selezionato: %s\n",
        parametroSelezionato == 1 ? "larghezza" :
        parametroSelezionato == 2 ? "altezza" :
                                    "profondita");
}


// Modifica i parametri con la tastiera
void keyboard(unsigned char key, int x, int y)
{
    if (key == 27)
        exit(0);

    // Aumenta il parametro selezionato
    if (key == '+' || key == '=')
    {
        if (parametroSelezionato == 1)
            view_width += 0.1;
        else if (parametroSelezionato == 2)
            view_height += 0.1;
        else if (parametroSelezionato == 3)
            view_depth += 0.1;
    }

    // Diminuisce il parametro selezionato
    else if (key == '-')
    {
        if (parametroSelezionato == 1 && view_width > 0.2)
            view_width -= 0.1;
        else if (parametroSelezionato == 2 && view_height > 0.2)
            view_height -= 0.1;
        else if (parametroSelezionato == 3 && view_depth > 0.2)
            view_depth -= 0.1;
    }

    // Aumenta l'angolo di campo visivo
    if (key == 'f' || key == 'F')
    {
        if (fov < 170.0)
            fov += 5.0;
    }

    // Diminuisce l'angolo di campo visivo
    if (key == 'g' || key == 'G')
    {
        if (fov > 10.0)
            fov -= 5.0;
    }

    // Aumenta la distanza del piano vicino
    if (key == 'n' || key == 'N')
        pianoVicino += 0.1;

    // Diminuisce la distanza del piano vicino
    if ((key == 'm' || key == 'M') && pianoVicino > 0.2)
        pianoVicino -= 0.1;

    glutPostRedisplay();
}


// Inizializza OpenGL
void init()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_DEPTH_TEST);
}


// Funzione principale
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH);
    //aspect con il doppio
    glutInitWindowSize(1000, 500);

    //altrimenti da mantenere 
    //glutInitWindowSize(700, 700);
    glutCreateWindow(argv[0]);

    init();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}


/*
 * ESERCIZIO 3
 *
 * Si sostituisce glFrustum() con gluPerspective()
 * per utilizzare una proiezione prospettica definita
 * dall'angolo di campo visivo (FOV), dal rapporto
 * tra larghezza e altezza e dai piani near e far.
 *
 * A differenza di glOrtho(), la proiezione prospettica
 * fa apparire piu piccoli gli oggetti piu lontani.
 *
 * CONTROLLI:
 *
 * Tasto sinistro del mouse: seleziona la larghezza.
 * Tasto centrale del mouse: seleziona l'altezza.
 * Tasto destro del mouse: seleziona la profondita.
 * + e -: modificano il parametro selezionato.
 * F: aumenta fov.
 * G: diminuisce fov.
 * N: aumenta near.
 * M: diminuisce near.
 * ESC: chiude il programma.
 *
 *
 * DOMANDA 1:
 * Variare separatamente fovy e near.
 * Che cosa cambia nell'immagine?
 *
 * RISPOSTA:
 * Aumentando fovy aumenta l'ampiezza del campo visivo
 * verticale: si vede una porzione maggiore della scena
 * e il prisma appare piu piccolo.
 * Diminuendo fovy il campo visivo si restringe e il
 * prisma appare piu grande.
 *
 * Modificando near si sposta il piano di taglio vicino.
 * Se near aumenta, le parti degli oggetti che si trovano
 * prima del piano vicino vengono tagliate e non sono
 * visualizzate. Il prisma puo quindi scomparire
 * parzialmente o completamente.
 *
 *
 * DOMANDA 2:
 * Ripetere in una finestra larga il doppio dell'altezza:
 * quale aspect evita la deformazione?
 *
 * RISPOSTA:
 * Il parametro aspect deve essere uguale al rapporto
 * tra larghezza e altezza della finestra.
 *
 * aspect = larghezza / altezza
 *
 * Con una finestra di 1000 x 500 pixel:
 *
 * aspect = 1000 / 500 = 2.0
 *
 * Per questo motivo la chiamata a gluPerspective()
 * In questo modo le proporzioni del prisma sono corrette.
 */
