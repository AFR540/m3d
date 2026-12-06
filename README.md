# m3d

> Biblioteca de matemáticas 3D para gráficos en tiempo real, escrita en C++20 como proyecto de aprendizaje.

[![CI](https://github.com/AFR540/m3d/actions/workflows/ci.yml/badge.svg)](https://github.com/AFR540/m3d/actions)
[![Licencia: MIT](https://img.shields.io/badge/license-MIT-blue)](LICENSE)
[![Documentación Doxygen](https://img.shields.io/badge/docs-Doxygen-blueviolet)](https://afr540.github.io/m3d/)

![Cubo en alambre girando, dibujado con caracteres ASCII por examples/ascii_cube.cpp](docs/ascii_cube.gif)

*El cubo de [examples/ascii_cube.cpp](examples/ascii_cube.cpp): modelo, vista y proyección de `m3d`, dibujado en la terminal con caracteres ASCII.*

---

## Qué es

`m3d` es una biblioteca de matemáticas 3D en C++20, desarrollada como proyecto de aprendizaje personal. No pretende sustituir a GLM.

Cubre lo que necesita un renderizador sencillo: vectores, matrices de 3×3 y 4×4, quaternions, interpolación, cámara y proyección, e intersecciones de rayos con cajas, esferas y planos. GLM sirve de referencia: los tests comparan 21 de sus funciones con las de `m3d`.

## Ejemplo de uso

Girar un punto con una matriz y con un quaternion, y lanzar un rayo contra una esfera. El código completo está en [examples/quickstart.cpp](examples/quickstart.cpp), y la CI lo compila en cada push.

```cpp
#include <m3d/mat4.hpp>
#include <m3d/quat.hpp>
#include <m3d/intersect.hpp>
using namespace m3d;

// Girar (1,0,0) 90 grados sobre Y, con una matriz y con un quaternion: los dos dan (0,0,-1).
const Vec4 by_matrix = rotate_y(radians(90.0f)) * Vec4{{1.0f, 0.0f, 0.0f}, 1.0f};
const Vec3 by_quat = rotate(from_axis_angle({0.0f, 1.0f, 0.0f}, radians(90.0f)), {1.0f, 0.0f, 0.0f});

// Un rayo desde el origen hacia -z corta la esfera de radio 1 en z = -5: entra en t = 4 y sale en t = 6.
const Ray ray{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
f32 t_enter{}, t_exit{};
const bool hit = intersect_ray_sphere(ray, Sphere{{0.0f, 0.0f, -5.0f}, 1.0f}, t_enter, t_exit);
```

## Módulos

Biblioteca *header-only*: todo está en `include/m3d/`, con un tipo escalar `f32` (`float`) y el espacio de nombres `m3d`.

| Cabecera | Contenido | Incluye |
|---|---|---|
| `core.hpp` | `f32`, `nearly_equal`, `radians`, `degrees`, `absolute`, `power` | — |
| `vec2.hpp` | `Vec2`: operadores, `dot`, `perp_dot`, `length`, `normalize`, `distance`, `reflect`, `min`, `max` | `core` |
| `vec3.hpp` | `Vec3`: lo mismo que `Vec2`, con `cross` en lugar de `perp_dot` | `core` |
| `vec4.hpp` | `Vec4`: lo mismo que `Vec3` salvo `cross`, más `remove_component` (de `Vec4` a `Vec3`) | `core`, `vec3` |
| `mat3.hpp` | `Mat3`: producto, `identity_3`, `transpose`, `determinant`, `inverse` | `core`, `vec3` |
| `mat4.hpp` | `Mat4`: producto, `identity`, `transpose`, `determinant`, `inverse`, `translate`, `scale`, `rotate_x/y/z`, `look_at`, `perspective`, `orthographic`, y `cross` de tres `Vec4` (para la inversa) | `core`, `mat3`, `vec4` |
| `quat.hpp` | `Quat`: producto, `from_axis_angle`, `conjugate`, `inverse`, `normalize`, `rotate`, `to_mat4` | `core`, `vec3`, `mat4` |
| `interpolate.hpp` | `lerp` de vectores y de `Quat`, `nlerp`, `slerp` | `core`, `vec2`, `vec3`, `vec4`, `quat` |
| `geometry.hpp` | `Ray`, `AABB`, `Sphere`, `Plane`, `Segment`, `aabb_contains_point`, `aabb_overlap`, `closest_point_on_segment` | `vec3` |
| `intersect.hpp` | `intersect_ray_aabb`, `intersect_ray_sphere`, `intersect_ray_plane` | `core`, `geometry` |

## Convenciones

| Tema | Convención en `m3d` |
|---|---|
| Matrices | Almacenadas por columnas (*column-major*) y vectores columna: `M * v`. `M1 * M2 * v` aplica primero `M2`. |
| Sistema de coordenadas | Mano derecha. La cámara de `look_at` mira hacia `-z`. |
| Profundidad en NDC | **[0, 1]**, como Vulkan, Direct3D y Unreal (no [−1, 1] como OpenGL por defecto). |
| Ángulos | En radianes. `radians()` y `degrees()` convierten. |
| `Vec4` | `w = 1` es un punto y `w = 0` una dirección. El tipo no lo comprueba. |
| `Mat4{}` | Es la identidad, no la matriz cero. |
| `Quat` | Almacenado como (x, y, z, w). `Quat{}` es la identidad. |
| Composición de `Quat` | `q1 * q2` aplica primero `q2`, igual que las matrices. |
| `reflect(v, n)` | `v` apunta hacia la superficie y `n` es unitaria, como en GLSL y GLM. |
| Precondiciones | Con `assert`: falla en Debug y no se comprueba en Release. Por ejemplo, `normalize` de un vector nulo o `inverse` de una matriz singular. |
| Intersecciones | Rayo con dirección normalizada, así que `t` es una distancia. Rozar cuenta como corte. Con el origen dentro de la caja o de la esfera, devuelven `true` con `t_enter` negativo. |

El porqué de cada una, sus alternativas y sus consecuencias, en [docs/CONVENTIONS.md](docs/CONVENTIONS.md).

## Decisiones de diseño

**`Vec2`, `Vec3` y `Vec4` son tipos independientes, no una plantilla.** Una plantilla `Vec<N, T>` evitaría repetir código, pero pierde los miembros `x`, `y`, `z` sin trucos con comportamiento indefinido, y rompe llamadas como `normalize({1, 2, 0})`, porque la deducción de plantillas no funciona con llaves. Se acepta la duplicación, y cada tipo tiene su propia batería de tests.

**Profundidad en [0, 1] y no en [−1, 1].** Es lo que permite usar *reverse-Z*, que reparte mejor la precisión del depth buffer en escenas grandes. OpenGL 4.5 lo admite con `glClipControl`. Elegirlo ahora no cuesta nada; cambiarlo después obligaría a revisar cada test de proyección.

**Precondiciones con `assert`, sin excepciones.** Quien llama es responsable de no normalizar un vector nulo ni invertir una matriz singular. Así no se paga ninguna comprobación en Release ni se depende de excepciones, a cambio de que en Release el error se propague como NaN o como valores sin sentido.

**`constexpr` en todo lo que no usa `std::sqrt`.** Los operadores, `dot`, `cross`, `reflect`, `transpose`, `inverse` y las intersecciones rayo-caja y rayo-plano se pueden evaluar al compilar. `length` y `normalize` no, porque `std::sqrt` no es `constexpr` en C++20.

Más decisiones, como `Quat` como tipo propio y no un alias de `Vec4`, en [docs/DESIGN.md](docs/DESIGN.md).

## Tests y verificación

- **10762 aserciones en 136 casos** de test con [Catch2](https://github.com/catchorg/Catch2), repartidos por módulo en 11 tests de CTest.
- **21 funciones comparadas con [GLM](https://github.com/g-truc/glm)** en [tests/test_vs_glm.cpp](tests/test_vs_glm.cpp), entre ellas `look_at`, `perspective`, `orthographic`, `inverse`, `slerp` y la matriz MVP completa (`projection * view * model`).
- **CI en Windows y Linux** con GitHub Actions: configura, compila (incluidos los ejemplos) y ejecuta los tests en cada push.
- Tests y ejemplos se compilan con `-Wall -Wextra -Wpedantic` (GCC) o `/W4` (MSVC). Con GCC 16.2, sin avisos.

## Rendimiento

[bench/bench_vec.cpp](bench/bench_vec.cpp) compara `length` con `length_squared` sobre un millón de `Vec3` aleatorios.

**Condiciones.** Intel Core i7-1065G7, Windows 11, GCC 16.2 (MSYS2 UCRT64), Release (`-O3 -DNDEBUG`), N = 1 000 000. Vectores generados con semilla fija fuera de la zona cronometrada, resultado observable para que el compilador no elimine los bucles, y el mínimo de 10 repeticiones.

| Ejecución | `length` | `length_squared` |
|---|---|---|
| 1 | 0,92 ms | 1,17 ms |
| 2 | 0,97 ms | 1,29 ms |
| 3 | 1,90 ms | 1,29 ms |
| 4 | 1,11 ms | 0,99 ms |
| 5 | 0,90 ms | 1,21 ms |

**No hay diferencia medible**, cuando la predicción era que `length` sería 4 o 5 veces más lenta.

- **Manda la memoria.** Cada pasada mueve unos 16 MB, unos 13 GB/s, del orden del ancho de banda de la RAM. La raíz queda oculta mientras la CPU espera los datos.
- **La raíz se vectoriza.** GCC usa `sqrtps`, que calcula cuatro raíces en una instrucción.
- **Con datos en caché** (N = 8000), `length` sale entre 1,1 y 1,5 veces más lenta.

`length_squared` sigue siendo la opción correcta para comparar distancias, porque nunca es más lenta, pero la ganancia es pequeña al recorrer muchos datos.

Para ejecutarlo, en un build de Release aparte (el target no se construye por defecto):

```bash
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release -DM3D_BUILD_TESTS=OFF
cmake --build build-release --target bench_vec
./build-release/bench/bench_vec
```

## Problemas encontrados

### 1. Un rayo paralelo a una cara de la caja daba un resultado erróneo, sin ningún NaN a la vista

**Diagnóstico:** falló uno de los casos de `intersect_ray_aabb`: el origen sobre el plano de una cara y la dirección paralela a ella. Otro caso casi igual pasaba, pero por casualidad.

**Causa:** en ese eje, el método de los *slabs* calcula `(min - o) / d` con los dos valores a 0, y 0/0 da NaN. Toda comparación con NaN es falsa, así que `std::max(-inf, NaN)` devuelve `-inf`: el NaN desaparece sin avisar, y el resultado depende del orden de los argumentos.

**Solución:** con `d == 0` en un eje no se divide. Si el origen está fuera de ese *slab*, no hay corte; si está dentro, el eje no limita y se salta.

**Aprendizaje:** un NaN no siempre se propaga; puede perderse en una comparación y dejar un resultado con aspecto normal. Hay que tratar el caso antes de dividir, no después.

### 2. Un rayo que atraviesa una esfera lejana por el centro parecía tangente

**Diagnóstico:** calculando a mano los valores exactos de un caso extremo, con la esfera de radio 1 centrada en (10000, 0, 0): `b = -10000`, `C = 99 999 999` y un discriminante `b² − C = 1`.

**Causa:** cancelación catastrófica. 99 999 999 no cabe en un `float` y se redondea a 10⁸, así que el discriminante sale 0: restar dos números grandes casi iguales borra todas las cifras significativas. El rayo «parece tangente» y no lo es.

**Solución:** calcular el discriminante como `r²` menos la distancia al cuadrado del centro a la recta, que opera con valores pequeños y da el mismo resultado en aritmética exacta.

**Aprendizaje:** dos fórmulas equivalentes en papel no lo son en `float`. Basta una resta para perder la precisión, y hay que probar con objetos lejanos y pequeños.

### 3. La intersección encontraba cajas que estaban detrás del rayo

**Diagnóstico:** en la predicción en papel de un caso con la caja detrás del origen, la condición de los *slabs* (entrada ≤ salida) se cumplía, y la primera versión de la función devolvía `true`.

**Causa:** esa condición describe la **recta** infinita, que sí cruza la caja. El **rayo** solo existe para `t ≥ 0`, y aquí los dos cortes eran negativos.

**Solución:** exigir también `t_exit >= 0`. La misma comprobación se aplicó después a la esfera y, como `t >= 0`, al plano.

**Aprendizaje:** recta, rayo y segmento son tres preguntas distintas. Cada intersección necesita un test con el objeto detrás.

### 4. Un `assert` rechazaba rayos válidos

**Diagnóstico:** para evitar el 0/0 del problema 1, se añadió un `assert` que prohibía el origen sobre cualquier plano de la caja. Al ejecutar los tests, abortó en el caso más normal.

**Causa:** ese caso sale del plano `z = 0` con `d.z` distinto de 0, que es perfectamente válido. El 0/0 solo aparece si además la dirección es 0 en ese eje.

**Solución:** quitar el `assert` y tratar el caso con un `if`, como en el problema 1. Más tarde, el rayo paralelo de `intersect_ray_plane` se resolvió igual.

**Aprendizaje:** un `assert` es para errores de quien llama, como una dirección sin normalizar. Un rayo paralelo a una cara es una entrada legítima y se trata en el código.

### 5. Un rayo paralelo al plano, a 1e-6 de distancia, no contaba como contenido en él

**Diagnóstico:** falló uno de los tests añadidos para comprobar el margen del caso «contenido» de `intersect_ray_plane`.

**Causa:** se comparaba `dot(n, o)` con `k` con márgenes de `1e-15`. Un `float` cerca de 1 solo distingue pasos de unos `1e-7`, así que ese margen equivale en la práctica a un `==`.

**Solución:** usar el margen por defecto de `nearly_equal`, `1e-5`.

**Aprendizaje:** una tolerancia tiene que estar por encima de la resolución del tipo y del error que arrastran los datos. `1e-15` tiene sentido en `double`, no en `float`.

### 6. El cubo ASCII salía deformado, solo con los vértices, o el programa se cerraba sin mensaje

**Diagnóstico:** fallos sucesivos al escribir [examples/ascii_cube.cpp](examples/ascii_cube.cpp), el primer programa completo que usa la biblioteca.

**Causa:** casi siempre, divisiones entre enteros. El `aspect` se calculaba como `H * 2 / W`, que trunca (y además estaba invertido); `t = j / n` en enteros solo daba 0 o 1, así que cada arista se quedaba en sus dos extremos; y una división entera por cero cerraba el programa sin mensaje.

**Solución:** convertir a `float` de forma explícita con `static_cast` y tratar aparte el caso `n == 0`.

**Aprendizaje:** viniendo de JavaScript, donde todos los números son `double`, `3 / 2` da 1,5; en C++, entre enteros, da 1. Ninguno de los fallos estaba en `m3d`: el cubo confirmó las convenciones de signos y el orden de las matrices.

## Limitaciones conocidas

- **Solo `float`.** No hay versión en `double`. Con coordenadas de mundo grandes se pierde precisión: un `float` cerca de 10 000 solo distingue pasos de unas milésimas.
- **Las precondiciones solo se comprueban en Debug.** En Release, `normalize` de un vector nulo o `inverse` de una matriz singular devuelven NaN o valores sin sentido, sin avisar. Es una decisión: no pagar la comprobación en cada llamada ni depender de excepciones.
- **Sin `install` ni `find_package`.** Para usarla en otro proyecto hay que incluir el repositorio con `add_subdirectory` o `FetchContent`.
- **Sin SIMD explícito.** Los tipos son `struct` de `float` sueltos. El compilador vectoriza los bucles que puede, pero no hay versiones con SSE o AVX.
- **Las precondiciones no tienen tests.** Un `assert` que salta aborta el ejecutable de tests entero, así que comprobarlas exigiría un ejecutable aparte por caso.

## Compilar y ejecutar

**Requisitos:** CMake 3.28 o posterior y un compilador de C++20. Probado con GCC 16.2 en Windows (MSYS2 UCRT64) y, en la CI, con el compilador por defecto de `ubuntu-latest` y `windows-latest`. Los tests descargan Catch2 y GLM con `FetchContent`, así que la primera configuración necesita conexión.

```bash
git clone https://github.com/AFR540/m3d.git
cd m3d
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

| Opción de CMake | Por defecto | Qué hace |
|---|---|---|
| `M3D_BUILD_TESTS` | `ON` | Compila `m3d_test` y descarga Catch2 y GLM. |
| `M3D_BUILD_EXAMPLES` | `ON` | Compila los ejemplos de `examples/`. |

**El cubo ASCII** necesita una terminal que entienda secuencias ANSI (Windows Terminal, o cualquiera de Linux) de al menos 80 columnas por 40 filas. Se para con `Ctrl+C`.

```bash
./build/examples/ascii_cube
```

**Usar `m3d` en otro proyecto.** Es una biblioteca *header-only* expuesta como target `INTERFACE` de CMake:

```cmake
set(M3D_BUILD_TESTS OFF)
set(M3D_BUILD_EXAMPLES OFF)
add_subdirectory(m3d)
target_link_libraries(mi_app PRIVATE m3d)
```

## Estructura del repositorio

```
m3d/
├── include/m3d/     cabeceras de la biblioteca
├── tests/           tests de Catch2, uno por módulo, y la comparación con GLM
├── examples/        ascii_cube.cpp y quickstart.cpp
├── bench/           benchmark de length frente a length_squared
├── docs/            CONVENTIONS.md, DESIGN.md y el GIF
└── .github/         workflow de la CI
```

## Créditos y licencia

- [Catch2](https://github.com/catchorg/Catch2) v3.16.0 (Boost Software License 1.0), solo para los tests.
- [GLM](https://github.com/g-truc/glm) 1.0.3 (licencia MIT), solo para los tests de comparación.

`m3d` se distribuye con licencia MIT: ver [LICENSE](LICENSE).
