
#include <stdio.h>
#include <stdlib.h>

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

/* Funzione definita in texture.c */
unsigned *read_texture(char *name, int *width, int *height, int *components);

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

/* Distanza della telecamera */
static float distanza = 6.0f;

/* Texture */
static GLuint texture;

/* Dimensioni del pesce */
static float larghezzaPesce = 3.0f;
static float altezzaPesce = 2.0f;

/* Filtro selezionato */
static int filtro = 4;


/* Impostazione del filtro mipmap */
void impostaFiltro()
{
    glBindTexture(GL_TEXTURE_2D, texture);

    switch (filtro)
    {
        case 1:
            glTexParameteri(GL_TEXTURE_2D,
                            GL_TEXTURE_MIN_FILTER,
                            GL_NEAREST_MIPMAP_NEAREST);
            break;

        case 2:
            glTexParameteri(GL_TEXTURE_2D,
                            GL_TEXTURE_MIN_FILTER,
                            GL_LINEAR_MIPMAP_NEAREST);
            break;

        case 3:
            glTexParameteri(GL_TEXTURE_2D,
                            GL_TEXTURE_MIN_FILTER,
                            GL_NEAREST_MIPMAP_LINEAR);
            break;

        case 4:
            glTexParameteri(GL_TEXTURE_2D,
                            GL_TEXTURE_MIN_FILTER,
                            GL_LINEAR_MIPMAP_LINEAR);
            break;
    }

    /* Filtro utilizzato quando la texture viene ingrandita */
    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_MAG_FILTER,
                    GL_LINEAR);
}


/* Caricamento della texture */
void initTexture(unsigned *image, int imageWidth, int imageHeight)
{
    glGenTextures(1, &texture);

    glBindTexture(GL_TEXTURE_2D, texture);

    /*
       Generazione automatica delle mipmap.
       GLU crea tutti i livelli di risoluzione.
    */
    gluBuild2DMipmaps(GL_TEXTURE_2D,
                      GL_RGBA,
                      imageWidth,
                      imageHeight,
                      GL_RGBA,
                      GL_UNSIGNED_BYTE,
                      image);

    impostaFiltro();

    glEnable(GL_TEXTURE_2D);
}


/* Disegno della scena */
void render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /* Allontanamento o avvicinamento della telecamera */
    glTranslatef(0.0f, 0.0f, -distanza);

    glEnable(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, texture);

    glColor3f(1.0f, 1.0f, 1.0f);

    /* Disegno del pesce su un quadrilatero */
    glBegin(GL_QUADS);

        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(-larghezzaPesce / 2, -altezzaPesce / 2, 0.0f);

        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(larghezzaPesce / 2, -altezzaPesce / 2, 0.0f);

        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(larghezzaPesce / 2, altezzaPesce / 2, 0.0f);

        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(-larghezzaPesce / 2, altezzaPesce / 2, 0.0f);

    glEnd();

    glutSwapBuffers();
}


/* Gestione della tastiera */
void keyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
        case 27:
            exit(0);
            break;

        /* Avvicina la telecamera */
        case '+':
            distanza -= 0.5f;

            if (distanza < 2.0f)
                distanza = 2.0f;

            break;

        /* Allontana la telecamera */
        case '-':
            distanza += 0.5f;

            break;

        /* Selezione dei filtri mipmap */
        case '1':
            filtro = 1;
            impostaFiltro();
            break;

        case '2':
            filtro = 2;
            impostaFiltro();
            break;

        case '3':
            filtro = 3;
            impostaFiltro();
            break;

        case '4':
            filtro = 4;
            impostaFiltro();
            break;
    }

    glutPostRedisplay();
}


/* Ridimensionamento della finestra */
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0,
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
        printf("Errore caricamento fish.rgba\n");
        return 1;
    }

    /* Manteniamo le proporzioni originali dell'immagine */
    altezzaPesce = larghezzaPesce *
                   (float)imageHeight / imageWidth;

    glutInit(&argc, argv);

    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);

    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("Esercizio 4 - Mipmap");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);

    initTexture(image, imageWidth, imageHeight);

    free(image);

    glutDisplayFunc(render);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
