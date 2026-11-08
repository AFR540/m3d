# Decisiones de diseño

## Familia de vectores: `Vec2`, `Vec3` y `Vec4` como tipos independientes

### Decisión

`Vec2`, `Vec3` y `Vec4` son tres `struct` independientes, cada uno en su cabecera, con componentes `float` con nombre (`x`, `y`, `z`, `w`). No hay plantilla ni por tipo escalar ni por dimensión. Se acepta repetir código a cambio de tipos simples y separados.

### Alternativas descartadas

**Plantilla por dimensión (`Vec<N, T>`).** Permite escribir una sola vez las operaciones componente a componente (`+=`, `dot`, `min`...) como un bucle. A cambio:

- Un `T data[N]` genérico no tiene miembros `x`, `y`, `z`. Para conservarlos hay que especializar la plantilla para cada `N`, con lo que se vuelve a escribir un tipo por dimensión, o usar una unión anónima de array y struct, que lleva a comportamiento indefinido al leer el miembro inactivo y depende de una extensión del compilador (el struct anónimo) que `-Wpedantic` señala.
- El código compartido por las tres dimensiones hace que un cambio pensado para una pueda romper las otras.
- Si la plantilla queda como agregado, `Vec3{2.0f}` pasa a significar `{2, 0, 0}` en lugar de un broadcast, sin error de compilación.

**Plantilla por tipo escalar (`Vec3T<T>` con alias `Vec3f`/`Vec3d`).** Es la opción que recomienda el plan del proyecto. Se descarta porque hoy no hay necesidad de vectores en doble precisión y porque tiene costes concretos sobre la API actual:

- La deducción de argumentos de plantilla no funciona con listas entre llaves: `reflect({1, -1, 0}, {0, 1, 0})` y `normalize({1, 2, 0})` dejan de compilar.
- La deducción no hace conversiones: `v * 2` con un `int` deja de compilar por conflicto entre `float` e `int`.
- `core.hpp` está escrito en `f32`. Un `Vec3d` llamaría a `power` o `nearly_equal` convirtiendo `double` a `float` sin aviso (`-Wall -Wextra` no incluye `-Wconversion`), así que tendría precisión de `float`. Habría que convertir también `core.hpp` en plantillas.
- Los miembros de una plantilla solo se compilan al usarse, así que un error en una función que ningún test llama pasa desapercibido.

Las dos primeras se pueden evitar definiendo los operadores como funciones `friend` dentro de la clase, pero añade un patrón más sin que haya una necesidad que lo justifique.

### Consecuencias

- **Separación.** Modificar un tipo no afecta a los otros dos. Cada cabecera se lee sin conocer las demás.
- **Duplicación.** Las mismas operaciones aparecen tres veces. Un error corregido en un tipo puede quedar sin corregir en los otros. Para compensarlo, cada tipo tiene su propia batería de tests con los mismos casos que `Vec3`, adaptados a su dimensión, en lugar de confiar en que "es igual que `Vec3`".
- **`cross` solo existe en `Vec3`.** No hace falta ninguna restricción: la función simplemente no está declarada para `Vec2` ni `Vec4`, y llamarla con ellos es un error de compilación. El producto vectorial no está definido en general en 4 dimensiones, y GLM tampoco lo ofrece para `vec4`.
- **`perp_dot` en `Vec2`.** El equivalente 2D, `a.x * b.y - a.y * b.x`, devuelve un escalar y no un vector: es la componente `z` del producto vectorial de los dos vectores puestos en el plano `z = 0`. Su valor absoluto es el área del paralelogramo que forman, y el signo indica si `b` queda a la izquierda de `a` (positivo, giro antihorario) o a la derecha (negativo). Lleva nombre propio en lugar de ser una sobrecarga de `cross` porque devuelve otro tipo de resultado, y no debe confundirse con el `cross` de `Vec3`.
- **Llamadas con llaves.** Como las funciones libres son sobrecargas normales y no plantillas, `reflect({1, -1, 0}, {0, 1, 0})` sigue funcionando: el número de elementos decide qué tipo encaja.
- **Enlazado.** Las funciones definidas en las cabeceras son `constexpr` (que implica `inline`), miembros definidos dentro del `struct` (implícitamente `inline`) o llevan `inline` explícito, como `length`, `normalize` y `distance`. Sin eso, incluir la cabecera desde más de una unidad de traducción daría definición múltiple al enlazar.

### Cuándo revisar esta decisión

- Cuando haga falta doble precisión (física, coordenadas de mundo grandes). La vía sería la plantilla por tipo escalar.
- Si la duplicación empieza a producir errores reales: correcciones aplicadas a un tipo y olvidadas en otro.

## Semántica de `w` en `Vec4`

### Decisión

`Vec4` es matemática genérica de cuatro componentes: el tipo no sabe si representa un punto o una dirección, y ninguna operación lo comprueba. La convención, la misma que OpenGL, GLSL y GLM, es la de coordenadas homogéneas:

- **`w = 1`: punto.** Una posición en el espacio, `Vec4{p, 1.0f}`.
- **`w = 0`: dirección.** Un desplazamiento, una normal o una velocidad, `Vec4{d, 0.0f}`.

