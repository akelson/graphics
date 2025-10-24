#include <SDL.h>
#include <iostream>
#include <span>
#include <array>
#include "linalg/matrix.h"
#include "geometry/primatives.h"
#include "rasterization/scanline.h"
#include "rasterization/rasterizable.h"
#include "rasterization/render.h"
#include "geometry/wireframe.h"
#include "geometry/camera.h"
#include "linalg/rotation.h"
#include <chrono>

class Canvas
{
    public:
        Canvas(std::span<uint8_t> px, Vector<size_t, 2> size) :
            px_(px),
            size_(size)
        {
        }

        void set_px(std::array<int, 2> uv)
        {
            if (uv[0] < 0 || uv[0] >= static_cast<int>(size_(0)) ||
                uv[1] < 0 || uv[1] >= static_cast<int>(size_(1)))
            {
                return;
            }

            const size_t inner_stride = 4;
            const size_t outer_stride = inner_stride * size_(0);
            const int u = uv[0];
            const int v = uv[1];
            px_[u * inner_stride + v * outer_stride + 0] = 0xff; // b
            px_[u * inner_stride + v * outer_stride + 1] = 0xff; // g
            px_[u * inner_stride + v * outer_stride + 2] = 0xff; // r
        }

        void clear()
        {
            std::fill(px_.begin(), px_.end(), 0);
        }

    private:
        std::span<uint8_t> px_;
        Vector<size_t, 2> size_;
};

int main(int argc, char* args[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    const size_t width = 480;
    const size_t height = 480;

    // Create a window
    SDL_Window* window = SDL_CreateWindow(
        "SDL2 Hello World",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        width,
        height,
        SDL_WINDOW_SHOWN
    );
    if (window == nullptr) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if(!renderer) {
        fprintf(stderr, "Could not create renderer\n");
        return 1;
    }

    SDL_Texture* buffer = SDL_CreateTexture(renderer,
        SDL_PIXELFORMAT_BGRA8888,
        SDL_TEXTUREACCESS_STREAMING, 
        width,
        height);

    void *p;
    int pitch;
    
    geometry::primatives::LineSegment<int> seg1{
        .p0 = {50, 40},
        .p1 = {200, 250}
    };

    rasterizable::LineSegment seg1_raster = 
        rasterizable::make_rasterizable_line_segment(seg1);

    geometry::Wireframe<float> cube = geometry::cube_wireframe().cast<float>();
    float cube_size = 50;
    cube.transform(cube_size/2 * Matrix<float, 3, 3>::Identity());

    Matrix<float, 3, 4> camera_matrix = 
        geometry::create_camera_matrix(300.0f, 300.0f, 240.0f, 240.0f);

    // Keep the window open until a quit event
    bool quit = false;
    SDL_Event e;
    int frame_count = 0;
    std::chrono::time_point start = std::chrono::high_resolution_clock::now();
    Vector<float, 3> angle{0.0f, 0.0f, 0.0f};
    while (!quit) {
        SDL_LockTexture(buffer,
            NULL,      // NULL means the *whole texture* here.
            &p,
            &pitch);

        std::span<uint8_t> pixels(static_cast<uint8_t *>(p), width * height * 4);

        Canvas canvas(pixels, {width, height});
        canvas.clear();

        auto cube_copy = cube;
        angle += Vector<float, 3>{0.001f, 0.002f, 0.003f};
        cube_copy.transform(rotation_matrix_from_euler<float>(angle(0), angle(1), angle(2)));
        cube_copy.translate(Vector<float, 3>{0, 0, 100.0f});
        rasterizable::render(canvas, camera_matrix, cube_copy);

        SDL_UnlockTexture(buffer);
    
        SDL_RenderCopy(renderer, buffer, NULL, NULL);

        SDL_RenderPresent(renderer);

        frame_count++;
        std::chrono::time_point cur = std::chrono::high_resolution_clock::now();

        if (cur - start > std::chrono::seconds(5)) {
            std::chrono::duration<double> elapsed = cur - start;
            std::cout << "FPS: " << frame_count / elapsed.count() << "\n";
            start = cur;
            frame_count = 0;
        }

        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }
    }

    // Destroy window and quit SDL
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}