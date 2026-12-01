#include <iostream>
#include <array>
#include <string>
#include <cmath>
#include <algorithm>
#include <vector>

#include <m3d/vec2.hpp>
#include <m3d/vec3.hpp>
#include <m3d/vec4.hpp>
#include <m3d/mat4.hpp>
#include <m3d/interpolate.hpp>

constexpr int W{80};
constexpr int H{40};

const m3d::Mat4 model{m3d::rotate_y(m3d::radians(30)) * m3d::rotate_x(m3d::radians(20))};
const m3d::Mat4 view{m3d::look_at({0.0f, 0.0f, 5.0f}, {}, {0.0f, 1.0f, 0.0f})};
const m3d::Mat4 projection{m3d::perspective(m3d::radians(60), W / (H * 2.0f), 0.1f, 100.0f)};
const m3d::Mat4 mvp{projection * view * model};

struct AB
{
    int a{};
    int b{};

    constexpr AB() = default;
    constexpr AB(int n1, int n2) : a(n1), b(n2) {}
};

constexpr void vertex_calc(const std::vector<m3d::Vec3> &vertices, std::vector<m3d::Vec2> &pantalla)
{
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

        // fuera del rango no se pintan
        if (0 <= row && row < H && 0 <= col && col < W)
        {
            pantalla.push_back({static_cast<float>(row), static_cast<float>(col)});
        }
    }
}

constexpr void aristas_calc(const std::vector<m3d::Vec3> &vertices, std::vector<AB> &aristas)
{
    // int k{0};
    for (std::size_t i = 0; i < vertices.size(); ++i)
    {
        for (std::size_t j = i + 1; j < vertices.size(); ++j)
        {
            int count{0};
            if (vertices[i].x != vertices[j].x)
                count++;
            if (vertices[i].y != vertices[j].y)
                count++;
            if (vertices[i].z != vertices[j].z)
                count++;
            if (count == 1)
            {
                // aristas[k] = {static_cast<int>(i), static_cast<int>(j)};
                // ++k;
                aristas.push_back({static_cast<int>(i), static_cast<int>(j)});
            }
        }
    }
}

constexpr void paint(const std::vector<AB> &aristas, const std::vector<m3d::Vec2> &pantalla, std::array<std::string, H> &buffer)
{
    for (std::size_t i{0}; i < aristas.size(); i++)
    {
        const m3d::Vec2 p0 = pantalla[aristas[i].a];
        const m3d::Vec2 p1 = pantalla[aristas[i].b];
        const int n = std::max(std::abs(p1.x - p0.x), std::abs(p1.y - p0.y));
        if (n == 0)
        {
            continue;
        }
        for (int j = 0; j <= n; ++j)
        {
            const float t = j / static_cast<float>(n);
            const m3d::Vec2 p = m3d::lerp(p0, p1, t);

            const int row = std::round(p.x);
            const int col = std::round(p.y);

            if (0 <= row && row < H && 0 <= col && col < W)
            {
                buffer[row][col] = '#';
            }
        }
    }
}

int main()
{
    std::array<std::string, H> buffer{};
    buffer.fill(std::string(W, ' '));

    const std::vector<m3d::Vec3> vertices{
        {{-1.0f, -1.0f, -1.0f},
         {-1.0f, -1.0f, 1.0f},
         {-1.0f, 1.0f, -1.0f},
         {-1.0f, 1.0f, 1.0f},
         {1.0f, -1.0f, -1.0f},
         {1.0f, -1.0f, 1.0f},
         {1.0f, 1.0f, -1.0f},
         {1.0f, 1.0f, 1.0f}}};
    std::vector<AB> aristas{};
    std::vector<m3d::Vec2> pantalla{};

    vertex_calc(vertices, pantalla);
    aristas_calc(vertices, aristas);
    paint(aristas, pantalla, buffer);

    for (const std::string &row : buffer)
    {
        std::cout << row << '\n';
    }
    return 0;
}
