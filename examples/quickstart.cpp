// Ejemplo de uso de m3d: el mismo codigo que aparece en el README.
// Vive aqui para que la CI lo compile en cada push: si la API cambia
// y el ejemplo del README deja de compilar, la CI falla.
#include <cstdio>
#include <m3d/mat4.hpp>
#include <m3d/quat.hpp>
#include <m3d/intersect.hpp>

int main()
{
    using namespace m3d;

    // Girar 90 grados sobre Y con una matriz y con un quaternion da lo mismo: (1,0,0) -> (0,0,-1).
    const Vec4 by_matrix = rotate_y(radians(90.0f)) * Vec4{{1.0f, 0.0f, 0.0f}, 1.0f};
    const Vec3 by_quat = rotate(from_axis_angle({0.0f, 1.0f, 0.0f}, radians(90.0f)), {1.0f, 0.0f, 0.0f});

    // Un rayo desde el origen hacia -z corta una esfera de radio 1 centrada en z = -5.
    const Ray ray{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}};
    f32 t_enter{}, t_exit{};
    const bool hit = intersect_ray_sphere(ray, Sphere{{0.0f, 0.0f, -5.0f}, 1.0f}, t_enter, t_exit);

    std::printf("matriz: (%.2f, %.2f, %.2f)\n", by_matrix.x, by_matrix.y, by_matrix.z);
    std::printf("quat:   (%.2f, %.2f, %.2f)\n", by_quat.x, by_quat.y, by_quat.z);
    std::printf("rayo:   %s, entra en t = %.2f y sale en t = %.2f\n", hit ? "corta" : "no corta", t_enter, t_exit);
}
