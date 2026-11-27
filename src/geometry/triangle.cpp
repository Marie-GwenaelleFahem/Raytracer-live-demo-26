#include "geometry/triangle.h"

#include <cmath>
#include <optional>

#include "geometry/hit.h"

static constexpr double EPSILON = 1e-8;

Triangle::Triangle(const Vector& v0, const Vector& v1, const Vector& v2, const Material& material)
    : _v0(v0), _v1(v1), _v2(v2), _material(material) {}

std::optional<Hit> Triangle::hit(const Ray& ray) const {
    Vector edge1 = _v1 - _v0;
    Vector edge2 = _v2 - _v0;

    Vector h = ray.direction().cross(edge2);
    double a = edge1.dot(h);

    if (std::abs(a) < EPSILON) {
        return std::nullopt;
    }

    double f = 1.0 / a;
    Vector s = ray.origin() - _v0;
    double u = f * s.dot(h);

    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }

    Vector q = s.cross(edge1);
    double v = f * ray.direction().dot(q);

    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }

    double t = f * edge2.dot(q);
    if (t <= 0.0) {
        return std::nullopt;
    }

    Vector point = ray.at(t);
    Vector normal = edge1.cross(edge2).normalised();

    // Face the normal toward the incoming ray so shading is correct from either side.
    if (ray.direction().dot(normal) > 0.0) {
        normal = -1.0 * normal;
    }

    return Hit{t, point, normal, _material};
}
