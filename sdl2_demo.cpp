#include <SDL.h>
#include <iostream>
#include <span>
#include <array>
#include "linalg/matrix.h"
#include "geometry/primatives.h"
#include "rasterization/scanline.h"
#include "rasterization/rasterizable.h"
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
            const size_t inner_stride = 4;
            const size_t outer_stride = inner_stride * size_(0);
            const int u = uv[0];
            const int v = uv[1];
            px_[u * inner_stride + v * outer_stride + 0] = 0xff; // b
            px_[u * inner_stride + v * outer_stride + 1] = 0xff; // g
            px_[u * inner_stride + v * outer_stride + 2] = 0xff; // r
        }

        template <typename T_Drawable>
        void draw(const T_Drawable &drawable)
        {
            // Loop over every pixel in the canvas
            for(int v = 0; v < size_(1); v++)
            for(int u = 0; u < size_(0); u++)
            {
                Vector<float, 2> uv = {float(u), float(v)};
                if (test(drawable, uv)) set_px({u, v});
            }
        }

        template <typename T>
        void draw2(T &drawable)
        {
            // Loop over every pixel in the canvas
            for(int v = 0; v < size_(1); v++)
            {
                drawable.init_v(v);
                for(int u = -1; u < int(size_(0)); u++)
                {
                    const int next_u = drawable.find_next_u(u);
                    if (next_u < 0 || next_u >= size_(1)) break;
                    set_px({next_u, v});
                    u = next_u - 1;
                }
            }
        }

        template <typename T>
        void draw3(T drawables)
        {
            // Loop over every pixel in the canvas
            for(int v = 0; v < size_(1); v++)
            {
                for (auto &drawable : drawables)
                {
                    drawable.init_v(v);
                }
                for(int u = -1; u < int(size_(0)); u++)
                {
                    int next_u = -1;
                    for (auto &drawable : drawables)
                    {
                        const int candidate_u = drawable.find_next_u(u);
                        if (candidate_u < next_u && candidate_u >= 0 || next_u < 0)
                        {
                            next_u = candidate_u;
                        }
                    }
                    if (next_u < 0 || next_u >= size_(1)) break;
                    set_px({next_u, v});
                    u = next_u - 1;
                }
            }
        }

        bool test(const Circle &c, Vector<float, 2> uv)
        {
            const int u = uv(0);
            const int v = uv(1);
            const int a = (u - c.x0(0));
            const int b = (v - c.x0(1));
            const int R = c.R;
            return (a*a + b*b < R*R);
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
    
    auto l1 = rasterization::scanline::LineGradualPositiveSlope{
        .dv_du = {1, 1},
        .cursor = {20, 20}
    };

    std::vector<rasterization::scanline::LineGradualPositiveSlope> lines(1, l1);
    int y = 0;
    //for (auto &line : lines)
    //{
    //    line.cursor = {0, y};

    //    y += 4;

    //    if (y > int(height)) y = 0;
    //}

    LineSegment<int> seg1{
        .p0 = {50, 40},
        .p1 = {100, 100}
    };

    rasterizable::RasterizableLineSegment seg1_raster = 
        rasterizable::make_rasterizable_line_segment(seg1);

    // Keep the window open until a quit event
    bool quit = false;
    SDL_Event e;
    int frame_count = 0;
    std::chrono::time_point start = std::chrono::high_resolution_clock::now();
    while (!quit) {
        SDL_LockTexture(buffer,
            NULL,      // NULL means the *whole texture* here.
            &p,
            &pitch);

        std::span<uint8_t> pixels(static_cast<uint8_t *>(p), width * height * 4);

        Canvas canvas(pixels, {width, height});

        //canvas.draw3(lines);
        rasterize(canvas, seg1_raster);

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