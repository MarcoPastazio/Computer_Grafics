/*
inutile usare glColor se usiamo la luce
non usare più glTransalte per spostarsi sulla z, usare gluLookAt
spostare l'osservatore tra -60 gradi e 60 gradi
tra glBegin e glEnd va glNormal 
*/

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

#define N_VERTICI 10
#define N_FACCE   7
#define MAX_V_FACCIA 5

typedef struct { float x, y, z; } Punto3;

typedef struct { float x, y, z; } Vettore3;

typedef struct {
    int nv;                  /* numero di vertici della faccia */
    int idx[MAX_V_FACCIA];   /* indici dei vertici (in senso antiorario visti da fuori) */
} Faccia;

typedef struct {
    Punto3   v[N_VERTICI];   /* tutti i vertici */
    Vettore3 n[N_FACCE];     /* una normale per ogni faccia */
    Faccia   f[N_FACCE];     /* i vertici di ogni faccia */
} Mesh;

static Mesh casa;

int mostraNormali = 1; //flag per far vedere le normali

//calcolo normali con newell
Vettore3 newell(const Mesh *m, const Faccia *fc)
{
    Vettore3 n = {0, 0, 0};
    int i;
    // fc->nv vuol dire faccia->numero-vertici
    for (i = 0; i < fc->nv; i++) {
        const Punto3 *a = &m->v[fc->idx[i]];
        const Punto3 *b = &m->v[fc->idx[(i + 1) % fc->nv]];
        n.x += (a->y - b->y) * (a->z + b->z);
        n.y += (a->z - b->z) * (a->x + b->x);
        n.z += (a->x - b->x) * (a->y + b->y);
    }
    //le normali devono avere lunghezza 1 per l'illuminazione
    float len = sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
    if (len > 0) { n.x /= len; n.y /= len; n.z /= len; }
    return n;
}

void costruisciCasa(void)
{
    int i;

    /* Vertici: parete posteriore (z = -1.5), poi parete anteriore (z = +1.5) */
    Punto3 v[N_VERTICI] = {
        {-1.0f, 0.0f, -1.5f},   /* 0 */
        { 1.0f, 0.0f, -1.5f},   /* 1 */
        { 1.0f, 1.5f, -1.5f},   /* 2 */
        { 0.0f, 2.3f, -1.5f},   /* 3  (colmo del tetto) */
        {-1.0f, 1.5f, -1.5f},   /* 4 */
        {-1.0f, 0.0f,  1.5f},   /* 5 */
        { 1.0f, 0.0f,  1.5f},   /* 6 */
        { 1.0f, 1.5f,  1.5f},   /* 7 */
        { 0.0f, 2.3f,  1.5f},   /* 8  (colmo del tetto) */
        {-1.0f, 1.5f,  1.5f}    /* 9 */
    };
    for (i = 0; i < N_VERTICI; i++) casa.v[i] = v[i];

    /* Facce: vertici in senso ANTIORARIO visti dall'esterno, cosi' Newell
       restituisce una normale che punta verso l'esterno. */
    Faccia f[N_FACCE] = {
        {5, {5, 6, 7, 8, 9}},   /* 0: parete anteriore (pentagono) */
        {5, {4, 3, 2, 1, 0}},   /* 1: parete posteriore (pentagono) */
        {4, {6, 1, 2, 7}},      /* 2: parete destra  */
        {4, {0, 5, 9, 4}},      /* 3: parete sinistra */
        {4, {0, 1, 6, 5}},      /* 4: pavimento */
        {4, {7, 2, 3, 8}},      /* 5: falda destra del tetto */
        {4, {8, 3, 4, 9}}       /* 6: falda sinistra del tetto */
    };
    for (i = 0; i < N_FACCE; i++) {
        casa.f[i] = f[i];
        casa.n[i] = newell(&casa, &casa.f[i]);   /* calcolo la normale */
    }
}

