#include "Rigid_Body.h"
Vec2 Rigid_Body::changeloc(Vec2 v){}  //updating location every frame
Vec2 Rigid_Body::changevel(Vec2 a){}  //updating velocity every frame
Vec2 Rigid_Body::solveacc(Vec2 f){}  //solve acceleration every frame
Vec2 Rigid_Body::addnforce(Vec2 f){}  //calculating net force

Vec2 Rigid_Body::ForceatPoint(Vec2 f, Vec2 point){} //calculating forces that causes rotation
Vec2 Rigid_Body::changeangloc(Vec2 v){}  //updating angular location every frame
Vec2 Rigid_Body::changeangvel(Vec2 a){}  //updating angular velocity every frame
Vec2 Rigid_Body::changeangacc(Vec2 f){}  //updating angular acceleration every frame