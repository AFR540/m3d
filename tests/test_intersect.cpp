#include <catch2/catch_test_macros.hpp>
#include <m3d/intersect.hpp>

// Tests de intersect_ray_aabb (metodo de los slabs).
//
// Contrato que se comprueba (decisiones de diseño del 23 nov 2026):
//   bool intersect_ray_aabb(const Ray& r, const AABB& b, f32& t_enter, f32& t_exit)
//   - Devuelve true si el RAYO (t >= 0) toca la caja.
//   - t_enter y t_exit son los t "en bruto" del slab: t_enter puede ser
//     negativo si el origen esta dentro de la caja; quien llama decide.
//   - Rozar cuenta como interseccion (t_enter <= t_exit, no <).
//   - r.d debe estar normalizada, asi que t es distancia en unidades del mundo.
//   - Si devuelve false, t_enter y t_exit no tienen un valor definido y
//     los tests no los miran.
//
// Todos los casos usan la misma caja [0,2]^3 y direcciones de longitud 1
// (4/9 + 4/9 + 1/9 = 1), para que coincidan con la prediccion en papel.

namespace
{
    constexpr m3d::AABB kBox{m3d::Vec3{0.0f, 0.0f, 0.0f}, m3d::Vec3{2.0f, 2.0f, 2.0f}};
    constexpr m3d::Vec3 kDiag{2.0f / 3.0f, 2.0f / 3.0f, 1.0f / 3.0f};
}

// Caso 1, normal. Protege la regla central: t_enter = max de las entradas y
// t_exit = min de las salidas. El rayo entra por la cara y = 0 (slab y) y
// sale por la cara x = 2 (slab x): si la funcion se quedara con un solo eje,
// o cogiera el max de las salidas, t_exit daria 6 en vez de 4.5.
TEST_CASE("Rayo-AABB: caso normal, entra por un eje y sale por otro", "[intersect]")
{
    const m3d::Ray r{m3d::Vec3{-1.0f, -2.0f, 0.0f}, kDiag};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE(m3d::intersect_ray_aabb(r, kBox, t_enter, t_exit));
    REQUIRE(m3d::nearly_equal(t_enter, 3.0f));
    REQUIRE(m3d::nearly_equal(t_exit, 4.5f));
    // El punto de entrada debe estar sobre la cara y = 0 de la caja.
    REQUIRE(m3d::nearly_equal(r.o + t_enter * r.d, m3d::Vec3{1.0f, 0.0f, 1.0f}));
}

// Caso 2, origen dentro de la caja. Protege la decision de devolver los t en
// bruto: t_enter es negativo (la "entrada" quedo detras del origen) y t_exit
// positivo. Si la funcion exigiera t_enter >= 0 para dar true, este rayo, que
// claramente esta dentro de la caja, saldria como "no toca".
TEST_CASE("Rayo-AABB: origen dentro de la caja", "[intersect]")
{
    const m3d::Ray r{m3d::Vec3{1.0f, 1.0f, 1.0f}, kDiag};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE(m3d::intersect_ray_aabb(r, kBox, t_enter, t_exit));
    REQUIRE(m3d::nearly_equal(t_enter, -1.5f));
    REQUIRE(m3d::nearly_equal(t_exit, 1.5f));
}

// Caso 3, sentido contrario. El mismo rayo del caso 1 dado la vuelta. La
// RECTA cruza la caja (t_enter = -4.5 <= t_exit = -3), pero todo el tramo
// esta detras del origen. Protege el requisito del manual: no debe dar
// interseccion con t < 0. Falla si la funcion solo mira t_enter <= t_exit.
TEST_CASE("Rayo-AABB: rayo que apunta en sentido contrario", "[intersect]")
{
    const m3d::Ray r{m3d::Vec3{-1.0f, -2.0f, 0.0f}, -kDiag};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE_FALSE(m3d::intersect_ray_aabb(r, kBox, t_enter, t_exit));
}

// Caso 4, rayo paralelo al eje X (d.y = d.z = 0). Protege el uso de 1/0:
// en float IEEE, 1.0f / 0.0f no es un error sino +inf, y el slab de un eje
// paralelo debe salir (-inf, +inf) si el origen esta entre sus planos, o
// vacio si esta fuera. No hay que tratar el 0 con un if aparte para que
// estos dos casos funcionen.
TEST_CASE("Rayo-AABB: rayo paralelo a un eje", "[intersect]")
{
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    SECTION("4a: a la altura de la caja, la cruza")
    {
        const m3d::Ray r{m3d::Vec3{-1.0f, 1.0f, 1.0f}, m3d::Vec3{1.0f, 0.0f, 0.0f}};
        REQUIRE(m3d::intersect_ray_aabb(r, kBox, t_enter, t_exit));
        REQUIRE(m3d::nearly_equal(t_enter, 1.0f));
        REQUIRE(m3d::nearly_equal(t_exit, 3.0f));
    }

    SECTION("4b: por encima de la caja, no la toca")
    {
        const m3d::Ray r{m3d::Vec3{-1.0f, 3.0f, 1.0f}, m3d::Vec3{1.0f, 0.0f, 0.0f}};
        REQUIRE_FALSE(m3d::intersect_ray_aabb(r, kBox, t_enter, t_exit));
    }
}

// Caso 5, roza la caja. El rayo toca solo la arista x = 0, y = 2 en el
// punto (0, 2, 1), en t = 3: ahi t_enter == t_exit exactamente. Protege
// la decision "rozar cuenta" (<=). Con < este test falla.
TEST_CASE("Rayo-AABB: rayo que roza una arista", "[intersect]")
{
    const m3d::Ray r{m3d::Vec3{-2.0f, 0.0f, 0.0f}, kDiag};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE(m3d::intersect_ray_aabb(r, kBox, t_enter, t_exit));
    REQUIRE(m3d::nearly_equal(t_enter, 3.0f));
    REQUIRE(m3d::nearly_equal(t_exit, 3.0f));
}

// Caso 6, la trampa: origen EXACTAMENTE sobre el plano de un slab y
// direccion paralela a ese plano. El rayo recorre la cara de la caja.
// Como rozar cuenta, debe dar true con t de 1 a 3 (lo que tarda en
// recorrer la cara a lo largo de x). Protege contra el NaN que aparece
// en el slab y y contra que std::min/std::max lo propaguen o lo
// descarten segun el orden de sus argumentos. Se prueban las dos caras,
// la del plano max y la del plano min, porque una implementacion puede
// acertar en una por casualidad y fallar en la otra.
TEST_CASE("Rayo-AABB: origen sobre el plano de un slab, direccion paralela", "[intersect]")
{
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    SECTION("6a: sobre la cara y = 2 (plano max)")
    {
        const m3d::Ray r{m3d::Vec3{-1.0f, 2.0f, 1.0f}, m3d::Vec3{1.0f, 0.0f, 0.0f}};
        REQUIRE(m3d::intersect_ray_aabb(r, kBox, t_enter, t_exit));
        REQUIRE(m3d::nearly_equal(t_enter, 1.0f));
        REQUIRE(m3d::nearly_equal(t_exit, 3.0f));
    }

    SECTION("6b: sobre la cara y = 0 (plano min)")
    {
        const m3d::Ray r{m3d::Vec3{-1.0f, 0.0f, 1.0f}, m3d::Vec3{1.0f, 0.0f, 0.0f}};
        REQUIRE(m3d::intersect_ray_aabb(r, kBox, t_enter, t_exit));
        REQUIRE(m3d::nearly_equal(t_enter, 1.0f));
        REQUIRE(m3d::nearly_equal(t_exit, 3.0f));
    }
}
