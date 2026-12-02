# Convenciones

## Rango de profundidad en NDC: [0, 1]

### Decisión

`perspective` lleva la profundidad del espacio de vista al rango **[0, 1]** en NDC: un punto en el plano near da `z = 0` y uno en el plano far da `z = 1`. Es la convención de Vulkan, Direct3D y Metal, y la que usa Unreal.

Solo cambia la tercera fila de la matriz, la que produce `z` en el espacio de clip. Con `n` y `f` como distancias positivas a los planos near y far, y la cámara mirando hacia `-z` como en `look_at`, esa fila es `(0, 0, A, B)` con:

- `A = f / (n - f)`
- `B = f * n / (n - f)`

Las filas de `x`, `y` y `w` son las mismas que en la convención de OpenGL. En particular, la cuarta fila sigue siendo `(0, 0, -1, 0)`, que deja `w = -z` para la división de perspectiva.

### Alternativas descartadas

**[−1, 1], la convención por defecto de OpenGL.** Era la opción natural: el Módulo 3 del curso es OpenGL, LearnOpenGL la da por supuesta en todos sus capítulos y GLM la usa si no se configura nada. Es además simétrica con `x` e `y`, que también van a [−1, 1]. Se descarta porque cierra la puerta a reverse-Z (ver más abajo) y porque fuera de OpenGL casi nadie la usa: ni las APIs que hay por debajo de OpenXR, salvo la propia OpenGL, ni Unreal.

### Por qué

La profundidad perspectiva no es lineal en `z`, sino en `1/z`. Con `n = 1` y `f = 100`, la mitad del rango de profundidad se gasta entre las distancias 1 y 2, y los 98 restantes se reparten la otra mitad. Los objetos lejanos y casi coplanares compiten por muy pocos valores distintos, y aparece el z-fighting.

**Reverse-Z** es la solución habitual: se invierte el rango, con near en 1 y far en 0, y se usa un depth buffer de `float`. Los `float` tienen mucha más precisión cerca de 0, justo donde la proyección comprime lo lejano, así que los dos efectos se compensan. Solo funciona si el rango de NDC empieza en 0. Con [−1, 1], la transformación a la ventana `0.5 * z + 0.5` desplaza los valores lejos del 0 y la ventaja se pierde.

OpenGL 4.5, la versión que usará glforge, admite [0, 1] en el núcleo mediante `glClipControl`. Elegir la convención ahora no cuesta nada en la biblioteca, y cambiarla después obligaría a revisar cada test y cada valor esperado de `perspective`.

### Consecuencias

- **glforge debe configurar el contexto.** Al crearlo hay que llamar a `glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE)`. Sin esa llamada, OpenGL sigue esperando [−1, 1].
- **Fallo silencioso si no coinciden.** Con una matriz de `m3d` y OpenGL por defecto, no se ve nada raro: toda la escena cae en la mitad superior del rango, se pierde la mitad de la precisión y la geometría algo más cerca que el plano near no se recorta. Si aparece z-fighting en glforge, lo primero es comprobar `glClipControl`. El caso contrario, una matriz [−1, 1] con `GL_ZERO_TO_ONE` activo, sí se nota enseguida: se recorta la parte cercana del frustum.
- **Traducir al seguir LearnOpenGL.** Sus matrices y sus fórmulas para linealizar la profundidad leída del depth buffer asumen [−1, 1]. Hay que adaptarlas, no copiarlas.
- **Tests contra GLM.** GLM usa [0, 1] solo si se define `GLM_FORCE_DEPTH_ZERO_TO_ONE`. Afecta a `glm::perspective`, `glm::ortho` y el resto de proyecciones. Se define en `tests/CMakeLists.txt` con `target_compile_definitions` sobre `m3d_test`, no con un `#define` en un `.cpp`. Si una unidad de traducción la tuviera y otra no, el mismo `inline` de GLM tendría dos definiciones distintas, que es una violación de la ODR que el enlazador no detecta: elegiría una de las dos sin avisar.
- **`orthographic` seguirá la misma convención** cuando se implemente.

### Cuándo revisar esta decisión

- Si glforge tuviera que funcionar en un OpenGL anterior a 4.5, o en OpenGL ES o WebGL, donde no existe `glClipControl`.
- Si `m3d` llegara a usarse con código que asuma [−1, 1] y no se pudiera adaptar. La vía sería un parámetro o una segunda función, no cambiar el comportamiento de `perspective`.

## Quat: almacenamiento (x, y, z, w)

### Decisión

`Quat` guarda sus componentes en el orden **(x, y, z, w)**. En `Quat{a, b, c, d}`, `a`, `b` y `c` son la parte vectorial y `d` es la parte escalar, la `w`. `q[3]` devuelve `w`.

Un `Quat` no es un `Vec4`: la cuarta componente no tiene por qué ser 0 o 1.

