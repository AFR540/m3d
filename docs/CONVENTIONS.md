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
