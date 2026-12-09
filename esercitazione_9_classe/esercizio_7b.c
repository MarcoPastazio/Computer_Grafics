#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159f

// Variabile che controlla l'intermittenza delle palline
float intensitaLuci = 0.0f;

#define N_NEVE 200
float neve[N_NEVE][3];

void initNeve()
{
    for (int i = 0; i < N_NEVE; i++)
    {
        neve[i][0] = (rand() % 800 - 400) / 100.0f;   // x
        neve[i][1] = (rand() % 600) / 100.0f;         // y
        neve[i][2] = (rand() % 800 - 400) / 100.0f;   // z
    }
}

void disegnaNeve()
{
    glDisable(GL_LIGHTING);
    glColor3f(1, 1, 1);
    glPointSize(3.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < N_NEVE; i++)
        glVertex3fv(neve[i]);
    glEnd();
    glEnable(GL_LIGHTING);
}


// Imposta il materiale di un oggetto
void setMateriale(float r, float g, float b, float specularita, float lucentezza)
{
    GLfloat colore[] = {r, g, b, 1.0f};

    GLfloat speculare[] = {
        specularita,
        specularita,
        specularita,
        1.0f
    };

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, colore);

    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, speculare);

    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, lucentezza);
}


// Inizializzazione
void init()
{
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    glEnable(GL_NORMALIZE);

    glShadeModel(GL_SMOOTH);

    // Illuminazione ambiente
    GLfloat ambienteGlobale[] = {0.2f, 0.2f, 0.2f, 1.0f};

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambienteGlobale);

    // LUCE BIANCA
    GLfloat luceAmbiente[] = {0.15f, 0.15f, 0.15f, 1.0f};

    GLfloat luceDiffusa[] = {1.0f, 1.0f, 1.0f, 1.0f};

    GLfloat luceSpeculare[] = {1.0f, 1.0f, 1.0f, 1.0f};

    glLightfv(GL_LIGHT0, GL_AMBIENT, luceAmbiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luceDiffusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luceSpeculare);

    // LUCE CALDA
    GLfloat luceCalda[] = {
        1.0f, 0.65f, 0.25f, 1.0f
    };

    glLightfv(GL_LIGHT1, GL_DIFFUSE, luceCalda);
    glLightfv(GL_LIGHT1, GL_SPECULAR, luceCalda);
}


// Disegna l'albero
void disegnaAlbero()
{
    // TRONCO
    glPushMatrix();

        setMateriale(0.35f, 0.15f, 0.05f, 0.2f, 20.0f);

        glTranslatef(0, -1.5f, 0);
        glScalef(0.4f, 0.6f, 0.4f);

        glutSolidCube(1);

    glPopMatrix();


    // RAMO INFERIORE
    glPushMatrix();

        setMateriale(0.0f, 0.35f, 0.05f, 0.3f, 25.0f);

        glTranslatef(0, -1.2f, 0);
        glRotatef(-90, 1, 0, 0);

        glutSolidCone(0.9, 1.5, 30, 30);

    glPopMatrix();


    // RAMO CENTRALE
    glPushMatrix();

        setMateriale(0.0f, 0.42f, 0.04f, 0.3f, 25.0f);

        glTranslatef(0, -0.6f, 0);
        glRotatef(-90, 1, 0, 0);

        glutSolidCone(0.7, 1.3, 30, 30);

    glPopMatrix();


    // RAMO SUPERIORE
    glPushMatrix();

        setMateriale(0.0f, 0.5f, 0.05f, 0.3f, 25.0f);

        glTranslatef(0, 0, 0);
        glRotatef(-90, 1, 0, 0);

        glutSolidCone(0.5, 1.1, 30, 30);

    glPopMatrix();


    // PUNTALE
    glPushMatrix();
        setMateriale(1.0f, 0.75f, 0.0f, 1.0f, 100.0f);
        glTranslatef(0, 1.0f, 0);
        glRotatef(-90, 1, 0, 0);
        glutSolidCone(0.12, 0.45, 20, 20);   // punta dorata
        glTranslatef(0, 0, 0.45f);
        glutSolidSphere(0.07, 20, 20);       // pallina in cima
    glPopMatrix();
}


