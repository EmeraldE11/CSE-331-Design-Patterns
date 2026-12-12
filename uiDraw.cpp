/***********************************************************************
 * Source File:
 *    UI Draw
 * Summary:
 *    Facade for the OpenGL drawing functionality
 ************************************************************************/

#define _USE_MATH_DEFINES

#include "uiDraw.h"
#include <cassert>
#include <cmath>

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <openGL/gl.h>
#include <GLUT/glut.h>
#define GLUT_TEXT GLUT_BITMAP_HELVETICA_18
#endif // __APPLE__

#ifdef __linux__
#include <GL/gl.h>
#include <GL/glut.h>
#define GLUT_TEXT GLUT_BITMAP_HELVETICA_12
#endif // __linux__

#ifdef _WIN32
#include <stdio.h>
#include <stdlib.h>
#include <GL/glut.h>
#define GLUT_TEXT GLUT_BITMAP_HELVETICA_12
#endif // _WIN32

 /*************************************************************************
  * GL VERTEX POINT
  * Just a more convenient format of glVertex2f
  *************************************************************************/
static inline void glVertexPoint(const Position& point)
{
   glVertex2f((GLfloat)point.getX(), (GLfloat)point.getY());
}

/************************************************************************
 * FLUSH
 * Complete the drawing commands
 *************************************************************************/
void ogstream::flush()
{
   glFlush();
}

/************************************************************************
 * DRAW DISK
 * Draw a filled circle at [center] with size [radius]
 *************************************************************************/
void ogstream::drawDisk(const Position& center, double radius,
   double red, double green, double blue)
{
   assert(radius > 1.0);
   const double increment = M_PI / radius;

   // begin drawing
   glBegin(GL_TRIANGLES);
   glColor3f((GLfloat)red, (GLfloat)green, (GLfloat)blue);

   // three points: center, pt1, pt2
   Position pt1;
   pt1.setX(center.getX() + (radius * cos(0.0)));
   pt1.setY(center.getY() + (radius * sin(0.0)));
   Position pt2(pt1);

   // go around the circle
   for (double radians = increment;
      radians <= M_PI * 2.0 + .5;
      radians += increment)
   {
      pt2.setX(center.getX() + (radius * cos(radians)));
      pt2.setY(center.getY() + (radius * sin(radians)));

      glVertex2f((GLfloat)center.getX(), (GLfloat)center.getY());
      glVertex2f((GLfloat)pt1.getX(), (GLfloat)pt1.getY());
      glVertex2f((GLfloat)pt2.getX(), (GLfloat)pt2.getY());

      pt1 = pt2;
   }

   // complete drawing
   glEnd();
}

/************************************************************************
 * DRAW LINE
 * Draw a line on the screen from the beginning to the end.
 *************************************************************************/
void ogstream::drawLine(const Position& begin, const Position& end,
   double red, double green, double blue)
{
   // Get ready...
   glBegin(GL_LINES);
   glColor3f((GLfloat)red, (GLfloat)green, (GLfloat)blue);

   // Draw the actual line
   glVertexPoint(begin);
   glVertexPoint(end);

   // Complete drawing
   glColor3f((GLfloat)1.0, (GLfloat)1.0, (GLfloat)1.0);
   glEnd();
}

/************************************************************************
 * DRAW DOT
 * Draw a square on the screen, r pixels by r pixels
 *************************************************************************/
void ogstream::drawDot(const Position& point, double radius,
   double red, double green, double blue)
{
   // Get ready, get set...
   glBegin(GL_TRIANGLE_FAN);
   glColor3f((GLfloat)red, (GLfloat)green, (GLfloat)blue);
   double r = radius / 2.0;

   // Go...
   glVertex2f((GLfloat)(point.getX() - r), (GLfloat)(point.getY() - r));
   glVertex2f((GLfloat)(point.getX() + r), (GLfloat)(point.getY() - r));
   glVertex2f((GLfloat)(point.getX() + r), (GLfloat)(point.getY() + r));
   glVertex2f((GLfloat)(point.getX() - r), (GLfloat)(point.getY() + r));

   // Complete drawing
   glColor3f((GLfloat)1.0, (GLfloat)1.0, (GLfloat)1.0);
   glEnd();
}


/************************************************************************
 * ROTATE
 * Rotate a point around a given origin
 ************************************************************************/
static Position rotate(const Position& origin,
   double x, double y, double rotation)
{
   double cosA = cos(rotation);
   double sinA = sin(rotation);

   Position ptReturn(origin);

   ptReturn.addX(x * cosA - y * sinA);
   ptReturn.addY(y * cosA + x * sinA);

   return ptReturn;
}

