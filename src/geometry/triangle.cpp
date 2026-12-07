#include "geometry/triangle.h"

#include <stdexcept>
#include <utility>

Triangle::Triangle(
    const Vector& first,
    const Vector& second,
    const Vector& third,
    std::shared_ptr<Material> material
) : _first(first),
    _edge1(second - first),
    _edge2(third - first),
    _normal(_edge1.cross(_edge2)),
    _material(std::move(material)) {
    if (_normal.length() == 0) {
        throw std::invalid_argument("Triangle corners must not be collinear");
    }
    if (!_material) {
        throw std::invalid_argument("Triangle material must not be null");
    }
    _normal = _normal.normalised();
}

std::optional<HitInfo> Triangle::hit(const Ray& ray) const {
    const Vector directionCrossEdge2 = ray.direction().cross(_edge2);
    const double determinant = _edge1.dot(directionCrossEdge2);
    if (determinant == 0) {
        return std::nullopt;
    }

    const double inverseDeterminant = 1.0 / determinant;
    const Vector fromFirst = ray.origin() - _first;
    const double u = fromFirst.dot(directionCrossEdge2) * inverseDeterminant;
    if (u < 0 || u > 1) {
        return std::nullopt;
    }

    const Vector fromFirstCrossEdge1 = fromFirst.cross(_edge1);
    const double v =
        ray.direction().dot(fromFirstCrossEdge1) * inverseDeterminant;
    if (v < 0 || u + v > 1) {
        return std::nullopt;
    }

    const double t = _edge2.dot(fromFirstCrossEdge1) * inverseDeterminant;
    if (t <= 0) {
        return std::nullopt;
    }

    return HitInfo{t, ray.at(t), _normal, _material};
}
