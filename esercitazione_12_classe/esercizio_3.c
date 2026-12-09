
#include <stdlib.h>
#include <stdio.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

/* Funzione definita in texture.c */
unsigned *read_texture(char *name, int *width, int *height, int *components);

#define WINDOW_WIDTH 512
#define WINDOW_HEIGHT 512

#define RAD_TO_DEG 57.2957795f

/* Telecamera */
static float eye[] = {3.0f, 3.0f, -3.0f};
static float target[] = {0.0f, 0.0f, 0.0f};

/* Animazione */
static float prevTime = 0.0f;

static float roll = 0.0f;
static float move = -4.0f;

static const float radius = 1.0f;
static const float moveSpeed = 1.5f;

/* Velocità angolare: rotolamento senza slittamento */
static const float rotationSpeed = RAD_TO_DEG * moveSpeed / radius;

/* Texture */
static GLuint texture;

static GLfloat sgenparams[] = {1, 0, 0, 0};
static GLfloat tgenparams[] = {0, 1, 0, 0};


/* Aggiornamento dell'animazione */
void idle()
{
    float now = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    float delta = now - prevTime;

    prevTime = now;

    move += delta * moveSpeed;
    roll += delta * rotationSpeed;

    /* Quando la sfera esce dalla scena, ricomincia */
    if (move > 4.0f)
    {
        move = -4.0f;
        roll = 0.0f;
    }

    glutPostRedisplay();
}


/* Disegno della scena */
void render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /* Posizionamento della telecamera */
    gluLookAt(eye[0], eye[1], eye[2],
              target[0], target[1], target[2],
              0, 1, 0);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    /* Spostamento della sfera */
    glTranslatef(move, 0, 0);

    /* Rotazione della sfera */
    glRotatef(-roll, 0, 0, 1);

    /* Applichiamo la texture */
    glBindTexture(GL_TEXTURE_2D, texture);
    glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);

    /* Disegniamo la sfera */
    glutSolidSphere(radius, 32, 32);

    glDisable(GL_TEXTURE_2D);

    glutSwapBuffers();
}


/* Gestione della tastiera */
void keyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    if (key == 27)
        exit(0);
}


/* Inizializzazione della texture */
void initTexture(unsigned *image, int imageWidth, int imageHeight)
{
    int sWidth = 256;
    int sHeight = 256;

    unsigned char *sImage;

    sImage = (unsigned char *)malloc(sWidth * sHeight * 4);

    if (sImage == NULL)
    {
        printf("Errore allocazione memoria\n");
        exit(1);
    }

    /* Generazione automatica delle coordinate texture */
    glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
    glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);

    glTexGenfv(GL_S, GL_OBJECT_PLANE, sgenparams);
    glTexGenfv(GL_T, GL_OBJECT_PLANE, tgenparams);

    /* Parametri della texture */
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_MIN_FILTER,
                    GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_MAG_FILTER,
                    GL_NEAREST);

    /* Ridimensionamento dell'immagine */
    gluScaleImage(GL_RGBA,
                  imageWidth,
                  imageHeight,
                  GL_UNSIGNED_BYTE,
                  image,
                  sWidth,
                  sHeight,
                  GL_UNSIGNED_BYTE,
                  sImage);

    /* Caricamento della texture */
    glTexImage2D(GL_TEXTURE_2D,
                 0,
                 GL_RGBA,
                 sWidth,
                 sHeight,
                 0,
                 GL_RGBA,
                 GL_UNSIGNED_BYTE,
                 sImage);

    glEnable(GL_TEXTURE_2D);

    glEnable(GL_TEXTURE_GEN_S);
    glEnable(GL_TEXTURE_GEN_T);

    free(sImage);
}


/* Ridimensionamento della finestra */
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(70.0,
                   (float)w / h,
                   0.1,
                   100.0);

    glMatrixMode(GL_MODELVIEW);
}


/* Programma principale */
int main(int argc, char **argv)
{
    GLsizei imageWidth, imageHeight, components;

    /* Caricamento dell'immagine */
    unsigned *image = read_texture("fish.rgba",
                                   &imageWidth,
                                   &imageHeight,
                                   &components);

    if (image == NULL)
    {
        printf("Impossibile caricare fish.rgba\n");
        return 1;
    }

    glutInit(&argc, argv);

    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);

    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("Fish Ball");

    glClearColor(0.0, 0.0, 0.0, 1.0);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    /* Creazione della texture */
    glGenTextures(1, &texture);

    initTexture(image, imageWidth, imageHeight);

    free(image);

    prevTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;

    glutDisplayFunc(render);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(idle);

    glutMainLoop();

    return 0;
}
