
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    float x, y, z;
} Punto3;

typedef struct {
    float x, y, z;
} Vettore3;

typedef struct {
    int nv;             /* Numero di vertici della faccia */
    int *idx;           /* Indici dei vertici */
    Vettore3 normale;   /* Normale letta dal file */
} Faccia;

typedef struct {
    int nVertici;
    int nFacce;
    Punto3 *v;
    Faccia *f;
} Mesh;

static Mesh poliedro = {0};

int mostraNormali = 1;

static float azimut = 30.0f;
static float elevazione = 20.0f;
static float raggio = 9.0f;

#define DEG2RAD 0.0174532925f

/* Legge vertici, facce e normali dal file */
int leggiPoliedro(const char *nomeFile)
{
    FILE *file = fopen(nomeFile, "r");
    int i, k;

    if (file == NULL) {
        printf("Errore: impossibile aprire %s\n", nomeFile);
        return 0;
    }

    /* Legge il numero di vertici e di facce */
    if (fscanf(file, "%d %d", &poliedro.nVertici, &poliedro.nFacce) != 2 ||
        poliedro.nVertici < 4 ||
        poliedro.nFacce < 4) {
        printf("Errore: intestazione del file non valida\n");
        fclose(file);
        return 0;
    }

    /* Alloca la memoria necessaria */
    poliedro.v = malloc(poliedro.nVertici * sizeof(Punto3));
    poliedro.f = calloc(poliedro.nFacce, sizeof(Faccia));

    if (poliedro.v == NULL || poliedro.f == NULL) {
        printf("Errore di allocazione della memoria\n");
        fclose(file);
        return 0;
    }

    /* Legge tutte le coordinate dei vertici */
    for (i = 0; i < poliedro.nVertici; i++) {
        if (fscanf(file, "%f %f %f", &poliedro.v[i].x, &poliedro.v[i].y, &poliedro.v[i].z) != 3) {
            printf("Errore nella lettura del vertice %d\n", i);
            fclose(file);
            return 0;
        }
    }

    /* Legge le facce e le rispettive normali */
    for (i = 0; i < poliedro.nFacce; i++) {
        Faccia *fc = &poliedro.f[i];

        if (fscanf(file, "%d", &fc->nv) != 1 ||
            fc->nv < 3) {
            printf("Errore nella faccia %d\n", i);
            fclose(file);
            return 0;
        }

        fc->idx = malloc(fc->nv * sizeof(int));

        if (fc->idx == NULL) {
            printf("Errore di allocazione della faccia %d\n", i);
            fclose(file);
            return 0;
        }

        for (k = 0; k < fc->nv; k++) {
            if (fscanf(file, "%d", &fc->idx[k]) != 1 ||
                fc->idx[k] < 0 ||
                fc->idx[k] >= poliedro.nVertici) {
                printf("Indice non valido nella faccia %d\n", i);
                fclose(file);
                return 0;
            }
        }

        /* La normale viene letta */
        if (fscanf(file, "%f %f %f", &fc->normale.x, &fc->normale.y, &fc->normale.z) != 3) {
            printf("Errore nella normale della faccia %d\n", i);
            fclose(file);
            return 0;
        }
    }

    fclose(file);
    printf("Poliedro caricato correttamente!\n");
    return 1;
}

/* Disegna tutte le facce del poliedro */
void disegnaFacce(void)
{
    int i, k;

    for (i = 0; i < poliedro.nFacce; i++) {
        Faccia *fc = &poliedro.f[i];

        /* Imposta la normale letta dal file */
        glNormal3f(fc->normale.x, fc->normale.y, fc->normale.z);

        glBegin(GL_POLYGON);

        for (k = 0; k < fc->nv; k++) {
            Punto3 *p = &poliedro.v[fc->idx[k]];
            glVertex3f(p->x, p->y, p->z);
        }

        glEnd();
    }
}

/* Disegna una normale in corrispondenza di ogni vertice
   di ogni faccia */
void disegnaNormali(void)
{
    const float L = 0.5f;
    int i, k;

    glDisable(GL_LIGHTING);
    glColor3f(0.0f, 0.4f, 1.0f);

    glBegin(GL_LINES);

    for (i = 0; i < poliedro.nFacce; i++) {
        Faccia *fc = &poliedro.f[i];
        Vettore3 n = fc->normale;

        for (k = 0; k < fc->nv; k++) {
            Punto3 *p = &poliedro.v[fc->idx[k]];

            /* Inizio del segmento: vertice */
            glVertex3f(p->x, p->y, p->z);

            /* Fine del segmento: vertice + normale */
            glVertex3f(p->x + L * n.x, p->y + L * n.y, p->z + L * n.z);
        }
    }

    glEnd();

    glEnable(GL_LIGHTING);
}

void display(void)
{
    glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float az = azimut * DEG2RAD;
    float el = elevazione * DEG2RAD;

    float ex = raggio * cosf(el) * sinf(az);
    float ey = raggio * sinf(el);
    float ez = raggio * cosf(el) * cosf(az);

    gluLookAt(ex, ey, ez, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE); //rende le normali unitarie
    glShadeModel(GL_FLAT);

    disegnaFacce();

    if (mostraNormali) {
        disegnaNormali();
    }

    glutSwapBuffers();
}

void tastiSpeciali(int key, int x, int y)
{
    switch (key) {
        case GLUT_KEY_LEFT:
            azimut -= 3.0f;
            break;

        case GLUT_KEY_RIGHT:
            azimut += 3.0f;
            break;

        case GLUT_KEY_UP:
            elevazione += 3.0f;
            break;

        case GLUT_KEY_DOWN:
            elevazione -= 3.0f;
            break;
    }

    if (elevazione > 60.0f) elevazione = 60.0f;
    if (elevazione < -60.0f) elevazione = -60.0f;

    glutPostRedisplay();
}

void tasti(unsigned char key, int x, int y)
{
    switch (key) {
        case 27:
            exit(0);
            break;

        case 'n':
        case 'N':
            mostraNormali = !mostraNormali;
            break;

        case '+':
            raggio -= 0.5f;
            if (raggio < 3.0f) raggio = 3.0f;
            break;

        case '-':
            raggio += 0.5f;
            break;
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
    glutCreateWindow("Poliedro da file");

    /* Carica il poliedro prima di avviare la visualizzazione */
    if (!leggiPoliedro("poliedro.txt")) {
        return 1;
    }

    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(tasti);
    glutSpecialFunc(tastiSpeciali);

    glutMainLoop();

    return 0;
}
