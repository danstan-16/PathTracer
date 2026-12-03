#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"

#include <cstdlib>

glm::vec3 RayColor(const Ray& ray)
{
    // TODO: Normalize the ray direction.
    glm::vec3 direction = glm::normalize(ray.m_direction);

    // TODO: Remap the vertical direction to a range of 0 to 1.
    float t = (direction.y + 1) * 0.5f;

    // TODO: Define the white and sky blue colors.
    glm::vec3 white = { 1.0f, 1.0f, 1.0f };
    glm::vec3 blue = { 0.5f, 0.7f, 1.0f };

    // TODO: Return the interpolated color.
    return glm::mix(white, blue, t);
}

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;
        float aspectRaio = WIDTH / HEIGHT;
        Camera camera(aspectRaio);

        // Clear the framebuffer to black.
        framebuffer.Clear();

        // Generate randomly positioned white pixels.
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                // TODO: Convert pixel coordinates to UV coordinates.
                float u = (x + 0.5f) / WIDTH;
                float v = ((y + 0.5f) / HEIGHT);
                glm::vec2 uv = { u, v };
                // TODO: Generate a ray using the camera.
                Ray ray = camera.GetRay(uv);

                // TODO: Calculate the color returned by the ray.
                glm::vec3 color = RayColor(ray);

                // TODO: Set the framebuffer pixel to the color.
                framebuffer.SetPixel(x, y, color);
            }
        }

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}