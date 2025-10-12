#include "animation.h"
#include <memory>
#include <vector>

void Animation::update()
{
    for (auto &obj : objects)
    {
        obj->update();
    }
}

void RotatingCube::update()
{
    cube.transform(dR);
}