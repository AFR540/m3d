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

// Caso 4, rayo paralelo al eje X (d.y = d.z = 0). Protege el tratamiento
// de d[i] == 0: la funcion no divide en ese eje (asi no puede aparecer
// 0/0 = NaN), sino que mira si el origen esta entre los dos planos del
// slab. Si esta entre ellos, ese eje no limita el intervalo (4a); si esta
// fuera, el rayo no toca nunca la caja (4b).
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

// ---------------------------------------------------------------------------
// Tests de intersect_ray_sphere.
//
// Contrato que se comprueba (decisiones de diseño del 24 nov 2026):
//   bool intersect_ray_sphere(const Ray& r, const Sphere& s, f32& t_enter, f32& t_exit)
//   - Misma firma que intersect_ray_aabb, por coherencia.
//   - t_enter y t_exit son las dos raices "en bruto": t = -b -/+ sqrt(disc).
//   - Devuelve true si el RAYO toca la esfera: discriminante >= 0 y t_exit >= 0.
//   - La tangente cuenta (discriminante 0 -> t_enter == t_exit).
//   - r.d normalizada (A = 1) y radio >= 0, comprobados con assert.
//   - Si devuelve false, los t no tienen valor definido y no se miran.
//
// Datos de la prediccion en papel: misma esfera c = (10,0,0), r = 5, y
// misma direccion d = (1,0,0). Solo cambia el origen. Todo enteros: exacto.
// ---------------------------------------------------------------------------

namespace
{
    constexpr m3d::Sphere kSphere{m3d::Vec3{10.0f, 0.0f, 0.0f}, 5.0f};
    constexpr m3d::Vec3 kX{1.0f, 0.0f, 0.0f};
}

// Caso 1, normal. m = (-10,3,0), b = -10, C = 84, disc = 16 -> t = 6 y 14.
// Protege la formula entera: si falta un termino de C (por ejemplo |m|^2)
// o el signo de -b, los t no salen 6 y 14.
TEST_CASE("Rayo-esfera: caso normal, dos t positivos", "[intersect][sphere]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 3.0f, 0.0f}, kX};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE(m3d::intersect_ray_sphere(r, kSphere, t_enter, t_exit));
    REQUIRE(m3d::nearly_equal(t_enter, 6.0f));
    REQUIRE(m3d::nearly_equal(t_exit, 14.0f));
    // El punto de entrada debe estar sobre la esfera: (6,3,0), a distancia 5 de c.
    REQUIRE(m3d::nearly_equal(r.o + t_enter * r.d, m3d::Vec3{6.0f, 3.0f, 0.0f}));
}

// Caso 2, origen dentro (el que pide el manual). m = (-3,0,0), b = -3,
// C = -16 (negativo: origen dentro), disc = 25 -> t = -2 y 8. Protege la
// decision de los t en bruto: true con t_enter negativo. Falla si la
// funcion exige t_enter >= 0, o si se equivoca el signo de C (en papel
// salio disc = -7 en el primer intento por eso).
TEST_CASE("Rayo-esfera: origen dentro de la esfera", "[intersect][sphere]")
{
    const m3d::Ray r{m3d::Vec3{7.0f, 0.0f, 0.0f}, kX};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE(m3d::intersect_ray_sphere(r, kSphere, t_enter, t_exit));
    REQUIRE(m3d::nearly_equal(t_enter, -2.0f));
    REQUIRE(m3d::nearly_equal(t_exit, 8.0f));
}

// Caso 3, esfera detras. m = (10,0,0), b = 10, disc = 25 -> t = -15 y -5.
// La RECTA cruza, pero los dos t son negativos: el rayo no toca. Protege
// la condicion t_exit >= 0 y el signo de -b (en papel salio 10 +- 5 en
// el primer intento, que habria dado "toca a 5 y 15").
TEST_CASE("Rayo-esfera: esfera detras del origen", "[intersect][sphere]")
{
    const m3d::Ray r{m3d::Vec3{20.0f, 0.0f, 0.0f}, kX};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE_FALSE(m3d::intersect_ray_sphere(r, kSphere, t_enter, t_exit));
}

// Caso 4, tangente. m = (-10,5,0), b = -10, C = 100, disc = 0 -> t = 10.
// Protege la decision "la tangente cuenta": con disc < 0 -> false (y no
// <= 0) da true, y los dos t coinciden en el punto de contacto (10,5,0).
TEST_CASE("Rayo-esfera: rayo tangente", "[intersect][sphere]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 5.0f, 0.0f}, kX};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE(m3d::intersect_ray_sphere(r, kSphere, t_enter, t_exit));
    REQUIRE(m3d::nearly_equal(t_enter, 10.0f));
    REQUIRE(m3d::nearly_equal(t_exit, 10.0f));
}

