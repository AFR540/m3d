#include <catch2/catch_test_macros.hpp>
#include <m3d/mat3.hpp>
#include <m3d/mat4.hpp> // para comprobar colisiones de nombres de funciones, pero no se usa

TEST_CASE("Mat3: Construccion matriz", "[mat3]")
{
    m3d::Mat3 m = {{1, 0, 2}, {2, 1, 0}, {0, 4, 1}};
    REQUIRE(m.cols[0][0] == 1);
    REQUIRE(m.cols[1][1] == 1);
    REQUIRE(m.cols[2][2] == 1);
    REQUIRE(m.cols[2][1] == 4);

    m3d::Mat3 identity{};
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (j == i)
            {
                REQUIRE(identity.cols[i][j] == 1.0f);
            }
            else
            {
                REQUIRE(identity.cols[i][j] == 0.0f);
            }
        }
    }

    REQUIRE(m3d::Mat3{} == m3d::identity_3());
}

TEST_CASE("Mat3: Operaciones matriz", "[mat3]")
{
    m3d::Mat3 m = {{1, 0, 2}, {2, 1, 0}, {0, 4, 1}};
    m3d::Vec3 v = {1, 2, -1};

    m3d::Vec3 rv = {5, -2, 1};
    REQUIRE(m3d::nearly_equal(m * v, rv));

    m3d::Mat3 m2 = {{2, 1, 0}, {0, -1, 2}, {1, 0, 1}};
    m3d::Mat3 rm = {{4, 1, 4}, {-2, 7, 2}, {1, 4, 3}};
    REQUIRE(m3d::nearly_equal(m * m2, rm));
}

TEST_CASE("Mat3: Propiedades matriz", "[mat3]")
{
    m3d::Mat3 A = {{1, 0, 2}, {2, 1, 0}, {0, 4, 1}};
    m3d::Mat3 B = {{2, 1, 0}, {0, -1, 2}, {1, 0, 1}};
    m3d::Mat3 C = {{1.4f, -3.2f, 0.0f}, {-2.5f, 11.7f, -4.2f}, {-5.0f, 6.0f, 1.2f}};
    m3d::Vec3 v = {1, 2, -1};

    REQUIRE(nearly_equal((A * B) * C, A * (B * C)));
    REQUIRE(nearly_equal((A * B) * v, A * (B * v)));
    REQUIRE_FALSE(nearly_equal(A * B, B * A));

    REQUIRE(nearly_equal(C, C * m3d::identity_3()));
    REQUIRE(m3d::identity_3() * C == C);
}

TEST_CASE("Mat3: Determinante", "[mat3]")
{
    m3d::Mat3 M = {{2, 1, 0}, {0, 3, 1}, {1, 2, 1}};

    REQUIRE(m3d::determinant(M) == 3.0f);
    REQUIRE(m3d::determinant(m3d::identity_3()) == 1.0f);
    REQUIRE(m3d::determinant(m3d::Mat3{{1, 2, 3}, {1, 2, 3}, {4, 3, 8}}) == 0.0f);
    REQUIRE(m3d::determinant(m3d::Mat3{{1, 0, 0}, {0, 2, 0}, {0, 0, 8}}) == 16.0f);

    REQUIRE(m3d::determinant(m3d::Mat3{{1, 0, 3}, {4, 1, 0}, {-1, 1, 2}}) == 17.0f);
    REQUIRE(m3d::determinant(m3d::Mat3{{2, 0, 3}, {0, 1, 0}, {3, 1, 2}}) == -5.0f);
    REQUIRE(m3d::determinant(m3d::Mat3{{2, 1, 3}, {0, 4, 0}, {3, -1, 2}}) == -20.0f);
    REQUIRE(m3d::determinant(m3d::Mat3{{2, 1, 0}, {0, 4, 1}, {3, -1, 1}}) == 13.0f);
}

TEST_CASE("Mat3: Traspuesta de una matriz", "[mat3]")
{
    m3d::Mat3 A = {{1, 0, 2}, {2, 1, 0}, {0, 4, 1}};
    m3d::Mat3 A_T = {{1, 2, 0}, {0, 1, 4}, {2, 0, 1}};
    m3d::Mat3 B = {{2, 1, 0}, {0, -1, 2}, {1, 0, 1}};

    REQUIRE(transpose(A) == A_T);
    REQUIRE(transpose(transpose(A)) == A);
    REQUIRE(transpose(m3d::identity_3()) == m3d::identity_3());
    REQUIRE(transpose(A * B) == transpose(B) * transpose(A));
}

TEST_CASE("Mat3: Inversa de una matriz", "[mat3]")
{
    m3d::Mat3 M{{2, 1, 0}, {0, 3, 1}, {1, 2, 1}};
    m3d::Mat3 N{{2, 1.5, 10}, {0, 1, 1}, {4, -1.2, -8.1}};

    REQUIRE(nearly_equal(inverse(M).cols[1], m3d::Vec3{1.0f / 3.0f, 2.0f / 3.0f, -2.0f / 3.0f}));
    REQUIRE(nearly_equal(transpose(inverse(M)).cols[1], m3d::Vec3{-1.0f / 3.0f, 2.0f / 3.0f, -1.0f}));
    REQUIRE(nearly_equal(M * inverse(M), m3d::identity_3()));
    REQUIRE(nearly_equal(inverse(M) * M, m3d::identity_3()));
    REQUIRE(m3d::nearly_equal(m3d::determinant(inverse(M)), 1.0f / m3d::determinant(M)));
    REQUIRE(nearly_equal(inverse(inverse(M)), M));
    REQUIRE(nearly_equal(inverse(M * N), inverse(N) * inverse(M)));
    REQUIRE_FALSE(nearly_equal(inverse(M * N), inverse(M) * inverse(N)));

    STATIC_REQUIRE(inverse(m3d::identity_3()) == m3d::identity_3());
}