`Quat{}` es (0, 0, 0, 1), el cuaternión identidad. Es lo que devuelve `from_axis_angle` con ángulo 0 para cualquier eje, y cumple `q * Quat{} == q`.

### Alternativas descartadas

**(w, x, y, z), con la parte escalar delante.** Es el orden de la notación matemática, `w + xi + yj + zk`, y el orden en que recibe los parámetros el constructor de cuatro escalares de GLM. Se descarta porque no es como almacenan las bibliotecas con las que `m3d` se compara o se va a usar: el propio GLM, pese a su constructor, guarda (x, y, z, w).

### Por qué

Con la parte vectorial delante, `x`, `y` y `z` ocupan las mismas posiciones que en `Vec3` y `Vec4`. Un `Quat` no es un `Vec4`, pero los índices 0 a 2 significan lo mismo en los tres tipos, y eso es lo que resulta natural al escribir y al leer el código.

Además coincide con el almacenamiento de lo que hay alrededor:

- **GLM.** `glm::quat` declara sus miembros en el orden `x, y, z, w`, salvo que se defina `GLM_FORCE_QUAT_DATA_WXYZ`. Comprobado el 10 nov 2026 en `glm/detail/type_quat.hpp` de la versión que usan los tests.
- **OpenXR.** `XrQuaternionf` declara sus campos en el orden `x`, `y`, `z`, `w`. Verificado el 10 nov 2026 en la especificación de OpenXR.
- **Unreal: no verificado (10 nov 2026).** Queda pendiente comprobar que `FQuat` almacena también (x, y, z, w). No darlo por bueno hasta mirar el orden de declaración de sus miembros.

### Consecuencias

- **Con GLM difiere el constructor, no el almacenamiento.** `glm::quat(a, b, c, d)` interpreta `a` como la `w`. Pasar los mismos cuatro números en el mismo orden a los dos constructores da dos cuaterniones distintos, y el compilador no avisa: son cuatro `float` en los dos casos.
- **Tests contra GLM: copiar por nombre de componente, nunca por índice ni por posición.** Las conversiones están en `to_m3d` y `to_glm`, en `tests/test_vs_glm.cpp`, y toda comparación pasa por ellas. `to_glm` construye con `glm::quat::wxyz`, que lleva el orden en el nombre. Los nombres son lo único estable: en GLM tanto el orden de almacenamiento como el del constructor se pueden cambiar con macros (`GLM_FORCE_QUAT_DATA_WXYZ`, `GLM_FORCE_QUAT_DATA_XYZW`).
- **Fallo silencioso con ciertos datos.** Cruzar el orden desplaza las cuatro componentes una posición. Casi cualquier cuaternión lo delata, pero uno con las cuatro componentes iguales, como (0.5, 0.5, 0.5, 0.5), que es unitario y válido, pasa en verde. Los datos de un test de conversión deben tener las cuatro componentes distintas.

### Cuándo revisar esta decisión

- Si `Quat` tuviera que compartirse por memoria, con `memcpy` o reinterpretando un puntero, con una API que almacene la `w` primero.
- Que la comprobación de `FQuat` saliera distinta no obliga a cambiar nada: bastaría una conversión por nombre en la frontera, como con GLM.

## Quat: composición, `q1 * q2` aplica primero `q2`

### Decisión

`q1 * q2` aplica **primero `q2` y luego `q1`**: `rotate(q1 * q2, v)` equivale a `rotate(q1, rotate(q2, v))`. Se lee de derecha a izquierda, igual que el producto de matrices de `m3d`.

### Alternativas descartadas

**`q1 * q2` aplica primero `q1`.** Se lee de izquierda a derecha, en el orden en que ocurren los giros. Se descarta porque cuaterniones y matrices compondrían en órdenes opuestos: `to_mat4(q1 * q2)` sería `to_mat4(q2) * to_mat4(q1)`.

### Por qué

Esta convención no se eligió por gusto: se dedujo. `m3d` usa vectores columna, así que `M1 * M2 * v` aplica primero `M2`. Para que un cuaternión y su matriz sean intercambiables, el producto de cuaterniones tiene que componer en el mismo orden.

Y es lo que sale solo con el producto de Hamilton y la rotación `q * v * conjugate(q)`: el conjugado de un producto invierte el orden, de modo que al rotar con `q1 * q2` queda `q1 * (q2 * v * conjugate(q2)) * conjugate(q1)`, con `q2` actuando por dentro, es decir, primero. La convención contraria exigiría un producto con los operandos cambiados.

### Consecuencias

