#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.1415926

#define N    200
#define LATO 20.0f

// Angoli e distanza della telecamera
float angX = 35.0f, angY = 0.0f, dist = 28.0f;

int wire = 0;

// Luce attiva:
// 0 = rossa
// 1 = verde
// 2 = blu
// -1 = nessuna luce colorata

int luceAttiva = 0;


// Funzione della superficie
float f(float x, float z)
{
    float r = sqrtf(x * x + z * z);

    if (r < 1e-6f)
        return 2.0f;

    return 2.0f * sinf(r) / r;
}


// Calcolo della normale con il metodo di Newell
void newell(float v[][3], int n, float out[3])
{
    float nx = 0, ny = 0, nz = 0, len;
    int i;

    for (i = 0; i < n; i++) {

        int j = (i + 1) % n;

        nx += (v[i][1] - v[j][1]) * (v[i][2] + v[j][2]);

        ny += (v[i][2] - v[j][2]) * (v[i][0] + v[j][0]);

        nz += (v[i][0] - v[j][0]) * (v[i][1] + v[j][1]);
    }

    len = sqrtf(nx * nx + ny * ny + nz * nz);

    if (len > 0) {
        nx /= len;
        ny /= len;
        nz /= len;
    }

    out[0] = nx;
    out[1] = ny;
    out[2] = nz;
}


// Disegno della superficie
void disegnaMesh(void)
{
    const float passo = LATO / N;

    int i, j;

    for (i = 0; i < N; i++) {

        float z0 = -LATO / 2 + i * passo;
        float z1 = z0 + passo;

        glBegin(GL_QUAD_STRIP);

        glVertex3f(-LATO / 2, f(-LATO / 2, z0), z0);
        glVertex3f(-LATO / 2, f(-LATO / 2, z1), z1);

        for (j = 0; j < N; j++) {

            float x0 = -LATO / 2 + j * passo;
            float x1 = x0 + passo;

            float v[4][3], nrm[3];

            // Vertici del quadrilatero

            v[0][0] = x0;
            v[0][1] = f(x0, z0);
            v[0][2] = z0;

            v[1][0] = x0;
            v[1][1] = f(x0, z1);
            v[1][2] = z1;

            v[2][0] = x1;
            v[2][1] = f(x1, z1);
            v[2][2] = z1;

            v[3][0] = x1;
            v[3][1] = f(x1, z0);
            v[3][2] = z0;


            // Calcolo della normale
            newell(v, 4, nrm);

            glNormal3fv(nrm);


            // Inserimento dei vertici nella striscia

            glVertex3fv(v[3]);
            glVertex3fv(v[2]);
        }

        glEnd();
    }
}


// Inizializzazione
void init(void)
{
    glClearColor(0, 0, 0, 1);

    // Gestione profondita'
    glEnable(GL_DEPTH_TEST);

    // Abilitazione illuminazione
    glEnable(GL_LIGHTING);

    // Normalizzazione delle normali
    glEnable(GL_NORMALIZE);


    // LUCE AMBIENTALE GLOBALE
    // Rimane attiva anche quando le luci colorate sono spente

    GLfloat ambiente[] = {0.8, 0.8, 0.8, 1.0};

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambiente);


    // Illuminazione delle facce anteriori e posteriori

    glLightModelf(GL_LIGHT_MODEL_TWO_SIDE, 1.0);


    // LUCE ROSSA

    GLfloat rosso[] = {1.0, 0.0, 0.0, 1.0};

    glLightfv(GL_LIGHT0, GL_DIFFUSE, rosso);
    glLightfv(GL_LIGHT0, GL_SPECULAR, rosso);


    // LUCE VERDE

    GLfloat verde[] = {0.0, 1.0, 0.0, 1.0};

    glLightfv(GL_LIGHT1, GL_DIFFUSE, verde);
    glLightfv(GL_LIGHT1, GL_SPECULAR, verde);


    // LUCE BLU

    GLfloat blu[] = {0.0, 0.0, 1.0, 1.0};

    glLightfv(GL_LIGHT2, GL_DIFFUSE, blu);
    glLightfv(GL_LIGHT2, GL_SPECULAR, blu);


    // All'inizio accendiamo la luce rossa

    glEnable(GL_LIGHT0);
}


// Disegno della scena
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Modalita' wireframe oppure superficie piena
    glPolygonMode(GL_FRONT_AND_BACK, wire ? GL_LINE : GL_FILL);


    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();


    // Calcolo della posizione della telecamera

    float ax = angX * (float)PI / 180.0f;
    float ay = angY * (float)PI / 180.0f;

    float eyeX = dist * cosf(ax) * sinf(ay);
    float eyeY = dist * sinf(ax);
    float eyeZ = dist * cosf(ax) * cosf(ay);


    // Posizione dell'osservatore

    gluLookAt(
        eyeX, eyeY, eyeZ,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0
    );


    // Posizione delle tre luci

    GLfloat posLuceRosso[] = {5.0, 8.0, 5.0, 1.0};
    GLfloat posLuceVerde[] = {-3.0, 6.0, 2.0, 1.0};
    GLfloat posLuceBlu[] = {1.0, 4.0, -3.1, 1.0};

    glLightfv(GL_LIGHT0, GL_POSITION, posLuceRosso);
    glLightfv(GL_LIGHT1, GL_POSITION, posLuceVerde);
    glLightfv(GL_LIGHT2, GL_POSITION, posLuceBlu);


    // Disegno della superficie

    disegnaMesh();

    glutSwapBuffers();
}


// Gestione della finestra
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(
        45.0,
        (double)w / h,
        0.1,
        200.0
    );

    glMatrixMode(GL_MODELVIEW);
}


// Gestione della tastiera
void keyboard(unsigned char k, int x, int y)
{
    (void)x;
    (void)y;

    switch (k) {

        case 27:
            exit(0);
            break;

        case '+':
            dist -= 1.0f;
            break;

        case '-':
            dist += 1.0f;
            break;

        case 'w':
            wire = !wire;
            break;



        // Selezione luce rossa
        case '1':
            if (luceAttiva == 0)
                luceAttiva = -1;
            else
                luceAttiva = 0;
            break;


        // Selezione luce verde
        case '2':
            if (luceAttiva == 1)
                luceAttiva = -1;
            else
                luceAttiva = 1;
            break;


        // Selezione luce blu
        case '3':
            if (luceAttiva == 2)
                luceAttiva = -1;
            else
                luceAttiva = 2;
            break;


    }


    // Spegniamo tutte le luci colorate

    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHT2);


    // Accendiamo solamente la luce selezionata

    if (luceAttiva == 0)
        glEnable(GL_LIGHT0);

    else if (luceAttiva == 1)
        glEnable(GL_LIGHT1);

    else if (luceAttiva == 2)
        glEnable(GL_LIGHT2);


    glutPostRedisplay();
}


// Gestione dei tasti freccia
void special(int key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key) {

        case GLUT_KEY_UP:
            angX += 5;
            break;

        case GLUT_KEY_DOWN:
            angX -= 5;
            break;

        case GLUT_KEY_LEFT:
            angY += 5;
            break;

        case GLUT_KEY_RIGHT:
            angY -= 5;
            break;
    }

    if (angX > 60.0f)
        angX = 60.0f;

    if (angX < -60.0f)
        angX = -60.0f;

    glutPostRedisplay();
}


// Funzione principale
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(800, 600);

    glutCreateWindow("Esercizio 2 - Lighting");

    init();

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(special);

    glutMainLoop();

    return 0;
}