void disegnaFacce(void)
{
    int i, k;
    for (i = 0; i < N_FACCE; i++) {
        const Faccia *fc = &casa.f[i];
        /* la normale vale per tutte le glVertex successive */
        glNormal3f(casa.n[i].x, casa.n[i].y, casa.n[i].z);
        glBegin(GL_POLYGON);
        for (k = 0; k < fc->nv; k++) {
            const Punto3 *p = &casa.v[fc->idx[k]];
            glVertex3f(p->x, p->y, p->z);
        }
        glEnd();
    }
}

void disegnaNormali(void)
{
    const float L = 0.5f;   /* lunghezza dei segmenti */
    int i, k;

    /* le linee non devono essere illuminate: spengo la luce, poi la riaccendo */
    glDisable(GL_LIGHTING);

    glBegin(GL_LINES);
    for (i = 0; i < N_FACCE; i++) {
        const Faccia *fc = &casa.f[i];
        Vettore3 n = casa.n[i];
        Punto3 c = {0, 0, 0};

        /* normali "per vertice": in una mesh a facce piatte e' la normale della faccia */
        glColor3f(0.0f, 0.4f, 1.0f);
        for (k = 0; k < fc->nv; k++) {
            const Punto3 *p = &casa.v[fc->idx[k]];
            glVertex3f(p->x, p->y, p->z);
            glVertex3f(p->x + L * n.x, p->y + L * n.y, p->z + L * n.z);
            c.x += p->x; c.y += p->y; c.z += p->z;
        }
    }
    glEnd();

    glEnable(GL_LIGHTING);
}

static float azimut = 30.0f;      /* gradi, rotazione intorno all'asse y */
static float elevazione = 20.0f;  /* gradi, limitata a [-60, +60] */
static float raggio = 9.0f;

#define DEG2RAD 0.0174532925f


void display(void)
{
    glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /*
    glDisable(GL_LIGHTING); 
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    questo è per un approccio wireframe
    */

    //prima le dichiarazioni di luce ecc poi la posizione e poi alla fine disegni
    
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glShadeModel(GL_FLAT);
    //questo è un approccio flat shading
    

    /* posizione dell'occhio */
    float az = azimut * DEG2RAD;
    float el = elevazione * DEG2RAD;
    float ex = raggio * cosf(el) * sinf(az);
    float ey = raggio * sinf(el);
    float ez = raggio * cosf(el) * cosf(az);

    glPushMatrix();
        /* guardo il centro della casetta, 'up' = asse y */
        gluLookAt(ex, ey, ez, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0);

        glPushMatrix();
            disegnaFacce();
        glPopMatrix();

        if (mostraNormali) {
            glPushMatrix();
                disegnaNormali();
            glPopMatrix();
        }
    glPopMatrix();

    glutSwapBuffers();
}

void tastiSpeciali(int key, int x, int y)
{
    switch (key) {
        case GLUT_KEY_LEFT:  azimut -= 3.0f; break;
        case GLUT_KEY_RIGHT: azimut += 3.0f; break;
        case GLUT_KEY_UP:    elevazione += 3.0f; break;
        case GLUT_KEY_DOWN:  elevazione -= 3.0f; break;
    }
    /* vincolo tra -60 e +60 gradi */
    if (elevazione >  60.0f) elevazione =  60.0f;
    if (elevazione < -60.0f) elevazione = -60.0f;
    glutPostRedisplay();
}

void tasti(unsigned char key, int x, int y)
{
    switch (key) {
        case 27:  exit(0);
        case 'n': case 'N': mostraNormali = !mostraNormali; break;
        case '+': raggio -= 0.5f; if (raggio < 3.0f) raggio = 3.0f; break;
        case '-': raggio += 0.5f; break;
    }
    glutPostRedisplay();
}


void reshape(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}


int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Casetta");

    costruisciCasa();

    glEnable(GL_DEPTH_TEST);
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(tasti);
    glutSpecialFunc(tastiSpeciali);
    glutMainLoop();
    return 0;
}