// Caso 5, fallo. m = (-10,6,0), b = -10, C = 111, disc = -11.
// Protege la salida temprana: sin ella, sqrt(-11) es NaN y el resultado
// dependeria de como se comparen los NaN.
TEST_CASE("Rayo-esfera: rayo que no toca", "[intersect][sphere]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 6.0f, 0.0f}, kX};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE_FALSE(m3d::intersect_ray_sphere(r, kSphere, t_enter, t_exit));
}

// Caso 6, la trampa de precision: esfera lejana (a 10000 unidades) y
// pequeña (r = 1), rayo por el centro. Exacto: b = -10000, C = 10^8 - 1,
// disc = 1 -> t = 9999 y 10001. En float, 10^8 - 1 no cabe (7 cifras
// significativas, separacion de 8 entre floats cerca de 10^8) y se
// redondea a 10^8: con disc = b*b - C sale 0 y el rayo pareceria tangente
// en t = 10000. Protege la decision de usar el discriminante estable,
// r^2 - |m - b*d|^2, que no eleva al cuadrado el 10000 antes de restar.
TEST_CASE("Rayo-esfera: esfera lejana y pequeña (precision del discriminante)", "[intersect][sphere]")
{
    const m3d::Sphere s{m3d::Vec3{10000.0f, 0.0f, 0.0f}, 1.0f};
    const m3d::Ray r{m3d::Vec3{0.0f, 0.0f, 0.0f}, kX};
    m3d::f32 t_enter{0.0f};
    m3d::f32 t_exit{0.0f};

    REQUIRE(m3d::intersect_ray_sphere(r, s, t_enter, t_exit));
    // 9999 y 10000 difieren un 1e-4 relativo, mas que la tolerancia de 1e-5
    // de nearly_equal: el test si distingue "tangente" de "dos cortes".
    REQUIRE(m3d::nearly_equal(t_enter, 9999.0f));
    REQUIRE(m3d::nearly_equal(t_exit, 10001.0f));
}

// ---------------------------------------------------------------------------
// Tests de intersect_ray_plane.
//
// Contrato que se comprueba (decisiones de diseño del 27 nov 2026):
//   bool intersect_ray_plane(const Ray& r, const Plane& p, f32& t)
//   - Plane guarda normal n y k: el plano son los puntos con dot(n, x) = k.
//   - t = (k - dot(n, o)) / dot(n, d), en bruto. Devuelve true si el RAYO
//     toca el plano: t >= 0 (la recta puede cortar detras y no contar).
//   - Dos caras: cuenta llegar por delante (dot(n,d) < 0) y por detras
//     (dot(n,d) > 0). Quien quiera una sola cara mira el signo de dot(n,d).
//   - Rayo paralelo (dot(n,d) ~ 0, con margen): no se divide. Origen fuera
//     del plano -> false; origen sobre el plano (rayo contenido) -> true
//     con t = 0, el primer punto del rayo que esta en el plano.
//   - r.d y n normalizadas, comprobado con assert.
//   - Si devuelve false, t no tiene valor definido y no se mira.
//
// Datos de la prediccion en papel (hecha antes de escribir codigo): plano
// y = 2, n = (0,1,0), k = 2. Las direcciones (0.6, 0.8, 0) tienen longitud 1.
// Las letras son las de la prediccion, que se dio desordenada.
// ---------------------------------------------------------------------------

namespace
{
    const m3d::Plane kPlane{m3d::Vec3{0.0f, 1.0f, 0.0f}, 2.0f};
}

// Caso C, corta por delante. dot(n,d) = -0.8 (va contra la normal: llega
// por la cara delantera). t = (2 - 6) / (-0.8) = 5, punto (3,2,0).
// Protege la formula y sus dos signos: si se pierde uno, t sale -5 y la
// funcion diria que no toca.
TEST_CASE("Rayo-plano: corta por la cara delantera", "[intersect][plane]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 6.0f, 0.0f}, m3d::Vec3{0.6f, -0.8f, 0.0f}};
    m3d::f32 t{0.0f};

    REQUIRE(m3d::intersect_ray_plane(r, kPlane, t));
    REQUIRE(m3d::nearly_equal(t, 5.0f));
    REQUIRE(m3d::nearly_equal(r.o + t * r.d, m3d::Vec3{3.0f, 2.0f, 0.0f}));
}

// Caso D, corta por la cara trasera. dot(n,d) = +0.8, t = 2 / 0.8 = 2.5,
// punto (1.5,2,0). Protege la decision "dos caras": falla si la funcion
// descarta dot(n,d) > 0 (backface culling dentro de la interseccion).
TEST_CASE("Rayo-plano: corta por la cara trasera (dos caras)", "[intersect][plane]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 0.0f, 0.0f}, m3d::Vec3{0.6f, 0.8f, 0.0f}};
    m3d::f32 t{0.0f};

    REQUIRE(m3d::intersect_ray_plane(r, kPlane, t));
    REQUIRE(m3d::nearly_equal(t, 2.5f));
    REQUIRE(m3d::nearly_equal(r.o + t * r.d, m3d::Vec3{1.5f, 2.0f, 0.0f}));
}

