[![CI Status](https://github.com/AFR540/m3d/actions/workflows/ci.yml/badge.svg)](https://github.com/AFR540/m3d/actions)

# m3d

Este proyecto consiste en una pequeña biblioteca de matemáticas 3D para gráficos en tiempo real.

## Instalación

Para configurar el repo una vez clonado, desde la carpeta raíz del proyecto:

1- cmake -S . -B build
2- cmake --build build --config Release

## Convenciones

### `normalize` y el vector nulo

`normalize(v)` tiene como precondición que `v` no sea (casi) nulo: `length_squared(v)` debe ser mayor o igual que `1e-12`, es decir, la longitud de `v` debe ser de al menos `1e-6`. Se comprueba con `nearly_equal(length_squared(v), 0.0f, 1e-12f, 1e-12f)`, es decir, exigiendo que `length_squared(v)` no sea casi cero con una tolerancia de `1e-12`.

- En Debug, si no se cumple, salta un `assert` y el programa se detiene.
- En Release (`NDEBUG`) no se comprueba nada: el resultado es NaN o un valor sin sentido, y el NaN se propaga a todo lo que lo use.

Quien llama es responsable de comprobar la longitud antes de normalizar un vector que pueda ser nulo. Se eligió así para no pagar una comprobación en cada llamada en Release y no depender de excepciones.
