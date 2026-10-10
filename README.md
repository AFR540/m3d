[![CI Status](https://github.com/AFR540/m3d/actions/workflows/ci.yml/badge.svg)](https://github.com/AFR540/m3d/actions)

# m3d

Este proyecto consiste en una pequeña biblioteca de matemáticas 3D para gráficos en tiempo real.

## Instalación

Para configurar el repo una vez clonado, desde la carpeta raíz del proyecto:

1- cmake -S . -B build
2- cmake --build build --config Release

## Diseño

Las decisiones de diseño de la biblioteca, como por qué `Vec2`, `Vec3` y `Vec4` son tipos independientes y no una plantilla, están en [docs/DESIGN.md](docs/DESIGN.md).

## Convenciones

### `normalize` y el vector nulo

`normalize(v)` tiene como precondición que `v` no sea (casi) nulo: `length_squared(v)` debe ser mayor o igual que `1e-12`, es decir, la longitud de `v` debe ser de al menos `1e-6`. Se comprueba con `nearly_equal(length_squared(v), 0.0f, 1e-12f, 1e-12f)`, es decir, exigiendo que `length_squared(v)` no sea casi cero con una tolerancia de `1e-12`.

- En Debug, si no se cumple, salta un `assert` y el programa se detiene.
- En Release (`NDEBUG`) no se comprueba nada: el resultado es NaN o un valor sin sentido, y el NaN se propaga a todo lo que lo use.

Quien llama es responsable de comprobar la longitud antes de normalizar un vector que pueda ser nulo. Se eligió así para no pagar una comprobación en cada llamada en Release y no depender de excepciones.

### `reflect` y la normal unitaria

`reflect(v, n)` tiene como precondición que `n` sea unitaria: `length_squared(n)` debe ser casi `1`. Se comprueba con `nearly_equal(length_squared(n), 1.0f)`, con las tolerancias por defecto de `nearly_equal` (`1e-5` relativa y `1e-5` absoluta). Se compara `length_squared` y no `length` para no calcular una raíz, y así `reflect` puede seguir siendo `constexpr`.

- En Debug, si no se cumple, salta un `assert` y el programa se detiene.
- En Release (`NDEBUG`) no se comprueba nada y el resultado es erróneo pero plausible: no da NaN, da un vector con aspecto razonable. Por ejemplo, `reflect({1,-1,0}, {0,2,0})` devuelve `{1,7,0}` en lugar de `{1,1,0}`, porque la longitud de `n` entra dos veces en la fórmula y la componente normal queda escalada por `|n|²`.

**Convención de signo.** `v` es la dirección incidente y **apunta hacia la superficie**: es la dirección en la que viaja el rayo o el objeto antes de rebotar. El resultado es la dirección en la que viaja después, y sale de la superficie. La fórmula es `v − 2(v·n)n`. Con esta convención, un vector que choca con la cara frontal cumple `dot(v, n) < 0`. Es la misma convención que el `reflect` de GLSL, HLSL y GLM, y la natural para rayos y para rebotes de velocidades en física.

Para reflejar un vector que **sale** de la superficie, como el vector `L` del punto hacia la luz en las fórmulas de iluminación, hay que negarlo antes: `reflect(−L, n)`. Si se pasa sin negar, el resultado apunta hacia dentro de la superficie sin que salte ningún error.

El resultado no depende del sentido de `n`: `n` y `−n` dan el mismo reflejo, porque el signo aparece dos veces en la fórmula y se cancela.

`reflect` no normaliza la normal por dentro. Así evita un `sqrt` y una división en cada llamada, aunque la normal ya sea unitaria, que es el caso habitual. También sigue la misma línea que `normalize` (el que llama es responsable) y el mismo contrato que el `reflect` de GLSL, HLSL y GLM.

**Por qué `1e-5`.** La tolerancia tiene que aceptar las normales que salen del propio `normalize`, que arrastran error de redondeo. Se midió con un barrido de 100 000 vectores aleatorios de magnitudes entre `1e-3` y `1e5`: el mayor error de `length_squared(normalize(v))` respecto de `1` fue `2.98e-7`, unos pocos pasos mínimos del `float` cerca de 1. El error no depende de la magnitud del vector de partida. Con `1e-5` queda un margen de unas 34 veces sobre ese peor caso, pensado para normales que en el futuro lleguen tras más operaciones, como transformaciones con matrices. `1e-6` también aceptaba todo el barrido, pero con un margen de solo unas 3 veces. En la longitud, `1e-5` sobre `length_squared` equivale a un error de unos `5e-6`, que no se aprecia en un reflejo.

### `constexpr`

Todo lo que no depende de `std::sqrt` es `constexpr`: los constructores, los operadores compuestos (`+=`, `-=`, `*=`, `/=`), los binarios (`+`, `-`, `*` por los dos lados, `/` y el `-` unario), `dot`, `length_squared`, `cross`, `reflect`, `min`, `max` y la comparación con `nearly_equal`. Se pueden usar en expresiones constantes, como un `static_assert` o una constante `constexpr`, y evaluarse al compilar.

`constexpr` permite la evaluación en compilación, pero no la obliga: si se llama con valores que solo se conocen en ejecución, genera el mismo código que una función normal, así que no tiene coste.

Los operadores compuestos son `constexpr` para que los operadores binarios, construidos sobre ellos, también puedan serlo, sin duplicar la lógica componente a componente. Así, cualquier función que se escriba con operadores, como `reflect`, conserva el `constexpr`.

Los `assert` de las precondiciones (por ejemplo, el divisor distinto de cero en `/=`) siguen funcionando en una evaluación en compilación: si la condición no se cumple, el error aparece al compilar en vez de al ejecutar.

`length`, `normalize` y `distance` **no** son `constexpr`, porque dependen de `std::sqrt`, que no lo es en C++20 (MSVC lo rechaza). Se prefirió eso a reimplementar la raíz cuadrada. El valor absoluto, en cambio, sí se reimplementó (`m3d::absolute`), porque `std::abs` tampoco es `constexpr` en C++20 y escribirlo es trivial.
