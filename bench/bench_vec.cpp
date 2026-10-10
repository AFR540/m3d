#include <iostream>
#include <random>
#include <m3d/vec3.hpp>
#include <vector>
#include <chrono>
#include <algorithm>

constexpr std::size_t N = 1'000'000;

m3d::f32 randomFloat(std::mt19937 &gen)
{
    std::uniform_real_distribution<float> dist{-100.0f, 100.0f};
    return dist(gen);
}

double length_time(const std::vector<m3d::Vec3> &v, std::vector<float> &len)
{
    auto t0 = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < v.size(); ++i)
    {
        len[i] = m3d::length(v[i]);
    }

    auto t1 = std::chrono::steady_clock::now();

    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

double length_squared_time(const std::vector<m3d::Vec3> &v, std::vector<float> &len)
{
    auto t0 = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < v.size(); ++i)
    {
        len[i] = m3d::length_squared(v[i]);
    }

    auto t1 = std::chrono::steady_clock::now();

    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

int main()
{
    std::vector<m3d::Vec3> v{};
    v.reserve(N);
    std::vector<float> len(N);
    std::vector<float> len_sqd(N);

    std::mt19937 gen{43};

    for (std::size_t i{0}; i < N; i++)
    {
        v.push_back({randomFloat(gen), randomFloat(gen), randomFloat(gen)});
    }

    std::cout << "\n\nSize: " << v.size();
    std::cout << "\n\nFirst vector: {" << v[0].x << ", " << v[0].y << ", " << v[0].z << "}";

    m3d::f32 sum{0};

    // Time for length
    std::vector<double> len_times(10);
    for (std::size_t i = 0; i < len_times.size(); i++)
    {
        len_times[i] = length_time(v, len);
    }
    double min_len_time = *std::min_element(len_times.begin(), len_times.end());

    // Time for length_squared
    std::vector<double> len_sqd_times(10);
    for (std::size_t i = 0; i < len_sqd_times.size(); i++)
    {
        len_sqd_times[i] = length_squared_time(v, len_sqd);
    }
    double min_len_sqd_time = *std::min_element(len_sqd_times.begin(), len_sqd_times.end());

    for (std::size_t i = 0; i < len.size(); i++)
    {
        sum += len[i];
        sum += len_sqd[i];
    }

    std::cout << "\n\nSuma: " << sum;
    std::cout << "\n\nLength time: " << min_len_time << " ms";
    std::cout << "\n\nLength squared time: " << min_len_sqd_time << " ms";
}
