#pragma once

#include <optional>

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Triangle : public Shape {
  public:
    Triangle(const Vector& v0, const Vector& v1, const Vector& v2, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;

  private:
    Vector _v0;
    Vector _v1;
    Vector _v2;
    Material _material;
};
