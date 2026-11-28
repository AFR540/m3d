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

// ---------------------------------------------------------------------------
// Tests de aabb_overlap.
//
// Contrato que se comprueba (decisiones de diseño del 28 nov 2026):
//   bool aabb_overlap(const AABB& a, const AABB& b)
//   - Rozar cuenta: compartir solo una cara, una arista o una esquina es
//     solapar. Por eje: separados si a.max < b.min || b.max < a.min (con <
//     estricto); se solapan si no estan separados.
//   - Basta UN eje separado para que no se solapen; para solapar hacen falta
//     los tres.
//   - Es SIMETRICA: overlap(a, b) == overlap(b, a). Por eso cada caso se
//     comprueba en los dos ordenes. Una condicion que solo mirara "el min de b
//     cae dentro de a" pasaria con un orden y fallaria con el otro.
//
// La caja A es siempre kBox = [0,2]^3; B cambia en cada caso (1 a 5 de la
// prediccion en papel).
// ---------------------------------------------------------------------------

// Caso 1, solape parcial: B = [1,3]^3. Cada caja tiene una esquina dentro de
// la otra. Protege el caso base: true en los tres ejes da true.
TEST_CASE("AABB-AABB: 1, solape parcial", "[geometry]")
{
    const m3d::AABB b{m3d::Vec3{1.0f, 1.0f, 1.0f}, m3d::Vec3{3.0f, 3.0f, 3.0f}};
    REQUIRE(m3d::aabb_overlap(kBox, b));
    REQUIRE(m3d::aabb_overlap(b, kBox));
}

// Caso 2, una dentro de otra: B = [0.5,1.5]^3, entera dentro de A. Ningun
// extremo de A cae dentro de B, asi que una condicion a medias, que solo
// buscara "el min del primer argumento dentro del segundo", daria false con
// el orden (kBox, b) y true con (b, kBox). Comprobar los dos ordenes la caza.
TEST_CASE("AABB-AABB: 2, una caja contenida en la otra", "[geometry]")
{
    const m3d::AABB b{m3d::Vec3{0.5f, 0.5f, 0.5f}, m3d::Vec3{1.5f, 1.5f, 1.5f}};
    REQUIRE(m3d::aabb_overlap(kBox, b));
    REQUIRE(m3d::aabb_overlap(b, kBox));
}

// Caso 3, comparten solo una cara: B = [2,4]x[0,2]x[0,2]. En x, a.max == b.min
// (= 2). Protege "rozar cuenta" en el eje x: falla si la separacion se
// escribe con <= en vez de <.
TEST_CASE("AABB-AABB: 3, comparten solo una cara", "[geometry]")
{
    const m3d::AABB b{m3d::Vec3{2.0f, 0.0f, 0.0f}, m3d::Vec3{4.0f, 2.0f, 2.0f}};
    REQUIRE(m3d::aabb_overlap(kBox, b));
    REQUIRE(m3d::aabb_overlap(b, kBox));
}

// Caso 4, comparten solo una esquina: B = [2,4]^3, el unico punto comun es
// (2, 2, 2). Los TRES ejes estan justo en el limite a la vez. Protege que
// "rozar cuenta" se aplique en cada eje y no solo en uno.
TEST_CASE("AABB-AABB: 4, comparten solo una esquina", "[geometry]")
{
    const m3d::AABB b{m3d::Vec3{2.0f, 2.0f, 2.0f}, m3d::Vec3{4.0f, 4.0f, 4.0f}};
    REQUIRE(m3d::aabb_overlap(kBox, b));
    REQUIRE(m3d::aabb_overlap(b, kBox));
}

// Caso 5, separadas por un solo eje: B = [1,3]x[1,3]x[2.5,4]. En x e y se
// solapan, pero en z hay hueco (A acaba en 2, B empieza en 2.5). Protege
// "basta un eje separado": falla si los ejes se combinan con || (solapa si
// ALGUN eje solapa) en vez de &&. Como el eje separado es z, el ultimo,
// tambien detecta un bucle que no llegue a mirarlo.
TEST_CASE("AABB-AABB: 5, separadas solo en z", "[geometry]")
{
    const m3d::AABB b{m3d::Vec3{1.0f, 1.0f, 2.5f}, m3d::Vec3{3.0f, 3.0f, 4.0f}};
    REQUIRE_FALSE(m3d::aabb_overlap(kBox, b));
    REQUIRE_FALSE(m3d::aabb_overlap(b, kBox));
}

// constexpr de verdad, igual que en aabb_contains_point: si aabb_overlap deja
// de poder evaluarse en compilacion, esto es un error de compilacion. Casos 2
// (true) y 5 (false).
TEST_CASE("AABB-AABB: evaluable en tiempo de compilacion", "[geometry]")
{
    constexpr m3d::AABB inside{m3d::Vec3{0.5f, 0.5f, 0.5f}, m3d::Vec3{1.5f, 1.5f, 1.5f}};
    constexpr m3d::AABB apart{m3d::Vec3{1.0f, 1.0f, 2.5f}, m3d::Vec3{3.0f, 3.0f, 4.0f}};
    STATIC_REQUIRE(m3d::aabb_overlap(kBox, inside));
    STATIC_REQUIRE_FALSE(m3d::aabb_overlap(kBox, apart));
}
