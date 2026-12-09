
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

#define PI 3.14159265f

/* Funzione definita in texture.c */
unsigned *read_texture(char *name, int *width, int *height, int *components);

/* Suddivisione delle superfici */
#define NW 50
#define ND 300
#define NH 50

/* Gestione mouse */
int isMousePressed = 0;
int mousePreviousX = 0;
int mousePreviousY = 0;

float mouseSensitivity = 0.5f;

/* Telecamera */
float yaw = 0.0f;
float pitch = 0.0f;
float zoomFov = 70.0f;

/* Posizione osservatore */
float eyeX = 0.0f;
float eyeY = 2.0f;
float eyeZ = 40.0f;

/* Dimensioni corridoio */
const GLfloat width = 6.0f;
const GLfloat height = 4.0f;
const GLfloat depth = 100.0f;

/* Numero di luci e altezza applique */
const int lightsCount = 7;
const GLfloat appliqueY = 3.3f;

/* Texture */
GLuint texMuro;
GLuint texPavimento;
GLuint texTessuto;

/* Materiali */
GLfloat colWalls[] = {1.0f, 1.0f, 1.0f, 1.0f};

/* Pavimento blu */
GLfloat colFloor[] = {0.35f, 0.45f, 1.0f, 1.0f};

GLfloat colCeiling[] = {1.0f, 1.0f, 1.0f, 1.0f};

GLfloat zero[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat white[] = {1.0f, 1.0f, 1.0f, 1.0f};

/* Proprietà delle luci */
GLfloat luceDiff[] = {1.0f, 0.95f, 0.8f, 1.0f};
GLfloat luceSpec[] = {1.0f, 0.95f, 0.8f, 1.0f};

/* Emissione lampadina */
GLfloat appliqueEm[] = {1.0f, 0.9f, 0.6f, 1.0f};


/* -------------------------------------- */
/* CARICAMENTO TEXTURE */
/* -------------------------------------- */

void caricaTexture(char *nomeFile, GLuint *texture)
{
    int imageWidth, imageHeight, components;

    unsigned *image;

    image = read_texture(nomeFile,
                         &imageWidth,
                         &imageHeight,
                         &components);

    if (image == NULL)
    {
        printf("Errore caricamento texture: %s\n", nomeFile);
        exit(1);
    }

    glGenTextures(1, texture);

    glBindTexture(GL_TEXTURE_2D, *texture);

    /* Parametri texture */
    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_MIN_FILTER,
                    GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_MAG_FILTER,
                    GL_LINEAR);

    /* Permette di ripetere la texture */
    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_WRAP_S,
                    GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_WRAP_T,
                    GL_REPEAT);

    /* Caricamento della texture con generazione mipmap */
    gluBuild2DMipmaps(GL_TEXTURE_2D,
                      GL_RGBA,
                      imageWidth,
                      imageHeight,
                      GL_RGBA,
                      GL_UNSIGNED_BYTE,
                      image);

    free(image);
}


/* -------------------------------------- */
/* CORRIDOIO */
/* -------------------------------------- */

