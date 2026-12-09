//devo fare più poligoni sulle pareti
#include <stdlib.h>
#include <math.h>

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

// Suddivisione delle superfici
#define NW 50 // Numero di suddivisioni in larghezza
#define ND 300 // Numero di suddivisioni in profondità
#define NH 50 // Numero di suddivisioni in altezza

// Gestione mouse
int isMousePressed = 0;
int mousePreviousX = 0;
int mousePreviousY = 0;

float mouseSensitivity = 0.5f;

// Telecamera
float yaw = 0.0f;
float pitch = 0.0f;
float zoomFov = 70.0f;

// Posizione osservatore
float eyeX = 0.0f;
float eyeY = 2.0f;
float eyeZ = 40.0f;

// Dimensioni corridoio
const GLfloat width = 6.0f;
const GLfloat height = 4.0f;
const GLfloat depth = 100.0f;

// Numero di luci e altezza delle applique (vicine al soffitto)
const int lightsCount = 7;
const GLfloat appliqueY = 3.3f;

// Materiali
GLfloat colWalls[]   = {0.929f, 0.804f, 0.51f, 1.0f};
GLfloat colCeiling[] = {1.0f, 1.0f, 1.0f, 1.0f};
GLfloat colFloor[]   = {0.0f, 0.0f, 1.0f, 1.0f};

GLfloat zero[]  = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat white[] = {1.0f, 1.0f, 1.0f, 1.0f};

// Proprieta' delle luci (calde ma non troppo, cosi' il soffitto resta bianco)
GLfloat luceDiff[] = {1.0f, 0.95f, 0.8f, 1.0f};
GLfloat luceSpec[] = {1.0f, 0.95f, 0.8f, 1.0f};

// Materiale applique (lampadina visibile)
GLfloat appliqueEm[] = {1.0f, 0.9f, 0.6f, 1.0f};

void hallway()
{
    // PAVIMENTO BLU
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, colFloor);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, colFloor);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 64.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, zero);

    glBegin(GL_QUADS);

    // Ciclo sulle suddivisioni lungo l'asse X (larghezza)
    for (int i = 0; i < NW; i++)
        {
        // Ciclo sulle suddivisioni lungo l'asse Z (profondità)
        for (int j = 0; j < ND; j++)
        {
            // -width/2 rappresenta il bordo sinistro del pavimento
            // i identifica la suddivisione corrente
            float x0 = -width/2 + width * i / NW;
            float x1 = -width/2 + width * (i+1) / NW;

            // -depth/2 rappresenta il bordo iniziale del pavimento
            // j identifica la suddivisione corrente
            float z0 = -depth/2 + depth * j / ND;
            float z1 = -depth/2 + depth * (j+1) / ND;

            // Impostiamo la normale del pavimento, diretta verso l'alto
            // Serve per il calcolo dell'illuminazione
            glNormal3f(0.0f, 1.0f, 0.0f);

            // Definiamo i quattro vertici del quadrilatero
            // Tutti hanno y = 0 perché si trovano sul pavimento
            glVertex3f(x0, 0.0f, z0);
            glVertex3f(x0, 0.0f, z1);
            glVertex3f(x1, 0.0f, z1);
            glVertex3f(x1, 0.0f, z0);
        }
    }   

    // Terminiamo il disegno dei quadrilateri
    glEnd();


    // SOFFITTO BIANCO
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, colCeiling);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, colCeiling);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zero);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, zero);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);

    for (int i = 0; i < NW; i++)
    {
        for (int j = 0; j < ND; j++)
        {
            float x0 = -width/2 + width * i / NW;
            float x1 = -width/2 + width * (i+1) / NW;

            float z0 = -depth/2 + depth * j / ND;
            float z1 = -depth/2 + depth * (j+1) / ND;

            glVertex3f(x0, height, z0);
            glVertex3f(x1, height, z0);
            glVertex3f(x1, height, z1);
            glVertex3f(x0, height, z1);
        }
    }

    glEnd();


    // PARETI BEIGE
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, colWalls);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, colWalls);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zero);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, zero);


    // PARETE SINISTRA
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);

    for (int i = 0; i < ND; i++)
    {
        for (int j = 0; j < NH; j++)
        {
            float z0 = -depth/2 + depth * i / ND;
            float z1 = -depth/2 + depth * (i+1) / ND;

            float y0 = height * j / NH;
            float y1 = height * (j+1) / NH;

            glVertex3f(-width/2, y0, z0);
            glVertex3f(-width/2, y1, z0);
            glVertex3f(-width/2, y1, z1);
            glVertex3f(-width/2, y0, z1);
        }
    }

    glEnd();


    // PARETE DESTRA
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);

    for (int i = 0; i < ND; i++)
    {
        for (int j = 0; j < NH; j++)
        {
            float z0 = -depth/2 + depth * i / ND;
            float z1 = -depth/2 + depth * (i+1) / ND;

            float y0 = height * j / NH;
            float y1 = height * (j+1) / NH;

            glVertex3f(width/2, y0, z1);
            glVertex3f(width/2, y1, z1);
            glVertex3f(width/2, y1, z0);
            glVertex3f(width/2, y0, z0);
        }
    }

    glEnd();


    // PARETE DI FONDO
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);

    for (int i = 0; i < NW; i++)
    {
        for (int j = 0; j < NH; j++)
        {
            float x0 = -width/2 + width * i / NW;
            float x1 = -width/2 + width * (i+1) / NW;

            float y0 = height * j / NH;
            float y1 = height * (j+1) / NH;

            glVertex3f(x0, y0, -depth/2);
            glVertex3f(x1, y0, -depth/2);
            glVertex3f(x1, y1, -depth/2);
            glVertex3f(x0, y1, -depth/2);
        }
    }

    glEnd();
}

