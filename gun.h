/***********************************************************************
 * Header File:
 *    GUN
 * Author:
 *    Br. Helfrich
 * Summary:
 *    The gun at the bottom of the screen
 ************************************************************************/

#pragma once
#include "position.h"
#include "uiDraw.h"

 /*********************************************
  * GUN
  * The gun at the bottom of the screen
  *********************************************/
class Gun
{
   // allow unit tests direct access to private members
   friend class TestGun;
   friend class TestSkeet;

public:
   Gun(const Position & pt) : angle(0.78 /* 45 degrees */), pt(pt) {}  // 45 degrees initially
   void display(ogstream& gout) const;
   void interact(int clockwise, int counterclockwise);
   double getAngle() const { return angle; }
   
   
private:
   double angle;
   Position pt;
};
