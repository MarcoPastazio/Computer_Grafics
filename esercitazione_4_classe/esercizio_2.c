#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI 3.14159265

// Dimensioni del quadrante
const float raggioOrologio = 0.72;
const float spessore = 0.06;

// Stato del cronometro
int cronometroAttivo = 0;
int secondi = 0;
int minuti = 0;

// Angoli delle lancette
float angoloSecondi = 0.0;
float angoloMinuti = 0.0;

// Dimensioni dei pulsanti
const float btnLarghezza = 0.42;
const float btnAltezza = 0.15;
const float btnY = -0.91;
const float btnSpazio = 0.08;

// NUOVO: angoli di rotazione dell'intero cronometro
float rotazioneX = 0.0;
float rotazioneY = 0.0;

// NUOVO: variabili per il trascinamento del mouse
int rotazioneAttiva = 0;
int ultimoX = 0;
int ultimoY = 0;


// Disegna un disco circolare sul piano XY
void disegnaDisco(float raggio, float z)
{
    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0, 0.0, z);

    for (int i = 0; i <= 100; i++)
    {
        float a = 2.0 * PI * i / 100.0;

        glVertex3f(raggio * cos(a), raggio * sin(a), z);
    }

    glEnd();
}


// Disegna un anello circolare
void disegnaAnello(float rEsterno, float rInterno, float z)
{
    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= 100; i++)
    {
        float a = 2.0 * PI * i / 100.0;

        glVertex3f(rEsterno * cos(a), rEsterno * sin(a), z);

        glVertex3f(rInterno * cos(a), rInterno * sin(a), z);
    }

    glEnd();
}

void disegnaParete(float raggio, float z0, float z1)
{
    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= 100; i++)
    {
        float a = 2.0 * PI * i / 100.0;

        glVertex3f(raggio * cos(a), raggio * sin(a), z0);
        glVertex3f(raggio * cos(a), raggio * sin(a), z1);
    }

    glEnd();
}


void scriviTesto(float x, float y, const char *testo)
{
    glRasterPos3f(x, y, 0.08);

    while (*testo != '\0')
    {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *testo);
        testo++;
    }
}


// Disegna il quadrante e il suo spessore
void disegnaQuadrante(void)
{
    // Parte posteriore del quadrante
    glColor3f(0.18, 0.18, 0.18);
    disegnaDisco(raggioOrologio + spessore, -0.05);

    // NUOVO: parete laterale metallica, dal retro al bordo nero
    glColor3f(0.40, 0.40, 0.40);
    disegnaParete(raggioOrologio + spessore, -0.05, 0.04);

    // Bordo esterno metallico
    glColor3f(0.55, 0.55, 0.55);
    disegnaDisco(raggioOrologio + spessore, 0.0);

    // Quadrante bianco
    glColor3f(1.0, 1.0, 1.0);
    disegnaDisco(raggioOrologio, 0.02);

    // Bordo nero
    glColor3f(0.10, 0.10, 0.10);
    disegnaAnello(raggioOrologio + spessore, raggioOrologio - 0.025, 0.04);

    // Tacche dei secondi
    glColor3f(0.0, 0.0, 0.0);
    glLineWidth(2.0);

    glBegin(GL_LINES);

    for (int i = 0; i < 60; i++)
    {
        float a = PI / 2.0 - 2.0 * PI * i / 60.0;

        float r1 = (i % 5 == 0) ? 0.59 : 0.64;
        float r2 = 0.68;

        glVertex3f(r1 * cos(a), r1 * sin(a), 0.06);
        glVertex3f(r2 * cos(a), r2 * sin(a), 0.06);
    }

    glEnd();
}


// Disegna una lancetta dal centro verso l'alto
void disegnaLancetta(float angolo, float lunghezza, float spessoreLinea, float rosso, float verde, float blu)
{
    glPushMatrix();

    // Ruota la lancetta attorno al centro
    glRotatef(angolo, 0.0, 0.0, 1.0);

    glColor3f(rosso, verde, blu);
    glLineWidth(spessoreLinea);

    glBegin(GL_LINES);
        glVertex3f(0.0, 0.0, 0.09);
        glVertex3f(0.0, lunghezza, 0.09);
    glEnd();

    glPopMatrix();
}