void hallway()
{
    /* ================================== */
    /* PAVIMENTO BLU */
    /* ================================== */

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texPavimento);

    glTexEnvf(GL_TEXTURE_ENV,
              GL_TEXTURE_ENV_MODE,
              GL_MODULATE);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, colFloor);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, colFloor);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zero);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, zero);

    glBegin(GL_QUADS);

    for (int i = 0; i < NW; i++)
    {
        for (int j = 0; j < ND; j++)
        {
            float x0 = -width/2 + width * i / NW;
            float x1 = -width/2 + width * (i+1) / NW;

            float z0 = -depth/2 + depth * j / ND;
            float z1 = -depth/2 + depth * (j+1) / ND;

            glNormal3f(0.0f, 1.0f, 0.0f);

            glTexCoord2f((x0 + width/2) / 2.0f,
                         (z0 + depth/2) / 2.0f);
            glVertex3f(x0, 0.0f, z0);

            glTexCoord2f((x0 + width/2) / 2.0f,
                         (z1 + depth/2) / 2.0f);
            glVertex3f(x0, 0.0f, z1);

            glTexCoord2f((x1 + width/2) / 2.0f,
                         (z1 + depth/2) / 2.0f);
            glVertex3f(x1, 0.0f, z1);

            glTexCoord2f((x1 + width/2) / 2.0f,
                         (z0 + depth/2) / 2.0f);
            glVertex3f(x1, 0.0f, z0);
        }
    }

    glEnd();

    glDisable(GL_TEXTURE_2D);


    /* ================================== */
    /* SOFFITTO BIANCO */
    /* ================================== */

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, colCeiling);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, colCeiling);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zero);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, zero);

    glBegin(GL_QUADS);

    for (int i = 0; i < NW; i++)
    {
        for (int j = 0; j < ND; j++)
        {
            float x0 = -width/2 + width * i / NW;
            float x1 = -width/2 + width * (i+1) / NW;

            float z0 = -depth/2 + depth * j / ND;
            float z1 = -depth/2 + depth * (j+1) / ND;

            glNormal3f(0.0f, -1.0f, 0.0f);

            glVertex3f(x0, height, z0);
            glVertex3f(x1, height, z0);
            glVertex3f(x1, height, z1);
            glVertex3f(x0, height, z1);
        }
    }

    glEnd();


    /* ================================== */
    /* PARETI DI MATTONI */
    /* ================================== */

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texMuro);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, colWalls);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, colWalls);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zero);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, zero);


    /* PARETE SINISTRA */

    glBegin(GL_QUADS);

    for (int i = 0; i < ND; i++)
    {
        for (int j = 0; j < NH; j++)
        {
            float z0 = -depth/2 + depth * i / ND;
            float z1 = -depth/2 + depth * (i+1) / ND;

            float y0 = height * j / NH;
            float y1 = height * (j+1) / NH;

            glNormal3f(1.0f, 0.0f, 0.0f);

            glTexCoord2f((z0 + depth/2) / 3.0f, y0 / 1.5f);
            glVertex3f(-width/2, y0, z0);

            glTexCoord2f((z0 + depth/2) / 3.0f, y1 / 1.5f);
            glVertex3f(-width/2, y1, z0);

            glTexCoord2f((z1 + depth/2) / 3.0f, y1 / 1.5f);
            glVertex3f(-width/2, y1, z1);

            glTexCoord2f((z1 + depth/2) / 3.0f, y0 / 1.5f);
            glVertex3f(-width/2, y0, z1);
        }
    }

    glEnd();


    /* PARETE DESTRA */

    glBegin(GL_QUADS);

    for (int i = 0; i < ND; i++)
    {
        for (int j = 0; j < NH; j++)
        {
            float z0 = -depth/2 + depth * i / ND;
            float z1 = -depth/2 + depth * (i+1) / ND;

            float y0 = height * j / NH;
            float y1 = height * (j+1) / NH;

            glNormal3f(-1.0f, 0.0f, 0.0f);

            glTexCoord2f((z1 + depth/2) / 3.0f, y0 / 1.5f);
            glVertex3f(width/2, y0, z1);

            glTexCoord2f((z1 + depth/2) / 3.0f, y1 / 1.5f);
            glVertex3f(width/2, y1, z1);

            glTexCoord2f((z0 + depth/2) / 3.0f, y1 / 1.5f);
            glVertex3f(width/2, y1, z0);

            glTexCoord2f((z0 + depth/2) / 3.0f, y0 / 1.5f);
            glVertex3f(width/2, y0, z0);
        }
    }

    glEnd();


    /* PARETE DI FONDO */

    glBegin(GL_QUADS);

    for (int i = 0; i < NW; i++)
    {
        for (int j = 0; j < NH; j++)
        {
            float x0 = -width/2 + width * i / NW;
            float x1 = -width/2 + width * (i+1) / NW;

            float y0 = height * j / NH;
            float y1 = height * (j+1) / NH;

            glNormal3f(0.0f, 0.0f, 1.0f);

            glTexCoord2f((x0 + width/2) / 1.5f, y0 / 1.5f);
            glVertex3f(x0, y0, -depth/2);

            glTexCoord2f((x1 + width/2) / 1.5f, y0 / 1.5f);
            glVertex3f(x1, y0, -depth/2);

            glTexCoord2f((x1 + width/2) / 1.5f, y1 / 1.5f);
            glVertex3f(x1, y1, -depth/2);

            glTexCoord2f((x0 + width/2) / 1.5f, y1 / 1.5f);
            glVertex3f(x0, y1, -depth/2);
        }
    }

    glEnd();

    glDisable(GL_TEXTURE_2D);
}

