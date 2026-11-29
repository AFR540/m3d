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

// Tests de closest_point_on_segment.
//
// Contrato que se comprueba (decisiones de diseño del 29 nov 2026):
//   Vec3 closest_point_on_segment(const Vec3& point, const Segment& segment, f32& t)
//   - t = dot(p - a, d) / dot(d, d), con d = b - a SIN normalizar, de modo que
//     t es una fraccion del segmento (sin unidades): 0 en a, 1 en b.
//   - t se recorta a [0,1]: es un SEGMENTO, no una recta.
//   - t devuelta = t RECORTADA, de modo que siempre a + t*d == punto devuelto.
//   - a == b (segmento degenerado) es un caso legitimo, no un error: devuelve
//     a y t = 0, sin dividir 0/0 (que daria NaN y el recorte no lo arreglaria).
//
// Segmento comun: a = (0,0,0), b = (4,0,0), y los cinco puntos de la
// prediccion en papel P1..P5, hecha ANTES de ejecutar. Todos los valores
// esperados (t = 0, 0.625, 0.75, 1; coordenadas 2.5, 3, 4) son exactos en
// float (fracciones con denominador potencia de 2), por eso se compara con ==.

namespace
{
    constexpr m3d::Segment kSeg{m3d::Vec3{0.0f, 0.0f, 0.0f}, m3d::Vec3{4.0f, 0.0f, 0.0f}};
}

// P1: p coincide con el extremo b. t sin recortar ya es 1 exacto. Protege el
// borde superior del intervalo: el recorte no debe tocar t = 1 ni el punto.
TEST_CASE("Punto-segmento: P1, p es exactamente el extremo b", "[geometry]")
{
    m3d::f32 t{-1.0f};
    const m3d::Vec3 q = m3d::closest_point_on_segment(m3d::Vec3{4.0f, 0.0f, 0.0f}, kSeg, t);
    REQUIRE(t == 1.0f);
    REQUIRE(q == m3d::Vec3{4.0f, 0.0f, 0.0f});
}

// P2: p se proyecta DESPUES de b (t sin recortar = 1.5). Protege el recorte
// por arriba: sin el, el resultado seria (6,0,0), que esta en la recta pero
// fuera del segmento. Comprueba tambien que t devuelta es la recortada (1),
// no la original (1.5).
TEST_CASE("Punto-segmento: P2, proyeccion despues de b se recorta a b", "[geometry]")
{
    m3d::f32 t{-1.0f};
    const m3d::Vec3 q = m3d::closest_point_on_segment(m3d::Vec3{6.0f, 1.0f, 0.0f}, kSeg, t);
    REQUIRE(t == 1.0f);
    REQUIRE(q == m3d::Vec3{4.0f, 0.0f, 0.0f});
}

// P3: p fuera de la recta, con y y z distintos de 0, que se proyecta en medio
// (t = 10/16 = 5/8). Es el caso general: protege la formula de t (dividir
// entre dot(d,d), no entre |d| ni nada) y que el punto se construya como
// a + t*d. Si se usara p en vez de d (t*p) saldria (1.5625, -0.625, 1.25),
// el error de la prediccion en papel.
TEST_CASE("Punto-segmento: P3, proyeccion en medio desde fuera de la recta", "[geometry]")
{
    m3d::f32 t{-1.0f};
    const m3d::Vec3 q = m3d::closest_point_on_segment(m3d::Vec3{2.5f, -1.0f, 2.0f}, kSeg, t);
    REQUIRE(t == 0.625f);
    REQUIRE(q == m3d::Vec3{2.5f, 0.0f, 0.0f});
}

// P4: p se proyecta ANTES de a (t sin recortar = -0.5). Protege el recorte
// por abajo, el simetrico de P2: sin el, saldria (-2,0,0). t devuelta = 0.
TEST_CASE("Punto-segmento: P4, proyeccion antes de a se recorta a a", "[geometry]")
{
    m3d::f32 t{-1.0f};
    const m3d::Vec3 q = m3d::closest_point_on_segment(m3d::Vec3{-2.0f, 0.0f, 5.0f}, kSeg, t);
    REQUIRE(t == 0.0f);
    REQUIRE(q == m3d::Vec3{0.0f, 0.0f, 0.0f});
}

