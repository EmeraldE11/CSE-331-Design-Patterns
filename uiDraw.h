/***********************************************************************
 * Header File:
 *    UI Draw
 * Summary:
 *    Facade for the OpenGL drawing functionality
 ************************************************************************/

#pragma once

#include "position.h"
#include <string>

class ogstream
{
private:
   Position pt;

public:
   void flush();

   void setPosition(const Position& pt)
   {
      this->pt = pt;
   }

   void drawDisk(const Position& center, double radius,
      double red, double green, double blue);

   void drawLine(const Position& begin, const Position& end,
      double red = 1.0, double green = 1.0,
      double blue = 1.0);

   void drawDot(const Position& point, double radius = 2.0,
      double red = 1.0, double green = 1.0,
      double blue = 1.0);

   void drawRectangle(const Position& pt,
      double angle = 0.0,
      double width = 10.0,
      double height = 100.0,
      double red = 1.0,
      double green = 1.0,
      double blue = 1.0);

   void drawText(const std::string& text,
      double red = 1.0,
      double green = 1.0,
      double blue = 1.0);

   void drawBackground(const Position& dimensions,
      double red, double green, double blue);

   void drawHourglass(const Position& dimensions,
      double percent,
      double redFore, double greenFore,
      double blueFore,
      double redBack, double greenBack,
      double blueBack);
};
