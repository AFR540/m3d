#include <iostream>
#include <array>
#include <string>
#include <cmath>

#include <m3d/vec3.hpp>
#include <m3d/vec4.hpp>
#include <m3d/mat4.hpp>

constexpr int W{80};
constexpr int H{40};

int main()
{
    std::array<std::string, H> buffer{};
    buffer.fill(std::string(W, ' '));

    const std::array<m3d::Vec3, 8> vertices{
        {{-1.0f, -1.0f, -1.0f},
         {-1.0f, -1.0f, 1.0f},
         {-1.0f, 1.0f, -1.0f},
         {-1.0f, 1.0f, 1.0f},
         {1.0f, -1.0f, -1.0f},
         {1.0f, -1.0f, 1.0f},
         {1.0f, 1.0f, -1.0f},
         {1.0f, 1.0f, 1.0f}}};

    const m3d::Mat4 model{m3d::rotate_y(m3d::radians(30)) * m3d::rotate_x(m3d::radians(20))};
    const m3d::Mat4 view{m3d::look_at({0.0f, 0.0f, 5.0f}, {}, {0.0f, 1.0f, 0.0f})};
    const m3d::Mat4 projection{m3d::perspective(m3d::radians(60), W / (H * 2.0f), 0.1f, 100.0f)};

    const m3d::Mat4 mvp{projection * view * model};

    for (std::size_t i = 0; i < vertices.size(); ++i)
    {
        const m3d::Vec4 clip = mvp * m3d::Vec4(vertices[i], 1.0f);
        if (clip.w <= 0)
        {
            continue;
        }

        const m3d::f32 ndc_x = clip.x / clip.w;
        const m3d::f32 ndc_y = clip.y / clip.w;

        const int col = static_cast<int>(std::round((W - 1) * ((ndc_x + 1) / 2)));
        const int row = static_cast<int>(std::round((H - 1) * ((-ndc_y + 1) / 2)));

        // std::cout << "Vertice (" << vertices[i].x << ", " << vertices[i].y << ", " << vertices[i].z << ") -> columna " << col << ", fila " << row << "\n";
        if (0 <= row && row < H && 0 <= col && col < W)
        {
            buffer[row][col] = '#';
        }
    }

    for (const std::string &row : buffer)
    {
        std::cout << row << '\n';
    }
    return 0;
}