/************************************************************************
 * DRAW RECTANGLE
 * Draw a rectangle on the screen
 ************************************************************************/
void ogstream::drawRectangle(const Position& pt,
   double angle,
   double width,
   double height,
   double red,
   double green,
   double blue)
{
   glBegin(GL_QUADS);
   glColor3f((GLfloat)red, (GLfloat)green, (GLfloat)blue);

   glVertexPoint(rotate(pt, width / 2.0, height / 2.0, angle));
   glVertexPoint(rotate(pt, width / 2.0, -height / 2.0, angle));
   glVertexPoint(rotate(pt, -width / 2.0, -height / 2.0, angle));
   glVertexPoint(rotate(pt, -width / 2.0, height / 2.0, angle));
   glVertexPoint(rotate(pt, width / 2.0, height / 2.0, angle));

   glColor3f((GLfloat)1.0, (GLfloat)1.0, (GLfloat)1.0);
   glEnd();
}


/************************************************************************
 * DRAW TEXT
 * Draw text at the current position
 ************************************************************************/
void ogstream::drawText(const std::string& text,
   double red, double green, double blue)
{
   void* pFont = GLUT_TEXT;

   glColor3f((GLfloat)red, (GLfloat)green, (GLfloat)blue);

   glRasterPos2f((GLfloat)pt.getX(), (GLfloat)pt.getY());

   for (const char* p = text.c_str(); *p; p++)
      glutBitmapCharacter(pFont, *p);
}



/************************************************************************
 * DRAW BACKGROUND
 * Fill in the background
 ************************************************************************/
void ogstream::drawBackground(const Position& dimensions,
   double red, double green, double blue)
{
   glBegin(GL_TRIANGLE_FAN);

   glColor3f((GLfloat)red, (GLfloat)green, (GLfloat)blue);
   glVertex2f((GLfloat)0.0, (GLfloat)0.0);
   glVertex2f((GLfloat)dimensions.getX(), (GLfloat)0.0);
   glVertex2f((GLfloat)dimensions.getX(), (GLfloat)dimensions.getY());
   glVertex2f((GLfloat)0.0, (GLfloat)dimensions.getY());

   glEnd();
}



/************************************************************************
 * DRAW HOURGLASS
 * Draw a large timer on the screen
 ************************************************************************/
void ogstream::drawHourglass(const Position& dimensions,
   double percent,
   double redFore, double greenFore,
   double blueFore,
   double redBack, double greenBack,
   double blueBack)
{
   double radians;

   GLfloat length = (GLfloat)dimensions.getX();
   GLfloat half = length / (GLfloat)2.0;

   // do the background stuff
   drawBackground(dimensions, redBack, greenBack, blueBack);

   // foreground stuff
   radians = percent * M_PI * 2.0;
   GLfloat x_extent = half + length * (GLfloat)sin(radians);
   GLfloat y_extent = half + length * (GLfloat)cos(radians);

   // get ready to draw the triangles
   glBegin(GL_TRIANGLE_FAN);
   glColor3f((GLfloat)redFore,
      (GLfloat)greenFore,
      (GLfloat)blueFore);
   glVertex2f(half, half);

   // fill in the triangles, one eighth at a time
   switch ((int)(percent * 8.0))
   {
   case 7:
      glVertex2f(half, length);
      glVertex2f(length, length);
      glVertex2f(length, 0.0);
      glVertex2f(0.0, 0.0);
      glVertex2f(0.0, length);
      break;

   case 6:
      glVertex2f(half, length);
      glVertex2f(length, length);
      glVertex2f(length, 0.0);
      glVertex2f(0.0, 0.0);
      glVertex2f(0.0, half);
      break;

   case 5:
      glVertex2f(half, length);
      glVertex2f(length, length);
      glVertex2f(length, 0.0);
      glVertex2f(0.0, 0.0);
      break;

   case 4:
      glVertex2f(half, length);
      glVertex2f(length, length);
      glVertex2f(length, 0.0);
      glVertex2f(half, 0.0);
      break;

   case 3:
      glVertex2f(half, length);
      glVertex2f(length, length);
      glVertex2f(length, half);
      glVertex2f(length, 0.0);
      break;

   case 2:
      glVertex2f(half, length);
      glVertex2f(length, length);
      glVertex2f(length, half);
      break;

   case 1:
      glVertex2f(half, length);
      glVertex2f(length, length);
      break;

   case 0:
      glVertex2f(half, length);
      break;
   }

   glVertex2f(x_extent, y_extent);

   // complete drawing
   glEnd();

   // draw the red line now
   drawLine(Position(half, half),
      Position(x_extent, y_extent),
      0.6, 0.0, 0.0);
}



