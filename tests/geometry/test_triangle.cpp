#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/triangle.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

// Triangle: V0=(0,0,5), V1=(1,0,5), V2=(0,1,5)
// edge1=(1,0,0), edge2=(0,1,0), geometric normal=(0,0,1)
// Ray direction (0,0,1) dot geometric normal = 1 > 0 → flip → returned normal=(0,0,-1)
// Möller-Trumbore: t=5, u=0.1, v=0.1
TEST_CASE("a ray through the triangle hits at t=5, point (0.1,0.1,5), normal (0,0,-1)", "[triangle]") {
    Ray ray(Vector(0.1, 0.1, 0), Vector(0, 0, 1));
    Triangle triangle(Vector(0, 0, 5), Vector(1, 0, 5), Vector(0, 1, 5), Material(Colour(0, 1, 0)));

    auto hit = triangle.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5.0, tolerance));
    requireVectorsEqual(hit->point, Vector(0.1, 0.1, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material.colour(), Colour(0, 1, 0));
}

TEST_CASE("a ray that misses the triangle returns no hit", "[triangle]") {
    Ray ray(Vector(2, 2, 0), Vector(0, 0, 1));
    Triangle triangle(Vector(0, 0, 5), Vector(1, 0, 5), Vector(0, 1, 5), Material(Colour(0, 1, 0)));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

// Triangle at z=-5: same vertices shifted. Ray going +z from origin never reaches it.
// t = -5 (behind the origin) → no hit.
TEST_CASE("a triangle behind the ray returns no hit", "[triangle]") {
    Ray ray(Vector(0.1, 0.1, 0), Vector(0, 0, 1));
    Triangle triangle(Vector(0, 0, -5), Vector(1, 0, -5), Vector(0, 1, -5), Material(Colour(0, 1, 0)));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}
