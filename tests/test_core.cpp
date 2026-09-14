#include <catch2/catch_test_macros.hpp>
#include <m3d/core.hpp>

TEST_CASE("Conversiones de tipos", "[core]")
{
    REQUIRE(m3d::nearly_equal(0.1f + 0.2f, 0.3f, 0.001f));
    REQUIRE(m3d::nearly_equal(m3d::radians(180.0f), m3d::kPi, 0.001f));
    REQUIRE(m3d::nearly_equal(m3d::degrees(m3d::kPi), 180.0f, 0.001f));
    REQUIRE(m3d::nearly_equal(m3d::radians(2.0f * 180.0f), m3d::kTwoPi, 0.001f));
    REQUIRE(m3d::nearly_equal(m3d::degrees(m3d::kTwoPi), 360.0f, 0.00001f));
}
