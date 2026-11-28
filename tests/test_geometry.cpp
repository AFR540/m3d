#include <catch2/catch_test_macros.hpp>
#include <m3d/geometry.hpp>

// Tests de aabb_contains_point.
//
// Contrato que se comprueba (decisiones de diseño del 28 nov 2026):
//   bool aabb_contains_point(const AABB& box, const Vec3& point)
//   - Rozar cuenta: un punto sobre una cara, arista o esquina esta DENTRO.
//     En cada eje se exige min <= p <= max (con <=, no <).
//   - Basta UN eje fuera de su rango para que el punto este fuera.
//   - Precondicion: box.min <= box.max en los tres ejes (assert). Una caja
//     "al reves" es un bug de quien la construye; no se testea aqui porque
//     un assert que falla aborta el programa de tests.
//
// Todos los casos usan la caja [0,2]^3 y los cuatro puntos de la prediccion
// en papel (A, B, C, D).

namespace
{
    constexpr m3d::AABB kBox{m3d::Vec3{0.0f, 0.0f, 0.0f}, m3d::Vec3{2.0f, 2.0f, 2.0f}};
}

// Punto A, claramente dentro. Protege el caso base: con todas las coordenadas
// estrictamente entre min y max, la funcion debe dar true. Falla si alguna
// comparacion esta invertida (por ejemplo, p > min escrito como p < min).
TEST_CASE("AABB-punto: A, punto interior", "[geometry]")
{
    REQUIRE(m3d::aabb_contains_point(kBox, m3d::Vec3{1.0f, 0.5f, 1.5f}));
}

// Punto B, sobre la cara x = 2. Protege la decision "rozar cuenta" en el lado
// MAX: x vale exactamente box.max.x. Falla si se compara con < en vez de <=
// (es decir, si se escribe p >= max como condicion de "fuera").
TEST_CASE("AABB-punto: B, sobre una cara cuenta como dentro", "[geometry]")
{
    REQUIRE(m3d::aabb_contains_point(kBox, m3d::Vec3{2.0f, 1.0f, 1.0f}));
}

// Punto C, esquina (0, 2, 0): esta en el limite en los TRES ejes a la vez,
// en x y z contra min y en y contra max. Protege "rozar cuenta" en el lado
// MIN, que el caso B no toca, y que varios ejes en el limite a la vez no
// se combinen mal. Falla si se usa p <= min como condicion de "fuera".
TEST_CASE("AABB-punto: C, en una esquina cuenta como dentro", "[geometry]")
{
    REQUIRE(m3d::aabb_contains_point(kBox, m3d::Vec3{0.0f, 2.0f, 0.0f}));
}

// Punto D, fuera solo por z (x e y estan dentro). Protege la regla "basta un
// eje fuera": que un eje falle debe dar false aunque los otros dos esten bien.
// Como el eje que falla es el ULTIMO (z), tambien detecta un bucle que se
// quede corto (por ejemplo i < 2) y no llegue a mirarlo.
TEST_CASE("AABB-punto: D, fuera por un solo eje", "[geometry]")
{
    REQUIRE_FALSE(m3d::aabb_contains_point(kBox, m3d::Vec3{1.0f, 1.0f, 2.5f}));
}

// Punto E, el C con el signo cambiado: (0, -2, 0). x y z siguen en el limite
// min (dentro, porque rozar cuenta), pero y se sale por debajo de min. Protege
// la comprobacion contra MIN para quedarse fuera: los casos A-D pasarian con
// una funcion que solo mirara p > max; esta no.
TEST_CASE("AABB-punto: E, fuera por el lado min con los otros ejes en el limite", "[geometry]")
{
    REQUIRE_FALSE(m3d::aabb_contains_point(kBox, m3d::Vec3{0.0f, -2.0f, 0.0f}));
}

// Punto F, el D con el eje que sale invertido: (1, 1, -2.5). Es el espejo de D
// por el lado min: un solo eje fuera, el ultimo, y por debajo. Junto con D,
// cubre "fuera por un solo eje" en los dos sentidos.
TEST_CASE("AABB-punto: F, fuera por un solo eje, lado min", "[geometry]")
{
    REQUIRE_FALSE(m3d::aabb_contains_point(kBox, m3d::Vec3{1.0f, 1.0f, -2.5f}));
}

// constexpr de verdad. La funcion esta marcada constexpr y recorre los ejes
// con Vec3::operator[] const; esa sobrecarga tiene que ser constexpr para que
// la llamada se pueda evaluar en COMPILACION. STATIC_REQUIRE es un
// static_assert envuelto por Catch2: si deja de ser evaluable en compilacion,
// el fallo es un ERROR DE COMPILACION (no un test rojo), y si compila, cuenta
// como asercion en el informe. Se usan A (dentro) y D (fuera) para cubrir los
// dos valores de retorno.
TEST_CASE("AABB-punto: evaluable en tiempo de compilacion", "[geometry]")
{
    STATIC_REQUIRE(m3d::aabb_contains_point(kBox, m3d::Vec3{1.0f, 0.5f, 1.5f}));
    STATIC_REQUIRE_FALSE(m3d::aabb_contains_point(kBox, m3d::Vec3{1.0f, 1.0f, 2.5f}));
}
