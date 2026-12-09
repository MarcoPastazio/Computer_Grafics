#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

void checkError( char *label ) {//controllo errori
    GLenum error;
    while ((error = glGetError())!= GL_NO_ERROR) {
        printf("%s: %s\n",label,gluErrorString(error));
    }
}

void redraw( void )
{
    glClearColor( 0.0, 0.0, 0.0, 1.0 );
    glClear( GL_COLOR_BUFFER_BIT );
    glBegin( GL_QUADS );
        //vedi dopo
    glEnd();
    checkError( "redraw" );//controllo errori e puoi andare dove vogliamo per fare degli eventuali controlli
    glFlush();
}

void main( int argc, char** argv )
{
    glutInit(&argc, argv);
    glutInitDisplayMode ( GLUT_RGB );
    glutInitWindowPosition( 300, 100 );
    glutInitWindowSize ( 500, 500 );
    glutCreateWindow ( argv[0] );
    glutDisplayFunc( redraw );
    glutMainLoop ();
}