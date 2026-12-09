#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <stdio.h>

int flag = 0;

void clear() {

    if (!flag) {
        glClearColor( 0.0, 0.0, 0.0, 1.0 );
        flag = 1;
    }

    glClear( GL_COLOR_BUFFER_BIT );
    
    glFinish();

}

void keyboard( unsigned char key, int x, int y ) {
    
    switch ( key ) {
        case 27: // ESC
            exit( 0 );
            break;
        case ' ':
            glClearColor( rand()/(float)RAND_MAX, rand()/(float)RAND_MAX, rand()/(float)RAND_MAX, 1.0 );
            glutPostRedisplay();
            break;
    }
}

void main( int argc, char** argv )
{
    glutInit(&argc, argv);
    glutInitDisplayMode ( GLUT_RGB );
    glutInitWindowPosition( 300, 100 );
    glutInitWindowSize ( 500, 500 );
    glutCreateWindow ( argv[0] );
    glutKeyboardFunc( keyboard );
    glutDisplayFunc( clear );
    glutMainLoop ();
}




