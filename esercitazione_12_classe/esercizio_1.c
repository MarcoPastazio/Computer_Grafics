#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Funzione definita in texture.c
unsigned *read_texture(char *name, int *width, int *height, int *components);

// Dimensioni finestra
int larghezza = 800;
int altezza = 600;

// Texture
GLuint texture;
float rapporto = 1.0f;

// Traslazione del pesce
float traslazioneX = 0.0f;


// Inizializzazione della texture
void initTexture()
{
    int imageWidth, imageHeight, components;

    // Caricamento immagine
    unsigned *image = read_texture("fish.rgba",
                                   &imageWidth,
                                   &imageHeight,
                                   &components);

    if (image == NULL)
    {
        printf("Errore nel caricamento della texture\n");
        exit(1);
    }

    rapporto = (float)imageWidth / imageHeight;

    // Dimensioni texture
    int sWidth = 256;
    int sHeight = 256;

    unsigned char *sImage;

    sImage = (unsigned char *)malloc(sWidth * sHeight * 4);

    if (sImage == NULL)
    {
        printf("Errore allocazione memoria\n");
        exit(1);
    }

    // Ridimensionamento immagine
    gluScaleImage(GL_RGBA,
                  imageWidth, imageHeight,
                  GL_UNSIGNED_BYTE, image,
                  sWidth, sHeight,
                  GL_UNSIGNED_BYTE, sImage);

    // Impostazione texture
    glGenTextures(1, &texture);

    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameterf(GL_TEXTURE_2D,
                    GL_TEXTURE_MIN_FILTER, GL_NEAREST);

    glTexParameterf(GL_TEXTURE_2D,
                    GL_TEXTURE_MAG_FILTER, GL_NEAREST);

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

    free(image);
    free(sImage);
}


// Disegno del pesce
void disegnaPesce()
{
    float w = 1.2f * rapporto;
    float h = 1.2f;

    int N = 50;

    float tempo = glutGet(GLUT_ELAPSED_TIME) * 0.005f;

    glPushMatrix();

    // Traslazione rettilinea
    glTranslatef(traslazioneX, 0.0f, 0.0f);

    glBindTexture(GL_TEXTURE_2D, texture);

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);

    for (int i = 0; i < N; i++)
    {
        float x0 = -w + (2.0f * w * i) / N;
        float x1 = -w + (2.0f * w * (i + 1)) / N;

        float u0 = (float)i / N;
        float u1 = (float)(i + 1) / N;

        // Deformazione sinusoidale lungo Z
        float z0 = 0.08f * sin(x0 * 4.0f + tempo);
        float z1 = 0.08f * sin(x1 * 4.0f + tempo);

        glTexCoord2f(u0, 0.0f);
        glVertex3f(x0, -h, z0);

        glTexCoord2f(u1, 0.0f);
        glVertex3f(x1, -h, z1);

        glTexCoord2f(u1, 1.0f);
        glVertex3f(x1, h, z1);

        glTexCoord2f(u0, 1.0f);
        glVertex3f(x0, h, z0);
    }

    glEnd();

    glPopMatrix();
}


// Disegno della scena
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Telecamera fissa
    gluLookAt(0.0f, 0.0f, 10.0f,
              0.0f, 0.0f, 0.0f,
              0.0f, 1.0f, 0.0f);

    disegnaPesce();

    glutSwapBuffers();
}


// Animazione
void aggiorna()
{
    // Traslazione da sinistra verso destra
    traslazioneX += 0.001f;

    if (traslazioneX > 5.0f)
        traslazioneX = -5.0f;

    glutPostRedisplay();
}


// Gestione dimensioni finestra
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    larghezza = w;
    altezza = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0,
                   (float)w / h,
                   1.0,
                   50.0);

    glMatrixMode(GL_MODELVIEW);
}


// Inizializzazione
void init()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);

    initTexture();
}


int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);

    glutInitWindowSize(larghezza, altezza);

    glutCreateWindow("Esercizio 1 - Texture");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    // Animazione continua
    glutIdleFunc(aggiorna);

    glutMainLoop();

    return 0;
}
