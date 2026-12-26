#include "effect.hpp"
#include "image_io.hpp"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

struct AppliedEffect {
    std::string name;
    int radius = 3;
};

static SDL_Texture *makeTexture(SDL_Renderer *renderer, const image &img) {
    std::vector<std::uint8_t> data;
    data.reserve(img.getWidth() * img.getHeight() * 4);

    for (std::size_t y = 0; y < img.getHeight(); y++) {
        for (std::size_t x = 0; x < img.getWidth(); x++) {
            const pixel &p = img.at(x, y);

            for (float v : {p.r, p.g, p.b, p.a}) {
                data.push_back(
                    static_cast<std::uint8_t>(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f));
            }
        }
    }

    SDL_Texture *texture = SDL_CreateTexture(renderer,
                                             SDL_PIXELFORMAT_RGBA32,
                                             SDL_TEXTUREACCESS_STATIC,
                                             static_cast<int>(img.getWidth()),
                                             static_cast<int>(img.getHeight()));

    if (!texture) {
        return nullptr;
    }

    SDL_UpdateTexture(texture, nullptr, data.data(), static_cast<int>(img.getWidth() * 4));

    return texture;
}

static image applyEffects(const image &original, const std::vector<AppliedEffect> &effects) {
    image current = original;

    for (const auto &effect : effects) {
        if (effect.name == "Grayscale") {
            current = grayscale(current);
        } else if (effect.name == "Box Blur") {
            current = boxBlur(current, effect.radius);
        } else if (effect.name == "Gaussian Blur") {
            current = gaussBlur(current, effect.radius);
        }
    }

    return current;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        SDL_Log("Usage: prism <image>");
        return 1;
    }

    image original = load_image(argv[1]);
    image current = original;

    std::vector<AppliedEffect> appliedEffects;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL initialization failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    if (!SDL_CreateWindowAndRenderer("Prism",
                                     1400,
                                     850,
                                     SDL_WINDOW_RESIZABLE,
                                     &window,
                                     &renderer)) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderVSync(renderer, 1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

    SDL_Texture *texture = makeTexture(renderer, current);

    int boxBlurRadius = 3;
    int gaussBlurRadius = 3;
    float zoom = 1.0f;
    bool running = true;

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);

            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        ImVec2 screen = ImGui::GetIO().DisplaySize;

        constexpr float leftWidth = 220.0f;
        constexpr float rightWidth = 280.0f;

        auto fixed =
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;

        bool changed = false;
        bool rebuild = false;

        // LEFT PANEL: EFFECTS

        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize({leftWidth, screen.y});

        ImGui::Begin("Effects", nullptr, fixed);

        ImGui::Text("Image Effects");
        ImGui::Separator();

        if (ImGui::Button("Grayscale", {-1, 35})) {
            appliedEffects.push_back({"Grayscale"});
            rebuild = true;
        }

        ImGui::Spacing();

        ImGui::Text("Box Blur Radius");
        ImGui::SliderInt("##NewBoxBlurRadius", &boxBlurRadius, 1, 25);

        if (ImGui::Button("Box Blur", {-1, 35})) {
            appliedEffects.push_back({"Box Blur", boxBlurRadius});
            rebuild = true;
        }

        ImGui::Spacing();

        ImGui::Text("Gaussian Blur Radius");
        ImGui::SliderInt("##NewGaussBlurRadius", &gaussBlurRadius, 1, 25);

        if (ImGui::Button("Gaussian Blur", {-1, 35})) {
            appliedEffects.push_back({"Gaussian Blur", gaussBlurRadius});
            rebuild = true;
        }

        ImGui::Separator();

        if (ImGui::Button("Undo", {-1, 35}) && !appliedEffects.empty()) {
            appliedEffects.pop_back();
            rebuild = true;
        }

        if (ImGui::Button("Save Image", {-1, 35})) {
            save_image(current, "output.png");
        }

        ImGui::Spacing();
        ImGui::Separator();

        ImGui::SliderFloat("Zoom", &zoom, 0.1f, 8.0f);

        ImGui::End();

        // RIGHT PANEL: APPLIED EFFECTS

        ImGui::SetNextWindowPos({screen.x - rightWidth, 0});
        ImGui::SetNextWindowSize({rightWidth, screen.y});

        ImGui::Begin("Effect Stack", nullptr, fixed);

        ImGui::Text("Applied Effects");
        ImGui::Separator();

        ImGui::Text("%zu effects", appliedEffects.size());

        for (std::size_t i = 0; i < appliedEffects.size(); i++) {
            ImGui::PushID(static_cast<int>(i));

            ImGui::Spacing();
            ImGui::Separator();

            ImGui::Text("%zu. %s", i + 1, appliedEffects[i].name.c_str());

            if (appliedEffects[i].name == "Box Blur" || appliedEffects[i].name == "Gaussian Blur") {

                if (ImGui::SliderInt("Radius", &appliedEffects[i].radius, 1, 25)) {
                    rebuild = true;
                }
            }

            ImGui::PopID();
        }

        ImGui::End();

        // REBUILD IMAGE WHEN EFFECTS CHANGE

        if (rebuild) {
            current = applyEffects(original, appliedEffects);
            changed = true;
        }

        if (changed) {
            if (texture) {
                SDL_DestroyTexture(texture);
            }

            texture = makeTexture(renderer, current);
        }

        // CENTER PANEL: IMAGE PREVIEW

        ImGui::SetNextWindowPos({leftWidth, 0});
        ImGui::SetNextWindowSize({screen.x - leftWidth - rightWidth, screen.y});

        ImGui::Begin("Image Preview", nullptr, fixed | ImGuiWindowFlags_HorizontalScrollbar);

        if (texture) {
            ImVec2 space = ImGui::GetContentRegionAvail();

            float width = static_cast<float>(current.getWidth());
            float height = static_cast<float>(current.getHeight());

            float fit = std::min(space.x / width, space.y / height);

            fit *= zoom;

            ImGui::Image((ImTextureID)(intptr_t)texture, {width * fit, height * fit});
        }

        ImGui::End();

        // RENDER

        ImGui::Render();

        SDL_RenderClear(renderer);

        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);

        SDL_RenderPresent(renderer);
    }

    // CLEANUP

    if (texture) {
        SDL_DestroyTexture(texture);
    }

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