//disegno applique

void drawApplique(float x, float y, float z)
{
    glMaterialfv(GL_FRONT, GL_AMBIENT, zero);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, zero);
    glMaterialfv(GL_FRONT, GL_SPECULAR, zero);
    glMaterialfv(GL_FRONT, GL_EMISSION, appliqueEm);

    glPushMatrix();
        glTranslatef(x, y, z);
        glutSolidSphere(0.2, 16, 16);
    glPopMatrix();

    // Ripristina l'emissione per le superfici successive
    glMaterialfv(GL_FRONT, GL_EMISSION, zero);
}


//inizializzazione

void init()
{
    glClearColor(0.02f, 0.02f, 0.02f, 1.0f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);

    // Luce ambientale generale molto bassa: lontano dalle applique e' buio,
    // ma il soffitto bianco resta appena percepibile
    GLfloat luceGenerale[] = {0.05f, 0.05f, 0.05f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luceGenerale);

    // Riflessi speculari corretti sul pavimento lucido
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    // Inizializzazione delle sette luci
    for (int i = 0; i < lightsCount; i++)
    {
        glEnable(GL_LIGHT0 + i);

        glLightfv(GL_LIGHT0 + i, GL_AMBIENT,  zero);
        glLightfv(GL_LIGHT0 + i, GL_DIFFUSE,  luceDiff);
        glLightfv(GL_LIGHT0 + i, GL_SPECULAR, luceSpec);

        // Attenuazione: vicino alla luce e' chiaro, lontano diventa scuro
        glLightf(GL_LIGHT0 + i, GL_CONSTANT_ATTENUATION,  1.0f);
        glLightf(GL_LIGHT0 + i, GL_LINEAR_ATTENUATION,    0.15f);
        glLightf(GL_LIGHT0 + i, GL_QUADRATIC_ATTENUATION, 0.08f);
    }
}


// --------------------------------------
// DISEGNO SCENA
// --------------------------------------

void render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Calcolo direzione osservatore
    float radYaw = yaw * 3.14159f / 180.0f;
    float radPitch = pitch * 3.14159f / 180.0f;

    float dirX = sin(radYaw) * cos(radPitch);
    float dirY = sin(radPitch);
    float dirZ = -cos(radYaw) * cos(radPitch);

    gluLookAt(
        eyeX, eyeY, eyeZ, //posizione osservatore
        eyeX + dirX, // direzione osservatore sulle X
        eyeY + dirY, // direzione osservatore sulle Y
        eyeZ + dirZ, // direzione osservatore sulle Z
        0.0f, 1.0f, 0.0f //up vector
    );

    // Posizionamento delle luci
    for (int i = 0; i < lightsCount; i++)
    {
        GLfloat pos[4];

        // Alternanza tra parete sinistra e destra
        pos[0] = (i % 2 == 0) ? -2.75f : 2.75f;
        pos[1] = appliqueY;
        pos[2] = 30.0f - i * 10.0f;
        pos[3] = 1.0f;

        glLightfv(GL_LIGHT0 + i, GL_POSITION, pos);

        drawApplique(pos[0], pos[1], pos[2]);
    }

    hallway();

    glutSwapBuffers();
}


// gestione ridimensionamento finestra

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(zoomFov, (float)w / h, 0.1f, 150.0f);

    glMatrixMode(GL_MODELVIEW);
}


// tastiera per il movimento dell'osservatore

void keyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    float rad = yaw * 3.14159f / 180.0f;

    float dirX = sin(rad);
    float dirZ = -cos(rad);

    switch (key)
    {
        case 27:
            exit(0);
            break;

        // Avanti
        case 'w':
        case 'W':
            eyeX += dirX;
            eyeZ += dirZ;
            break;

        // Indietro
        case 's':
        case 'S':
            eyeX -= dirX;
            eyeZ -= dirZ;
            break;

        // Sinistra
        case 'a':
        case 'A':
            eyeX -= cos(rad);
            eyeZ -= sin(rad);
            break;

        // Destra
        case 'd':
        case 'D':
            eyeX += cos(rad);
            eyeZ += sin(rad);
            break;

        // Ripristino
        case 'r':
        case 'R':
            eyeX = 0.0f;
            eyeY = 2.0f;
            eyeZ = 40.0f;
            yaw = 0.0f;
            pitch = 0.0f;
            zoomFov = 70.0f;
            reshape(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
            break;
    }

    // Limiti del corridoio
    if (eyeX < -2.5f) eyeX = -2.5f;
    if (eyeX > 2.5f)  eyeX = 2.5f;

    if (eyeZ < -48.0f) eyeZ = -48.0f;
    if (eyeZ > 48.0f)  eyeZ = 48.0f;

    glutPostRedisplay();
}


// mouse

void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        isMousePressed = (state == GLUT_DOWN);

        mousePreviousX = x;
        mousePreviousY = y;
    }

}


// Movimento del mouse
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
