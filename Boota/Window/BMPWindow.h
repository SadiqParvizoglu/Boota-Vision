#pragma once
#include <GL/freeglut.h>
#include <Boota/Image/BMP.h>

class BMPWindow
{
public:
    BMPWindow(int width, int height, const char* title)
        : m_width(width), m_height(height), m_title(title), m_open(true)
    {
        s_instance = this;

        int argc = 1;
        char* argv[1] = { const_cast<char*>("BMPWindow") };
        glutInit(&argc, argv);
        glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
        glutInitWindowSize(m_width, m_height);
        glutCreateWindow(m_title);

        glutDisplayFunc([](){});
        glutKeyboardFunc(handleKeyboard);

        glClearColor(0, 0, 0, 0);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0, m_width, 0, m_height);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    bool isOpen() const { return m_open; }

    void pollEvents() { glutMainLoopEvent(); }

    void clear() { glClear(GL_COLOR_BUFFER_BIT); }

    void display() { glutSwapBuffers(); }

    void showBMP(BMP& bmp)
    {
        glBegin(GL_POINTS);
        for(int y = 0; y < bmp.bmpInfoHeader.height; y++)
        {
            for(int x = 0; x < bmp.bmpInfoHeader.width; x++)
            {
                Pixel p = bmp.getPixel(x, y);
                glColor3d(p.red / 255.0, p.green / 255.0, p.blue / 255.0);
                glVertex2i(x, y);
            }
        }
        glEnd();
        glutPostRedisplay();
    }

private:
    int m_width, m_height;
    const char* m_title;
    bool m_open;

    static BMPWindow* s_instance;

    static void handleKeyboard(unsigned char key, int, int)
    {
        if(s_instance && key == 27)
            s_instance->m_open = false;
    }
};

BMPWindow* BMPWindow::s_instance = nullptr;