El constructor `Vec4(const Vec3&, f32 w)` existe para que esa elección quede escrita en cada llamada.

### Por qué importa

Una matriz 4×4 de transformación afín guarda la traslación en su cuarta columna, y al multiplicar `M * v` esa columna se multiplica por `v.w`. Con `w = 1` el punto se traslada; con `w = 0` la traslación se anula y la dirección solo se rota y escala. Es lo que se espera: mover un objeto cambia dónde están sus vértices, pero no hacia dónde apuntan sus normales.

La aritmética de `w` es coherente con esa lectura:

| Operación | `w` resultante | Significado |
|---|---|---|
| punto − punto | 1 − 1 = 0 | dirección de uno a otro |
| punto + dirección | 1 + 0 = 1 | punto desplazado |
| dirección ± dirección | 0 | dirección |
| punto + punto | 2 | sin sentido geométrico |

Sumar dos puntos solo tiene sentido como combinación afín, con pesos que sumen 1, como en un punto medio `0.5f * a + 0.5f * b`.

### Consecuencias

- **Las funciones de `Vec4` usan las cuatro componentes.** `dot`, `length`, `normalize`, `distance` y `reflect` incluyen `w`. Con direcciones (`w = 0`) el resultado coincide con el de `Vec3`; con puntos (`w = 1`) no: `length(Vec4{3, 4, 0, 1})` da `sqrt(26)`, no 5. Para geometría en 3D se trabaja con `Vec3` y se pasa a `Vec4` solo para multiplicar por una matriz.
- **Sin comprobaciones.** No hay `assert` sobre `w` ni tipos separados `Point` y `Direction`. Es la elección de GLM; distinguirlos en el sistema de tipos queda fuera del alcance de la biblioteca.
- **`w` distinta de 0 y 1.** Aparece tras una proyección en perspectiva. Para volver a un punto 3D se divide `x`, `y` y `z` entre `w` (división de perspectiva), lo que se tratará con `perspective` en la Fase 2.

## Constructor por defecto de `Mat4`

### Decisión

`Mat4` construida por defecto es la **matriz identidad**: `Mat4 m;` y `Mat4{}` dan lo mismo que `identity()`.

### Por qué

Cada tipo arranca en el elemento neutro de su operación principal. Para los vectores la operación principal es la suma, y su neutro es el vector cero, que es lo que dan `Vec2`, `Vec3` y `Vec4` por defecto. Para las matrices de transformación la operación principal es componer, es decir, multiplicar, y su neutro es la identidad: una matriz recién creada no transforma nada, y `M * Mat4{}` deja `M` intacta.

La alternativa, la matriz cero, casi nunca es útil como punto de partida: multiplicar por ella colapsa cualquier punto en el origen, y es un fallo silencioso fácil de introducir al olvidar asignar la matriz.

Se descarta también dejarla sin inicializar, por coherencia con los vectores, que ya inicializan sus componentes, y porque sería un riesgo sin una ganancia de rendimiento medible en esta biblioteca.

### Consecuencias

- **No es la misma regla que en los vectores.** `Vec4{}` es cero y `Mat4{}` es la identidad. La regla común es la del elemento neutro, no la de inicializar a cero.
- **La matriz cero hay que construirla de forma explícita**, a partir de cuatro columnas nulas.
- **Diferencia con GLM.** GLM inicializaba sus matrices a la identidad hasta la versión 0.9.8; desde la 0.9.9 las deja sin inicializar, salvo que se defina `GLM_FORCE_CTOR_INIT`. Hay que tenerlo en cuenta al portar código entre `m3d` y GLM, o al contrastarlas en los tests.

## `Quat` como tipo propio, no como alias de `Vec4`

### Decisión

`Quat` es un `struct` propio con cuatro componentes `f32` con nombre, en el orden `x`, `y`, `z`, `w`. No es un alias de `Vec4` (`using Quat = Vec4;`) aunque tenga los mismos campos: un quaternion se parece a un `Vec4`, pero no es lo mismo. Su `w` no distingue punto de dirección, y un `Vec4` como `(px, py, pz, 1)` no tiene sentido como rotación.

### Alternativa descartada

**Alias de `Vec4`.** Ahorraría declarar de nuevo las componentes y las operaciones que ya tiene `Vec4`. Se descarta porque un alias no crea un tipo nuevo, solo otro nombre para el mismo tipo. El producto que compone rotaciones, `operator*(Quat, Quat)`, sería en realidad `operator*(Vec4, Vec4)`, y `a * b` entre dos `Vec4` cualesquiera de la biblioteca, por ejemplo dos columnas de una `Mat4`, compilaría y calcularía un producto de quaternions sin ningún aviso. Con un tipo propio, mezclar un `Vec4` y un `Quat` es un error de compilación.

GLM y Unreal hacen lo mismo: `glm::qua` es un tipo distinto de `glm::vec4`, y `FQuat` es distinto de `FVector4`.

### Consecuencias

- **No se hereda nada de `Vec4`.** Cada operación que necesite `Quat` se declara para `Quat`, aunque la cuenta coincida con la de `Vec4`.