- **El signo del producto vectorial en `operator*` es la convención.** Cambiar ese signo equivale a intercambiar los operandos, que es la convención contraria. Es el error del 8 nov 2026.
- **Tests que la protegen.** El caso canónico del manual, `rotate(q1, {1,0,0}) == {0,0,-1}` con `q1` un giro de 90 grados sobre Y, fija el sentido de giro de `rotate`, que no usa `operator*`. El test «La fórmula y el sándwich dan el mismo resultado» ata `operator*` a ese sentido: con el producto al revés, el sándwich daría la rotación inversa. La comparación del producto contra GLM en `tests/test_vs_glm.cpp` es la comprobación independiente.
- **Los tests de composición necesitan ejes no paralelos.** Dos giros sobre el mismo eje conmutan, y con ellos el orden no se ve.
- **`to_mat4` debe cumplir `to_mat4(q1 * q2) == to_mat4(q1) * to_mat4(q2)`**, que es el test de composición del manual.

### Cuándo revisar esta decisión

- Si `m3d` pasara a vectores fila, con `v * M`. Las matrices compondrían de izquierda a derecha y esta convención tendría que seguirlas.

## `normalize` y el vector nulo

`normalize(v)` tiene como precondición que `v` no sea (casi) nulo: `length_squared(v)` debe ser mayor o igual que `1e-12`, es decir, la longitud de `v` debe ser de al menos `1e-6`. Se comprueba con `nearly_equal(length_squared(v), 0.0f, 1e-12f, 1e-12f)`, es decir, exigiendo que `length_squared(v)` no sea casi cero con una tolerancia de `1e-12`.

- En Debug, si no se cumple, salta un `assert` y el programa se detiene.
- En Release (`NDEBUG`) no se comprueba nada: el resultado es NaN o un valor sin sentido, y el NaN se propaga a todo lo que lo use.

Quien llama es responsable de comprobar la longitud antes de normalizar un vector que pueda ser nulo. Se eligió así para no pagar una comprobación en cada llamada en Release y no depender de excepciones.

## `reflect` y la normal unitaria

`reflect(v, n)` tiene como precondición que `n` sea unitaria: `length_squared(n)` debe ser casi `1`. Se comprueba con `nearly_equal(length_squared(n), 1.0f)`, con las tolerancias por defecto de `nearly_equal` (`1e-5` relativa y `1e-5` absoluta). Se compara `length_squared` y no `length` para no calcular una raíz, y así `reflect` puede seguir siendo `constexpr`.

- En Debug, si no se cumple, salta un `assert` y el programa se detiene.
- En Release (`NDEBUG`) no se comprueba nada y el resultado es erróneo pero plausible: no da NaN, da un vector con aspecto razonable. Por ejemplo, `reflect({1,-1,0}, {0,2,0})` devuelve `{1,7,0}` en lugar de `{1,1,0}`, porque la longitud de `n` entra dos veces en la fórmula y la componente normal queda escalada por `|n|²`.

**Convención de signo.** `v` es la dirección incidente y **apunta hacia la superficie**: es la dirección en la que viaja el rayo o el objeto antes de rebotar. El resultado es la dirección en la que viaja después, y sale de la superficie. La fórmula es `v − 2(v·n)n`. Con esta convención, un vector que choca con la cara frontal cumple `dot(v, n) < 0`. Es la misma convención que el `reflect` de GLSL, HLSL y GLM, y la natural para rayos y para rebotes de velocidades en física.

Para reflejar un vector que **sale** de la superficie, como el vector `L` del punto hacia la luz en las fórmulas de iluminación, hay que negarlo antes: `reflect(−L, n)`. Si se pasa sin negar, el resultado apunta hacia dentro de la superficie sin que salte ningún error.

El resultado no depende del sentido de `n`: `n` y `−n` dan el mismo reflejo, porque el signo aparece dos veces en la fórmula y se cancela.

`reflect` no normaliza la normal por dentro. Así evita un `sqrt` y una división en cada llamada, aunque la normal ya sea unitaria, que es el caso habitual. También sigue la misma línea que `normalize` (el que llama es responsable) y el mismo contrato que el `reflect` de GLSL, HLSL y GLM.

**Por qué `1e-5`.** La tolerancia tiene que aceptar las normales que salen del propio `normalize`, que arrastran error de redondeo. Se midió con un barrido de 100 000 vectores aleatorios de magnitudes entre `1e-3` y `1e5`: el mayor error de `length_squared(normalize(v))` respecto de `1` fue `2.98e-7`, unos pocos pasos mínimos del `float` cerca de 1. El error no depende de la magnitud del vector de partida. Con `1e-5` queda un margen de unas 34 veces sobre ese peor caso, pensado para normales que en el futuro lleguen tras más operaciones, como transformaciones con matrices. `1e-6` también aceptaba todo el barrido, pero con un margen de solo unas 3 veces. En la longitud, `1e-5` sobre `length_squared` equivale a un error de unos `5e-6`, que no se aprecia en un reflejo.

## `inverse` y la matriz singular