// Disegna una singola pallina luminosa
void pallina(float x, float y, float z, float r, float g, float b, float fase)
{
    glPushMatrix();

        glTranslatef(x, y, z);

        // Calcolo della luminosità nel tempo
        float luminosita = 0.2f + 0.8f *
            (0.5f + 0.5f * sinf(intensitaLuci + fase));

        GLfloat colore[] = {r * 0.3f, g * 0.3f, b * 0.3f, 1.0f};
        
        // Componente luminosa della pallina
        GLfloat emissione[] = {r * luminosita, g * luminosita, b * luminosita, 1.0f};

        GLfloat speculare[] = {1.0f, 1.0f, 1.0f, 1.0f};

        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, colore);

        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissione);

        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, speculare);

        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 100.0f);

        glutSolidSphere(0.12, 25, 25);

        // Riporta a zero l'emissione
        GLfloat emissioneSpenta[] = {0.0f, 0.0f, 0.0f, 1.0f};

        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissioneSpenta);

    glPopMatrix();
}

// Pallina appoggiata sulla superficie di un cono
// yBase/raggio/altezza = parametri del cono, h = altezza sopra la base, angolo in radianti
void pallinaSuCono(float yBase, float raggio, float altezza, float h, float angolo,
                   float r, float g, float b, float fase)
{
    float rc = raggio * (1.0f - h / altezza) + 0.12f;   // raggio del cono + offset
    pallina(rc * sinf(angolo), yBase + h, rc * cosf(angolo), r, g, b, fase);
}

// Disegna le quattro palline sull'albero
void disegnaPalline()
{
    // cono inferiore: base -1.2, raggio 0.9, altezza 1.5
    pallinaSuCono(-1.2f, 0.9f, 1.5f, 0.35f, -0.2f, 1.0f, 0.0f, 0.0f, 0.0f);   // rossa
    pallinaSuCono(-1.2f, 0.9f, 1.5f, 0.50f,  1.1f, 0.0f, 0.2f, 1.0f, 1.57f);  // blu

    // cono centrale: base -0.6, raggio 0.7, altezza 1.3
    pallinaSuCono(-0.6f, 0.7f, 1.3f, 0.50f,  0.4f, 1.0f, 0.8f, 0.0f, 3.14f);  // gialla

    // cono superiore: base 0, raggio 0.5, altezza 1.1
    pallinaSuCono( 0.0f, 0.5f, 1.1f, 0.40f,  0.9f, 0.8f, 0.0f, 1.0f, 4.71f);  // viola

}


// Disegno della scena
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        5, 1, 8,
        0, -0.5, 0,
        0, 1, 0
    );

    // Posizione delle luci
    GLfloat posizione0[] = {3.0f, 4.0f, 4.0f, 1.0f};

    GLfloat posizione1[] = {-3.0f, 1.0f, -2.0f, 1.0f};

    glLightfv(GL_LIGHT0, GL_POSITION, posizione0);
    glLightfv(GL_LIGHT1, GL_POSITION, posizione1);

    // Disegna prima l'albero
    disegnaAlbero();

    // Disegna le palline luminose
    disegnaPalline();

    // Disegna la neve
    disegnaNeve();

    glutSwapBuffers();
}


// Aggiornamento dell'intermittenza
void timer(int value)
{
    (void)value;

    intensitaLuci += 0.04f;

    if (intensitaLuci >= 2.0f * (float)PI)
        intensitaLuci -= 2.0f * (float)PI;

    for (int i = 0; i < N_NEVE; i++)
    {
        neve[i][1] -= 0.03f;
        if (neve[i][1] < -2.0f) neve[i][1] = 4.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}


// Ridimensionamento finestra
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(
        60,
        (float)w / h,
        1,
        50
    );

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// Main
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(700, 700);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Albero di Natale v2");

    srand(1234);

    init();
    initNeve();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    // Avvia il timer delle palline
    glutTimerFunc(16, timer, 0);

    glutMainLoop();

    return 0;
}
