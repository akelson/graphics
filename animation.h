#pragma once

#include "animation.h"
#include "matrix.h"
#include "wireframe.h"
#include "rotation.h"
#include <memory>
#include <vector>

struct Object
{
    virtual ~Object() = default;
    virtual void update() = 0;
};

struct Animation
{
    std::vector<std::shared_ptr<Object>> objects;

    void update();
};

struct RotatingCube : public Object
{
    RotatingCube(const Vector<float, 3> cube_size, Vector<float, 3> x0, Matrix<float, 3, 3> dR) : 
        cube(cube_wireframe().cast<float>()),
        dR(dR)
    {
        cube.translate(x0);
        cube.transform(DiagonalMatrix(cube_size));
    }

    void update() override;
    
    Wireframe<float> cube = cube_wireframe().cast<float>();
    Matrix<float, 3, 3> dR;
};