/* -------------------------------------- */
/* DISEGNO APPLIQUE */
/* -------------------------------------- */

void drawApplique(float x, float y, float z)
{
    GLUquadric *paralume;

    float direzione;

    /* Emissione del paralume: sembra illuminato dall'interno */
    /* Viola del tessuto e viola emesso dall'interno */
    GLfloat paralumeCol[] = {0.55f, 0.15f, 0.85f, 1.0f};
    GLfloat paralumeEm[]  = {0.22f, 0.06f, 0.35f, 1.0f};

    /* Stabilisco da quale parete sporge l'applique */
    if (x < 0.0f)
        direzione = 1.0f;
    else
        direzione = -1.0f;

    /* Creo il quadrico */
    paralume = gluNewQuadric();

    gluQuadricNormals(paralume, GLU_SMOOTH);
    gluQuadricTexture(paralume, GL_TRUE);

    /* Applico la texture del tessuto */
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texTessuto);

    glTexEnvf(GL_TEXTURE_ENV,
              GL_TEXTURE_ENV_MODE,
              GL_MODULATE);

    /*
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zero);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, paralumeEm);
    */


    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, paralumeCol);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, paralumeCol);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zero);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, paralumeEm);

    glPushMatrix();

        glTranslatef(x, y, z);

        /* Orientamento del paralume verso l'interno */
        glRotatef(direzione * 90.0f, 0.0f, 1.0f, 0.0f);

        /* Paralume a tronco di cono */
        gluCylinder(paralume,
                    0.12,
                    0.42,
                    0.55,
                    24,
                    8);

    glPopMatrix();

    glDisable(GL_TEXTURE_2D);

    /* Lampadina interna */
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, zero);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, zero);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zero);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, appliqueEm);

    glPushMatrix();

        glTranslatef(x + direzione * 0.25f, y, z);

        glutSolidSphere(0.13f, 16, 16);

    glPopMatrix();

    /* Ripristino emissione */
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, zero);

    gluDeleteQuadric(paralume);
}


/* -------------------------------------- */
/* INIZIALIZZAZIONE */
/* -------------------------------------- */

void init()
{
    glClearColor(0.02f, 0.02f, 0.02f, 1.0f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);

    /* Un po' di luce indiretta (il fixed pipeline non ha rimbalzi) */
    GLfloat luceGenerale[] = {
        0.12f, 0.11f, 0.09f, 1.0f
    };

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luceGenerale);

    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    /* Illumina anche l'interno del paralume */
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

    /* Inizializzazione delle sette luci */
    for (int i = 0; i < lightsCount; i++)
    {
        glEnable(GL_LIGHT0 + i);

        glLightfv(GL_LIGHT0 + i, GL_AMBIENT, zero);
        glLightfv(GL_LIGHT0 + i, GL_DIFFUSE, luceDiff);
        glLightfv(GL_LIGHT0 + i, GL_SPECULAR, luceSpec);

        glLightf(GL_LIGHT0 + i, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT0 + i, GL_LINEAR_ATTENUATION, 0.10f);
        glLightf(GL_LIGHT0 + i, GL_QUADRATIC_ATTENUATION, 0.03f);

        /* Il cono riproduce l'apertura del paralume (~55 gradi);
           l'esponente basso evita bordi netti e macchie dure */
        glLightf(GL_LIGHT0 + i, GL_SPOT_CUTOFF, 55.0f);
        glLightf(GL_LIGHT0 + i, GL_SPOT_EXPONENT, 4.0f);
    }

    /* Caricamento delle texture */
    caricaTexture("brick.rgba", &texMuro);
    caricaTexture("marble.rgba", &texPavimento);
    caricaTexture("fabric.rgba", &texTessuto);
}


/* -------------------------------------- */
/* DISEGNO SCENA */
/* -------------------------------------- */