// Disegna un pulsante con una parte inferiore in rilievo
void disegnaPulsante(float x, float y, float rosso, float verde, float blu, const char *testo)
{
    float metaW = btnLarghezza / 2.0;
    float metaH = btnAltezza / 2.0;

    // Base scura: simula lo spessore del pulsante
    glColor3f(0.18, 0.18, 0.18);

    glBegin(GL_QUADS);
        glVertex3f(x - metaW, y - metaH - 0.035, 0.01);
        glVertex3f(x + metaW, y - metaH - 0.035, 0.01);
        glVertex3f(x + metaW, y + metaH - 0.035, 0.01);
        glVertex3f(x - metaW, y + metaH - 0.035, 0.01);
    glEnd();

    // Superficie colorata
    glColor3f(rosso, verde, blu);

    glBegin(GL_QUADS);
        glVertex3f(x - metaW, y - metaH, 0.04);
        glVertex3f(x + metaW, y - metaH, 0.04);
        glVertex3f(x + metaW, y + metaH, 0.04);
        glVertex3f(x - metaW, y + metaH, 0.04);
    glEnd();

    // Etichetta del pulsante
    glColor3f(1.0, 1.0, 1.0);

    float larghezzaTesto = strlen(testo) * 0.065;

    scriviTesto(x - larghezzaTesto / 2.0, y - 0.025, testo);
}


// Disegna l'intero cronometro
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // NUOVO: inizio della parte che ruota (solo l'orologio)
    glPushMatrix();

    glRotatef(rotazioneX, 1.0, 0.0, 0.0);   // trascinamento verticale
    glRotatef(rotazioneY, 0.0, 1.0, 0.0);   // trascinamento orizzontale

    // Disegna il quadrante
    disegnaQuadrante();

    // Lancetta dei minuti: nera e più corta
    disegnaLancetta(angoloMinuti, 0.39, 5.0, 0.0, 0.0, 0.0);

    // Lancetta dei secondi: rossa e più lunga
    disegnaLancetta(angoloSecondi, 0.59, 2.0, 0.9, 0.0, 0.0);

    // Punto centrale
    glPointSize(9.0);
    glColor3f(0.0, 0.0, 0.0);

    glBegin(GL_POINTS);
        glVertex3f(0.0, 0.0, 0.10);
    glEnd();

    // NUOVO: fine della parte che ruota
    glPopMatrix();

    // I pulsanti sono disegnati DOPO glPopMatrix: restano fermi sullo
    // schermo e cliccabili anche se l'orologio e' ruotato.

    // Posizioni orizzontali dei tre pulsanti
    float startX = -(btnLarghezza + btnSpazio);
    float stopX = 0.0;
    float resetX = btnLarghezza + btnSpazio;

    // START: verde
    disegnaPulsante(startX, btnY, 0.0, 0.55, 0.10, "START");

    // STOP: rosso
    disegnaPulsante(stopX, btnY, 0.75, 0.0, 0.0, "STOP");

    // RESET: blu
    disegnaPulsante(resetX, btnY, 0.0, 0.20, 0.75, "RESET");

    glutSwapBuffers();
}


// Callback del timer: aggiorna il cronometro ogni secondo
void aggiornaCronometro(int valore)
{
    if (cronometroAttivo)
    {
        secondi++;

        if (secondi == 60)
        {
            secondi = 0;
            minuti++;
        }

        // Un giro completo della lancetta dei secondi = 60 secondi (6 gradi al secondo), il meno fa ruotare in senso orario
        angoloSecondi = -6.0 * secondi;

        // La lancetta dei minuti avanza gradualmente (0,1 gradi al secondo)
        angoloMinuti = -6.0 * (minuti + secondi / 60.0);
    }

    glutPostRedisplay();

    // Registra la prossima chiamata dopo 1000 millisecondi
    glutTimerFunc(1000, aggiornaCronometro, 0);
}


