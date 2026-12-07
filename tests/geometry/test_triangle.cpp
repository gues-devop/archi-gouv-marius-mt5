#include "geometry/triangle.h"
#include "material/flat_shader.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <memory>

TEST_CASE("triangle returns the hit point, distance, normal, and material") {
    const auto material = std::make_shared<FlatShader>(Colour(1, 0, 0));
    const Triangle triangle(
        Vector(1, 1, 0),
        Vector(3, 1, 0),
        Vector(1, 3, 0),
        material
    );
    const Ray ray(Vector(1.5, 1.5, 4), Vector(0, 0, -2));

    const std::optional<HitInfo> hitInfo = triangle.hit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE(hitInfo->t == Catch::Approx(2));
    REQUIRE(hitInfo->point.x() == Catch::Approx(1.5));
    REQUIRE(hitInfo->point.y() == Catch::Approx(1.5));
    REQUIRE(hitInfo->point.z() == Catch::Approx(0));
    REQUIRE(hitInfo->normal.x() == Catch::Approx(0));
    REQUIRE(hitInfo->normal.y() == Catch::Approx(0));
    REQUIRE(hitInfo->normal.z() == Catch::Approx(1));
    REQUIRE(hitInfo->material == material);
}

TEST_CASE("triangle misses a ray outside its corners") {
    const Triangle triangle(
        Vector(1, 1, 0),
        Vector(3, 1, 0),
        Vector(1, 3, 0),
        std::make_shared<FlatShader>(Colour(1, 0, 0))
    );
    const Ray ray(Vector(3, 3, 4), Vector(0, 0, -1));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("triangle does not hit behind the ray") {
    const Triangle triangle(
        Vector(1, 1, 0),
        Vector(3, 1, 0),
        Vector(1, 3, 0),
        std::make_shared<FlatShader>(Colour(1, 0, 0))
    );
    const Ray ray(Vector(1.5, 1.5, -4), Vector(0, 0, -2));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}
