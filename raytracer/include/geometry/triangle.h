#pragma once

#include "geometry/shape.h"

#include <memory>

class Triangle : public Shape {
public:
    Triangle(
        const Vector& first,
        const Vector& second,
        const Vector& third,
        std::shared_ptr<Material> material
    );

    std::optional<HitInfo> hit(const Ray& ray) const override;

private:
    Vector _first;
    Vector _edge1;
    Vector _edge2;
    Vector _normal;
    std::shared_ptr<Material> _material;
};