// Gestisce i clic sui tre pulsanti e l'inizio della rotazione
void mouse(int bottone, int stato, int x, int y)
{
    // NUOVO: TASTO DESTRO, inizia o termina la rotazione
    if (bottone == GLUT_RIGHT_BUTTON)
    {
        if (stato == GLUT_DOWN)
        {
            rotazioneAttiva = 1;
            ultimoX = x;
            ultimoY = y;
        }
        else
        {
            rotazioneAttiva = 0;
        }

        return;
    }

    // TASTO SINISTRO: gestisce i pulsanti (come prima)
    if (bottone != GLUT_LEFT_BUTTON || stato != GLUT_DOWN)
        return;

    // Dimensioni attuali della finestra
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);

    if (w < 1 || h < 1)
        return;

    // Calcola gli stessi limiti usati nella funzione reshape()
    float a = (float)w / h;

    float minX, maxX, minY, maxY;

    if (a >= 1.0)
    {
        minX = -a;
        maxX = a;
        minY = -1.0;
        maxY = 1.0;
    }
    else
    {
        minX = -1.0;
        maxX = 1.0;
        minY = -1.0 / a;
        maxY = 1.0 / a;
    }

    // Converte il mouse dalle coordinate della finestra
    // alle coordinate del mondo OpenGL
    float mondoX = minX + (maxX - minX) * x / w;
    float mondoY = maxY - (maxY - minY) * y / h;

    // Posizioni dei pulsanti
    float startX = -(btnLarghezza + btnSpazio);
    float stopX = 0.0;
    float resetX = btnLarghezza + btnSpazio;

    // Controlla se il clic è all'altezza dei pulsanti
    if (fabs(mondoY - btnY) <= btnAltezza / 2.0 + 0.035)
    {
        if (fabs(mondoX - startX) <= btnLarghezza / 2.0)
        {
            cronometroAttivo = 1;
        }
        else if (fabs(mondoX - stopX) <= btnLarghezza / 2.0)
        {
            cronometroAttivo = 0;
        }
        else if (fabs(mondoX - resetX) <= btnLarghezza / 2.0)
        {
            cronometroAttivo = 0;

            secondi = 0;
            minuti = 0;

            angoloSecondi = 0.0;
            angoloMinuti = 0.0;
        }
    }

    glutPostRedisplay();
}


// NUOVO: ruota l'orologio mentre trascini il mouse con il tasto destro
void motion(int x, int y)
{
    if (!rotazioneAttiva)
        return;

    // Di quanto si e' spostato il mouse dall'ultima chiamata
    int deltaX = x - ultimoX;
    int deltaY = y - ultimoY;

    // Movimento orizzontale -> rotazione attorno all'asse Y
    rotazioneY += deltaX * 0.5;

    // Movimento verticale -> rotazione attorno all'asse X
    rotazioneX += deltaY * 0.5;

    ultimoX = x;
    ultimoY = y;

    glutPostRedisplay();
}


// Gestisce il ridimensionamento della finestra
void reshape(int w, int h) {
    if (h < 1) h = 1;
    if (w < 1) w = 1;
    glViewport(0, 0, w, h);
    double a = (double)w / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (a >= 1.0) glOrtho(-a, a, -1, 1, -2, 2);
    else glOrtho(-1, 1, -1/a, 1/a, -2, 2);
    glMatrixMode(GL_MODELVIEW);
}


// Funzione principale
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(400, 400);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Cronometro 3D");

    glClearColor(0.85, 0.85, 0.85, 1.0);

    // Abilita il test di profondità per la scena 3D
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);

    glutMotionFunc(motion);

    // Avvia la callback del timer
    glutTimerFunc(1000, aggiornaCronometro, 0);

    glutMainLoop();

    return 0;
}