void render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /* Calcolo direzione osservatore */
    float radYaw = yaw * PI / 180.0f;
    float radPitch = pitch * PI / 180.0f;

    float dirX = sin(radYaw) * cos(radPitch);
    float dirY = sin(radPitch);
    float dirZ = -cos(radYaw) * cos(radPitch);

    gluLookAt(
        eyeX, eyeY, eyeZ,
        eyeX + dirX,
        eyeY + dirY,
        eyeZ + dirZ,
        0.0f, 1.0f, 0.0f
    );

    /* Posizionamento delle luci e disegno applique */
    for (int i = 0; i < lightsCount; i++)
    {
        float lato  = (i % 2 == 0) ? -1.0f : 1.0f;  /* -1 sinistra, +1 destra */
        float xMuro = lato * width / 2.0f;          /* applique a contatto col muro */
        float dir   = -lato;                        /* verso l'interno */
        float z     = 30.0f - i * 10.0f;

        /* Posizione della lampadina */
        GLfloat pos[] = {
            xMuro + dir * 0.25f,
            appliqueY,
            z,
            1.0f
        };

        /* Il fascio ha lo stesso asse del paralume */
        GLfloat direzioneLuce[] = {
            dir,
            0.0f,
            0.0f
        };

        glLightfv(GL_LIGHT0 + i, GL_POSITION, pos);
        glLightfv(GL_LIGHT0 + i, GL_SPOT_DIRECTION, direzioneLuce);

        drawApplique(xMuro, appliqueY, z);
    }

    /* Disegno corridoio */
    hallway();

    glutSwapBuffers();
}

/* -------------------------------------- */
/* RIDIMENSIONAMENTO FINESTRA */
/* -------------------------------------- */

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(zoomFov,
                   (float)w / h,
                   0.1f,
                   150.0f);

    glMatrixMode(GL_MODELVIEW);
}


/* -------------------------------------- */
/* TASTIERA */
/* -------------------------------------- */

void keyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    float rad = yaw * PI / 180.0f;

    float dirX = sin(rad);
    float dirZ = -cos(rad);

    switch (key)
    {
        case 27:
            exit(0);
            break;

        /* Avanti */
        case 'w':
        case 'W':
            eyeX += dirX;
            eyeZ += dirZ;
            break;

        /* Indietro */
        case 's':
        case 'S':
            eyeX -= dirX;
            eyeZ -= dirZ;
            break;

        /* Sinistra */
        case 'a':
        case 'A':
            eyeX -= cos(rad);
            eyeZ -= sin(rad);
            break;

        /* Destra */
        case 'd':
        case 'D':
            eyeX += cos(rad);
            eyeZ += sin(rad);
            break;

        /* Ripristino */
        case 'r':
        case 'R':
            eyeX = 0.0f;
            eyeY = 2.0f;
            eyeZ = 40.0f;

            yaw = 0.0f;
            pitch = 0.0f;
            zoomFov = 70.0f;

            reshape(glutGet(GLUT_WINDOW_WIDTH),
                    glutGet(GLUT_WINDOW_HEIGHT));
            break;
    }

    /* Limiti del corridoio */
    if (eyeX < -2.5f)
        eyeX = -2.5f;

    if (eyeX > 2.5f)
        eyeX = 2.5f;

    if (eyeZ < -48.0f)
        eyeZ = -48.0f;

    if (eyeZ > 48.0f)
        eyeZ = 48.0f;

    glutPostRedisplay();
}


/* -------------------------------------- */
/* MOUSE */
/* -------------------------------------- */

void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        isMousePressed = (state == GLUT_DOWN);

        mousePreviousX = x;
        mousePreviousY = y;
    }
}


/* Movimento del mouse */
void mouse_motion(int x, int y)
{
    if (isMousePressed)
    {
        int deltaX = x - mousePreviousX;
        int deltaY = y - mousePreviousY;

        yaw -= deltaX * mouseSensitivity;
        pitch += deltaY * mouseSensitivity;

        if (pitch < -60.0f)
            pitch = -60.0f;

        if (pitch > 60.0f)
            pitch = 60.0f;

        mousePreviousX = x;
        mousePreviousY = y;

        glutPostRedisplay();
    }
}


/* -------------------------------------- */
/* MAIN */
/* -------------------------------------- */

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);

    glutCreateWindow("Esercitazione 11 - Corridoio");

    init();

    glutDisplayFunc(render);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMouseFunc(mouse);
    glutMotionFunc(mouse_motion);

    glutMainLoop();

    return 0;
}