// P5: p esta SOBRE el segmento, en su interior. El punto mas cercano es el
// propio p (distancia 0). Protege que un punto ya en el segmento se devuelva
// tal cual, sin desplazarlo.
TEST_CASE("Punto-segmento: P5, p sobre el segmento se devuelve tal cual", "[geometry]")
{
    m3d::f32 t{-1.0f};
    const m3d::Vec3 q = m3d::closest_point_on_segment(m3d::Vec3{3.0f, 0.0f, 0.0f}, kSeg, t);
    REQUIRE(t == 0.75f);
    REQUIRE(q == m3d::Vec3{3.0f, 0.0f, 0.0f});
}

// LA TRAMPA: a == b, segmento de longitud 0. dot(d,d) = 0 y la formula daria
// 0/0 = NaN. Protege la rama especial: debe devolver a (el "segmento" es un
// punto, asi que es el mas cercano a cualquier p) y t = 0. Se usa un p
// cualquiera, lejos y fuera de los ejes, para que no haya casualidades.
// t != t es la forma portable de detectar NaN: NaN es lo unico distinto de si
// mismo.
TEST_CASE("Punto-segmento: a == b devuelve a con t = 0, sin NaN", "[geometry]")
{
    const m3d::Segment degenerate{m3d::Vec3{1.0f, 1.0f, 1.0f}, m3d::Vec3{1.0f, 1.0f, 1.0f}};
    m3d::f32 t{-1.0f};
    const m3d::Vec3 q = m3d::closest_point_on_segment(m3d::Vec3{5.0f, 0.0f, 0.0f}, degenerate, t);
    REQUIRE_FALSE(t != t);
    REQUIRE(t == 0.0f);
    REQUIRE(q == m3d::Vec3{1.0f, 1.0f, 1.0f});
}

// Invariante de la decision D2 (t devuelta = t recortada): para los cinco
// puntos, t queda en [0,1] y a + t*d reconstruye exactamente el punto
// devuelto. Si la funcion devolviera la t original, P2 y P4 romperian esto.
TEST_CASE("Punto-segmento: t en [0,1] y a + t*d == punto devuelto", "[geometry]")
{
    const m3d::Vec3 points[] = {
        {4.0f, 0.0f, 0.0f}, {6.0f, 1.0f, 0.0f}, {2.5f, -1.0f, 2.0f},
        {-2.0f, 0.0f, 5.0f}, {3.0f, 0.0f, 0.0f}};
    for (const m3d::Vec3 &p : points)
    {
        m3d::f32 t{-1.0f};
        const m3d::Vec3 q = m3d::closest_point_on_segment(p, kSeg, t);
        REQUIRE(t >= 0.0f);
        REQUIRE(t <= 1.0f);
        REQUIRE(kSeg.a + t * kSeg.d == q);
    }
}

// constexpr de verdad: si closest_point_on_segment deja de poder evaluarse en
// compilacion, esto es un error de COMPILACION, no un test rojo. Como la
// funcion escribe t por referencia, se envuelve en una lambda constexpr que
// declara su propia t. Casos P3 (en medio) y P2 (recortado).
TEST_CASE("Punto-segmento: evaluable en tiempo de compilacion", "[geometry]")
{
    constexpr auto closest = [](m3d::Vec3 p) {
        m3d::f32 t{};
        return m3d::closest_point_on_segment(p, kSeg, t);
    };
    STATIC_REQUIRE(closest(m3d::Vec3{2.5f, -1.0f, 2.0f}) == m3d::Vec3{2.5f, 0.0f, 0.0f});
    STATIC_REQUIRE(closest(m3d::Vec3{6.0f, 1.0f, 0.0f}) == m3d::Vec3{4.0f, 0.0f, 0.0f});
}
