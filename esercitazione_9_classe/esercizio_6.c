#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>

GLUquadricObj *qobj;

// Funzione per gestire gli errori GLU
void errorCallback(GLenum codice) {
    fprintf(stderr, "Errore GLU: %s\n", gluErrorString(codice));
}

void init() {
    glClearColor(1, 1, 1, 1);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_AUTO_NORMAL);

    // Creazione dell'oggetto quadrico
    qobj = gluNewQuadric();

    // Gestione degli errori
    gluQuadricCallback(qobj, GLU_ERROR, (void (*)())errorCallback);

    // Modalità di disegno
    gluQuadricDrawStyle(qobj, GLU_FILL);

    // Orientamento delle superfici
    gluQuadricOrientation(qobj, GLU_OUTSIDE);

    // Tipo di normali
    gluQuadricNormals(qobj, GLU_SMOOTH);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Posizione e orientamento della telecamera
    gluLookAt(
        6, 5, 8,
        0, 0, 0,
        0, 1, 0
    );

    // SFERA
    glPushMatrix();

        // Traslazione: sposta la sfera a sinistra
        glTranslatef(-2.2, 0, 0);

        gluSphere(qobj, 0.7, 30, 30);

    glPopMatrix();

    // CILINDRO
    glPushMatrix();

        // Traslazione: posiziona il cilindro
        glTranslatef(0, -1.2, 0);

        // Rotazione: orienta il cilindro lungo l'asse Y
        glRotatef(-90, 1, 0, 0);

        gluCylinder(qobj, 0.5, 0.5, 2.4, 30, 30);

    glPopMatrix();

    // DISCO
    glPushMatrix();

        // Traslazione: sposta il disco a destra
        glTranslatef(2.2, 0.5, 0);

        gluDisk(qobj, 0, 0.7, 30, 5);

    glPopMatrix();

    // DISCO PARZIALE
    glPushMatrix();

        // Traslazione: sposta il disco parziale a destra e in basso
        glTranslatef(2.2, -1.3, 0);

        gluPartialDisk(qobj, 0.2, 0.7, 30, 5, 0, 270);

    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(60, (float)w / h, 1, 50);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH
    );

    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Esercizio 6 - Oggetti GLU");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();

    gluDeleteQuadric(qobj);

    return 0;
}