// Caso A, el plano queda detras. t = (2 - 6) / 0.8 = -5: la RECTA corta
// en (-3,2,0), pero detras del origen. Protege la condicion t >= 0, el
// error de recta frente a rayo del 23 y el 24 nov. Falla si la funcion
// solo mira que dot(n,d) no sea 0.
TEST_CASE("Rayo-plano: plano detras del origen", "[intersect][plane]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 6.0f, 0.0f}, m3d::Vec3{0.6f, 0.8f, 0.0f}};
    m3d::f32 t{0.0f};

    REQUIRE_FALSE(m3d::intersect_ray_plane(r, kPlane, t));
}

// Caso E, paralelo por fuera (el test "rayo paralelo al plano" del manual).
// dot(n,d) = 0 y el origen esta 3 por encima: sin el if, la division da
// (-3) / 0 = -inf. Protege que el caso paralelo se trate aparte y de false.
TEST_CASE("Rayo-plano: rayo paralelo fuera del plano", "[intersect][plane]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 5.0f, 0.0f}, m3d::Vec3{1.0f, 0.0f, 0.0f}};
    m3d::f32 t{0.0f};

    REQUIRE_FALSE(m3d::intersect_ray_plane(r, kPlane, t));
}

// Caso B, la trampa del dia: rayo contenido en el plano. dot(n,d) = 0 y
// dot(n,o) = k: infinitos t valen y sin el if sale 0 / 0 = NaN. Protege
// la decision "true con t = 0": el origen ya esta en el plano. Tambien
// comprueba que t no se queda en NaN ni en inf (o + t*d seria basura).
TEST_CASE("Rayo-plano: rayo contenido en el plano", "[intersect][plane]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 2.0f, 0.0f}, m3d::Vec3{1.0f, 0.0f, 0.0f}};
    m3d::f32 t{-1.0f}; // valor de partida distinto de 0: el test exige que la funcion lo escriba

    REQUIRE(m3d::intersect_ray_plane(r, kPlane, t));
    REQUIRE(t == 0.0f);
}

// Extra, fuera de la prediccion en papel: rayo CASI paralelo. Es el caso E
// inclinado un pelin hacia abajo, dot(n,d) = -1e-6. El choque es real:
// t = (2 - 5) / (-1e-6) = 3 000 000. Protege la decision de que el margen
// del caso paralelo sea muy pequeño (1e-15): con un margen tipico como
// 1e-5, este rayo se trataria como paralelo y daria false, perdiendo un
// choque que existe. La d se queda normalizada en float: 1 + 1e-12 redondea a 1.
TEST_CASE("Rayo-plano: rayo casi paralelo, choque real muy lejos", "[intersect][plane]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 5.0f, 0.0f}, m3d::Vec3{1.0f, -1e-6f, 0.0f}};
    m3d::f32 t{0.0f};

    REQUIRE(m3d::intersect_ray_plane(r, kPlane, t));
    REQUIRE(m3d::nearly_equal(t, 3.0e6f));
}

// Margen del caso contenido: rayo paralelo con el origen 1e-6 por encima
// del plano (y = 2.000001). Como n esta normalizada, dot(n,o) - k es la
// distancia del origen al plano en unidades del mundo: 1e-6 es ruido de
// redondeo, del orden de la separacion entre floats cerca de 2. Protege
// la decision "con margen tambien" en dot(n,o) == k (27 nov): con una
// comparacion exacta, o con un margen por debajo de la precision del
// float, este rayo pegado al plano saldria como "no toca".
TEST_CASE("Rayo-plano: paralelo a 1e-6 del plano cuenta como contenido", "[intersect][plane]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 2.000001f, 0.0f}, m3d::Vec3{1.0f, 0.0f, 0.0f}};
    m3d::f32 t{-1.0f};

    REQUIRE(m3d::intersect_ray_plane(r, kPlane, t));
    REQUIRE(t == 0.0f);
}

// Contrapartida: el margen no puede ser tan grande que se coma un caso
// claro. Paralelo a 0.001 del plano: esta fuera y nunca lo toca. Protege
// que el margen sea pequeño: falla si se usa, por ejemplo, 1e-2.
TEST_CASE("Rayo-plano: paralelo a 0.001 del plano no lo toca", "[intersect][plane]")
{
    const m3d::Ray r{m3d::Vec3{0.0f, 2.001f, 0.0f}, m3d::Vec3{1.0f, 0.0f, 0.0f}};
    m3d::f32 t{0.0f};

    REQUIRE_FALSE(m3d::intersect_ray_plane(r, kPlane, t));
}
