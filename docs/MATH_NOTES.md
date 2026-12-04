# Notas de matemáticas

## Bloqueo de cardan (gimbal lock)

### Yaw, pitch y roll

Una orientación se puede describir con tres ángulos, uno por eje (ángulos de Euler): el **yaw** gira sobre el eje y, el **pitch** sobre el eje x y el **roll** sobre el eje z. Con las funciones de `m3d`, la rotación completa es:

```cpp
M = rotate_y(yaw) * rotate_x(pitch) * rotate_z(roll)
```

Las rotaciones se aplican de derecha a izquierda: primero se gira sobre el eje z con el valor del roll, luego sobre x con el del pitch y finalmente sobre y con el del yaw.

### Qué es

El bloqueo de cardan se da cuando se pierde un grado de libertad de movimiento. Con un pitch de 90°, el eje del roll queda en la misma recta que el eje del yaw, y los dos ángulos giran sobre el mismo eje. `M` ya no depende del yaw y del roll por separado, sino de su resta, yaw − roll.

### El ejemplo

Con un pitch de 90°, cualquier par de yaw y roll con la misma resta da la misma `M`. Por ejemplo, (yaw 40°, roll 10°) y (yaw 70°, roll 40°): en los dos, yaw − roll = 30°.

### El cálculo

Con un pitch de 90°, `sin(90°) = 1` y `cos(90°) = 0`. Al multiplicar las tres matrices, dos de los elementos de `M` (en notación fila, columna) quedan así:

- (0,0): `cos(yaw)·cos(roll) + sin(yaw)·sin(roll) = cos(yaw − roll)`
- (2,0): `−sin(yaw)·cos(roll) + cos(yaw)·sin(roll) = −sin(yaw − roll)`

Los dos dependen solo de la resta yaw − roll.

### Comprobación en m3d

La predicción se escribió antes de ejecutar y se comprueba en el test «Mat4: Gimbal lock con pitch de 90 grados» de [`tests/test_mat4.cpp`](../tests/test_mat4.cpp): con pitch de 90°, los dos pares dan la misma `M`; un par con otra resta, (80°, 30°), da otra distinta; y con pitch de 30°, los dos pares ya no coinciden.

### Cómo lo evitan los quaterniones

Un quaternion guarda una rotación como un giro sobre un eje: `x`, `y` y `z` son el eje multiplicado por sin(ángulo/2), y `w` es cos(ángulo/2). Un quaternion puede representar cualquier rotación sin encadenar nada: no hay anillos unos dentro de otros, y eso evita que un eje quede encima de otro.

Pero el problema está en describir la rotación con tres ángulos: si el quaternion se construye a partir de yaw, pitch y roll, el bloqueo sigue ahí. Por eso se guarda la orientación como un quaternion, y cada giro nuevo se aplica multiplicándolo por otro quaternion (`operator*`).
