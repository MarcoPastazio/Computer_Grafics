#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdlib.h>
#include <math.h>

// Angoli di rotazione della scena
float angoloX = 0.0;
float angoloY = 0.0;


// Inizializzazione
void init() {

    glClearColor(0.1, 0.1, 0.1, 1.0);

    // Gestione profondita'
    glEnable(GL_DEPTH_TEST);

    // Illuminazione
    glEnable(GL_LIGHTING);

    // Abilitazione delle due luci
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    // Normalizzazione delle normali
    glEnable(GL_NORMALIZE);


    // LUCE BIANCA
    GLfloat bianco[] = {1.0, 1.0, 1.0, 1.0};

    glLightfv(GL_LIGHT0, GL_DIFFUSE, bianco);


    // LUCE ROSSA
    GLfloat rosso[] = {1.0, 0.0, 0.0, 1.0};

    glLightfv(GL_LIGHT1, GL_DIFFUSE, rosso);
}

void display() {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // LUCE ROSSA: posizione in coordinate occhio, prima di qualsiasi trasformazione
    GLfloat posRossa[] = {1.0, 1.0, 2.0, 1.0};
    glLightfv(GL_LIGHT1, GL_POSITION, posRossa);

    // Osservatore fisso
    gluLookAt(
        0.0, 0.0, 5.0,   // eye
        0.0, 0.0, 0.0,   // centro
        0.0, 1.0, 0.0    // up
    );

    // Rotazione della scena (sfere + luce bianca)
    glRotatef(angoloX, 1.0, 0.0, 0.0);
    glRotatef(angoloY, 0.0, 1.0, 0.0);

    // LUCE BIANCA: dopo le rotazioni, quindi ruota con le sfere
    GLfloat posBianca[] = {2.0, 2.0, 2.0, 1.0};
    glLightfv(GL_LIGHT0, GL_POSITION, posBianca);

    // Prima sfera
    glPushMatrix();
        glTranslatef(-0.45, 0.0, 0.0);
        glutSolidSphere(0.8, 40, 40);
    glPopMatrix();

    // Seconda sfera
    glPushMatrix();
        glTranslatef(0.45, 0.0, 0.0);
        glutSolidSphere(0.8, 40, 40);
    glPopMatrix();

    glutSwapBuffers();
}


// Gestione della tastiera
void tastiera(unsigned char key, int x, int y) {

    switch(key) {

        case 'w':
            angoloX += 5.0;
            break;

        case 's':
            angoloX -= 5.0;
            break;

        case 'a':
            angoloY -= 5.0;
            break;

        case 'd':
            angoloY += 5.0;
            break;

        case 27:  // ESC
            exit(0);
            break;
    }

    glutPostRedisplay();
}


// Gestione della finestra
void reshape(int w, int h) {

    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(
        60.0,
        (float)w / (float)h,
        1.0,
        20.0
    );

    glMatrixMode(GL_MODELVIEW);
}


// Funzione principale
int main(int argc, char **argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(800, 600);

    glutInitWindowPosition(100, 100);

    glutCreateWindow("Esercizio 1 - Lighting OpenGL");

    init();

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(tastiera);

    glutMainLoop();

    return 0;
}
