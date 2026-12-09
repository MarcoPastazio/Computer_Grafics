#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.1415926

// Dimensioni del quadrante
const float raggioOrologio = 0.8;

// Angoli delle lancette, espressi in gradi
float angoloMinuti = 0.0;
float angoloOre = 0.0;

// Variabili per gestire il trascinamento del mouse
int trascinamento = 0;
float angoloPrecedente = 0.0;

// Rotazione accumulata dalla lancetta dei minuti
float rotazioneTotaleMinuti = 0.0;

float calcoloAngoloMouse(int x, int y)
{
    //prendere la larghezza in base alle dimensioni della schermata
    float larghezza = (float)glutGet(GLUT_WINDOW_WIDTH);
    //prendere l'altezza in base alle dimensioni della schermata
    float altezza = (float)glutGet(GLUT_WINDOW_HEIGHT);

    float centroX = larghezza / 2.0;
    float centroY = altezza / 2.0;

    // Coordinate del mouse rispetto al centro
    float dx = x - centroX;
    // Coordinate del mouse rispetto a quelle di OpenGl sono opposte
    float dy = centroY - y;

    // Convertire l'angolo da radianti a gradi
    return atan2(dy, dx) * 180.0 / PI;
}



void motion(int x, int y)
{
    // Se non stiamo trascinando, non fare nulla
    if (!trascinamento)
        return;

    // Calcolare l'angolo attuale del mouse
    float angoloAttuale = calcoloAngoloMouse(x, y);

    // Calcolare la variazione angolare
    float deltaAngolo = angoloAttuale - angoloPrecedente;

    // Correggere il passaggio tra +180 e -180 gradi
    if (deltaAngolo > 180.0)
        deltaAngolo -= 360.0;
    else if (deltaAngolo < -180.0)
        deltaAngolo += 360.0;

    // Muovere la lancetta solo in senso orario
    if (deltaAngolo < 0.0)
    {
        // Aggiornare l'angolo della lancetta dei minuti
        angoloMinuti += deltaAngolo;

        // Accumulare la rotazione effettuata
        rotazioneTotaleMinuti += deltaAngolo;

        // Quando la lancetta compie un giro completo in senso orario
        while (rotazioneTotaleMinuti <= -360.0)
        {
            // Far avanzare la lancetta delle ore
            angoloOre -= 30.0;

            // Sottrarre il giro completato
            rotazioneTotaleMinuti += 360.0;
        }
    }

    // Aggiornare sempre l'angolo precedente del mouse
    angoloPrecedente = angoloAttuale;

    // Richiedere il ridisegno dell'orologio
    glutPostRedisplay();
}


// Gestione dei click
void mouse(int bottone, int stato, int x, int y){
    // Iniziare il trascinamento quando premi il tasto sinistro
    if (bottone == GLUT_LEFT_BUTTON && stato == GLUT_DOWN)
    {
        trascinamento = 1;

        // Memorizzare l'angolo iniziale del mouse
        angoloPrecedente = calcoloAngoloMouse(x, y);
    }

    // Terminare il trascinamento quando rilasci il tasto sinistro
    else if (bottone == GLUT_LEFT_BUTTON && stato == GLUT_UP)
    {
        trascinamento = 0;
    }
}

// Disegnare una lancetta applicando la sua rotazione
void disegnaLancetta(float angolo, float lunghezza, float spessore, float rosso, float verde, float blu)
{
    // Salvare la matrice corrente
    glPushMatrix();

    // Ruotare la lancetta attorno al centro dell'orologio
    glRotatef(angolo, 0.0, 0.0, 1.0);

    // Impostare colore e spessore
    glColor3f(rosso, verde, blu);
    glLineWidth(spessore);

    // Disegnare la lancetta dal centro verso l'alto
    glBegin(GL_LINES);
        glVertex2f(0.0, 0.0);
        glVertex2f(0.0, lunghezza);
    glEnd();

    // Ripristinare la matrice precedente
    glPopMatrix();
}

// Disegnare il quadrante dell'orologio
void disegnaQuadrante(void)
{
    // Disegnare il cerchio bianco
    glColor3f(1.0, 1.0, 1.0);

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0.0, 0.0);

        for (int i = 0; i <= 100; i++)
        {
            float angolo = 2.0 * PI * i / 100.0;

            glVertex2f(raggioOrologio * cos(angolo), raggioOrologio * sin(angolo));
        }
    glEnd();

    // Disegnare il contorno nero
    glColor3f(0.0, 0.0, 0.0);

    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 100; i++)
        {
            float angolo = 2.0 * PI * i / 100.0;

            glVertex2f(raggioOrologio * cos(angolo), raggioOrologio * sin(angolo));
        }
    glEnd();

    // Disegnare le 12 tacche delle ore
    glBegin(GL_LINES);
        for (int i = 0; i < 12; i++)
        {
            float angolo = 2.0 * PI * i / 12.0;

            glVertex2f(0.70 * cos(angolo), 0.70 * sin(angolo));

            glVertex2f(0.76 * cos(angolo), 0.76 * sin(angolo));
        }
    glEnd();
}

// Disegnare l'intero orologio
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Disegnare il quadrante
    disegnaQuadrante();

    // Disegnare la lancetta delle ore: corta e nera
    disegnaLancetta(angoloOre, 0.42, 5.0, 0.0, 0.0, 0.0);

    // Disegnare la lancetta dei minuti: lunga e rossa
    disegnaLancetta(angoloMinuti, 0.65, 3.0, 0.85, 0.0, 0.0);

    // Disegnare il punto centrale
    glPointSize(8.0);
    glColor3f(0.0, 0.0, 0.0);

    glBegin(GL_POINTS);
        glVertex2f(0.0, 0.0);
    glEnd();

    // Visualizzare la scena
    glutSwapBuffers();
}


void reshape(int w, int h) {
    if (h < 1) h = 1;
    if (w < 1) w = 1;
    glViewport(0, 0, w, h);
    double a = (double)w / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (a >= 1.0) glOrtho(-a, a, -1, 1, -1, 1);
    else glOrtho(-1, 1, -1/a, 1/a, -1, 1);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, -100);
    glutCreateWindow("Orologio 2D");

    // Imposta lo sfondo grigio chiaro
    glClearColor(0.85, 0.85, 0.85, 1.0);

    glutDisplayFunc(display);
   
    glutReshapeFunc(reshape);

    
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    glutMainLoop();

    return 0;
}