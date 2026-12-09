#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Funzione definita in texture.c
unsigned *read_texture(char *name, int *width, int *height, int *components);

// Dimensioni finestra
int larghezza = 800;
int altezza = 600;

// Texture dei due pesci
GLuint texture1;
GLuint texture2;

// Traslazioni orizzontali
float traslazioneX1 = 0.0f;
float traslazioneX2 = 0.0f;


// Caricamento di una texture
GLuint caricaTexture(char *nomeFile)
{
    int imageWidth, imageHeight, components;

    unsigned *image;
    unsigned char *sImage;

    int sWidth = 256;
    int sHeight = 256;

    GLuint texture;

    image = read_texture(nomeFile,
                         &imageWidth,
                         &imageHeight,
                         &components);

    if (image == NULL)
    {
        printf("Errore caricamento %s\n", nomeFile);
        exit(1);
    }

    // Allocazione immagine ridimensionata
    sImage = (unsigned char *)malloc(sWidth * sHeight * 4);

    if (sImage == NULL)
    {
        printf("Errore allocazione memoria\n");
        exit(1);
    }

    // Ridimensionamento
    gluScaleImage(GL_RGBA,
                  imageWidth, imageHeight,
                  GL_UNSIGNED_BYTE, image,
                  sWidth, sHeight,
                  GL_UNSIGNED_BYTE, sImage);

    // Creazione texture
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

    free(image);
    free(sImage);

    return texture;
}


// Disegno del pesce con deformazione sinusoidale lungo Z
void disegnaPesce(GLuint texture, float traslazione)
{
    float w = 1.2f;
    float h = 0.8f;

    int N = 50;

    // Tempo dell'animazione
    float tempo = glutGet(GLUT_ELAPSED_TIME) * 0.005f;

    glPushMatrix();

    // Traslazione rettilinea del pesce
    glTranslatef(traslazione, 0.0f, 0.0f);

    glBindTexture(GL_TEXTURE_2D, texture);

    glColor3f(1.0f, 1.0f, 1.0f);

    // Suddivisione della superficie in quadrilateri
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

    glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);

    // Primo pesce
    disegnaPesce(texture1, traslazioneX1);

    // Secondo pesce
    disegnaPesce(texture2, traslazioneX2);

    glutSwapBuffers();
}


// Animazione
void aggiorna()
{
    // Primo pesce: da sinistra verso destra
    traslazioneX1 += 0.001f;

    if (traslazioneX1 > 5.0f)
        traslazioneX1 = -5.0f;


    // Secondo pesce: da destra verso sinistra
    traslazioneX2 -= 0.001f;

    if (traslazioneX2 < -5.0f)
        traslazioneX2 = 5.0f;


    glutPostRedisplay();
}


// Gestione finestra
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
                   100.0);

    glMatrixMode(GL_MODELVIEW);
}


// Inizializzazione
void init()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);

    // Caricamento delle due immagini
    texture1 = caricaTexture("fish.rgba");
    texture2 = caricaTexture("fisha.rgba");

    glEnable(GL_TEXTURE_2D);
}


// Main
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);

    glutInitWindowSize(larghezza, altezza);

    glutCreateWindow("Esercizio 2 - Due pesci");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    // Animazione continua
    glutIdleFunc(aggiorna);

    glutMainLoop();

    return 0;
}