`inverse(m)`, para `Mat3` y `Mat4`, tiene como precondición que `m` sea invertible: `determinant(m)` no debe ser casi cero. Se comprueba con `nearly_equal(det, 0.0f, 1e-5f, 1e-12f)`. Al comparar con `0`, la tolerancia relativa no actúa, así que el criterio efectivo es absoluto: se rechaza cualquier matriz con `|det| < 1e-12`.

- En Debug, si no se cumple, salta un `assert` y el programa se detiene.
- En Release (`NDEBUG`) no se comprueba nada. Con `det` exactamente `0`, `1.0f / det` da infinito, y la matriz resultante sale llena de infinitos o de NaN (`0 · inf`), según la componente, que se propagan a todo lo que la use. Con un `det` distinto de cero pero por debajo del umbral no aparecen NaN: salen valores enormes con aspecto de número normal.

Quien llama es responsable de no invertir una matriz que pueda ser singular. Es el mismo contrato que `normalize`, por los mismos motivos: no pagar la comprobación en Release y no depender de excepciones.

**Por qué `1e-12`.** El `assert` solo pretende cazar las matrices **claramente degeneradas**, como columnas paralelas o una columna nula, no juzgar si una matriz está mal condicionada. Un umbral absoluto sobre el determinante depende de la escala: una escala uniforme `k` tiene `det = k³`. Con `1e-12`, el `assert` salta con escalas uniformes por debajo de unos `1e-4`. Se descartó `1e-5`, la tolerancia por defecto de `nearly_equal`, porque rechazaría matrices perfectamente invertibles como una escala de `0.02` (`det = 8e-6`). `1e-12` es además el mismo umbral que usa `normalize`. En `Mat4` vale el mismo umbral sin cambiar nada: una `scale` de 4×4 tiene `det = sx · sy · sz · 1`, igual que su equivalente 3×3, porque la fila y la columna homogéneas aportan un `1`.

La precondición no tiene test: un `assert` que salta aborta el proceso de tests entero, y en la CI de Windows, que compila en Release, ni siquiera llegaría a comprobarse.

**Cálculo.** La inversa se obtiene por la adjunta, `A⁻¹(r,c) = C(c,r) / det`. En 3×3, los productos vectoriales de las columnas dan directamente las **filas** de la inversa multiplicadas por `det`: la fila 0 es `cross(c1, c2)`, la fila 1 es `cross(c2, c0)` y la fila 2 es `cross(c0, c1)`. Cada una es perpendicular a dos de las columnas, y su producto escalar con la tercera es el producto mixto, es decir, el determinante. Como `Mat3` se guarda por columnas, se construye la matriz con esas filas y se traspone.

En 4×4 no existe ese atajo con el `cross` de dos vectores, pero la estructura es la misma. `cross(a, b, c)` sobre tres `Vec4` devuelve un vector perpendicular a los tres, cuya componente `i` es el menor 3×3 que queda al quitar la componente `i` de `a`, `b` y `c`, con signo `+ - + -`. Aplicado a las otras tres columnas en orden creciente, da la columna `c` de la matriz de cofactores salvo el signo `(-1)^c`, que `inverse` aplica negando las columnas 1 y 3. Entre los dos signos forman el tablero `(-1)^(r+c)`. Después, igual que en 3×3, se traspone y se divide por `det`.

## `constexpr`

Todo lo que no depende de `std::sqrt` es `constexpr`: los constructores, los operadores compuestos (`+=`, `-=`, `*=`, `/=`), los binarios (`+`, `-`, `*` por los dos lados, `/` y el `-` unario), `dot`, `length_squared`, `cross`, `reflect`, `min`, `max` y la comparación con `nearly_equal`. Se pueden usar en expresiones constantes, como un `static_assert` o una constante `constexpr`, y evaluarse al compilar.

`constexpr` permite la evaluación en compilación, pero no la obliga: si se llama con valores que solo se conocen en ejecución, genera el mismo código que una función normal, así que no tiene coste.

Los operadores compuestos son `constexpr` para que los operadores binarios, construidos sobre ellos, también puedan serlo, sin duplicar la lógica componente a componente. Así, cualquier función que se escriba con operadores, como `reflect`, conserva el `constexpr`.

Los `assert` de las precondiciones (por ejemplo, el divisor distinto de cero en `/=`) siguen funcionando en una evaluación en compilación: si la condición no se cumple, el error aparece al compilar en vez de al ejecutar.

`length`, `normalize` y `distance` **no** son `constexpr`, porque dependen de `std::sqrt`, que no lo es en C++20 (MSVC lo rechaza). Se prefirió eso a reimplementar la raíz cuadrada. El valor absoluto, en cambio, sí se reimplementó (`m3d::absolute`), porque `std::abs` tampoco es `constexpr` en C++20 y escribirlo es trivial.
