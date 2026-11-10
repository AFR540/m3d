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
