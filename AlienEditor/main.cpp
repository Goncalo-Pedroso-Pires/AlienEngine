#include "Core/Engine.h"
#include "Renderer/GpuContext.h"

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlgpu3.h>

#include <iostream>

int main() {
    const auto info = Alien::GetEngineInfo();
    std::cout << "[AlienEditor] Booting " << info.name
        << " v" << info.majorVersion << "." << info.minorVersion << "\n";

#ifndef NDEBUG
    constexpr bool enableDebugGpu = true;
#else
    constexpr bool enableDebugGpu = false;
#endif

	Alien::GpuContext gpu("AlienEditor", 1600, 900, enableDebugGpu);
    if(!gpu.IsValid()) {
        return 1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    ImGui::StyleColorsDark();

    // 2. Bind Platform (SDL3) and Renderer (SDL_GPU) backends
    ImGui_ImplSDL3_InitForSDLGPU(gpu.GetWindow());

    ImGui_ImplSDLGPU3_InitInfo gpuInitInfo{};
    gpuInitInfo.Device = gpu.GetDevice();
    gpuInitInfo.ColorTargetFormat = gpu.GetSwapchainFormat();
    gpuInitInfo.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
    gpuInitInfo.SwapchainComposition = SDL_GPU_SWAPCHAINCOMPOSITION_SDR;
    gpuInitInfo.PresentMode = SDL_GPU_PRESENTMODE_VSYNC;
    ImGui_ImplSDLGPU3_Init(&gpuInitInfo);

	bool running = true;
    while (running)
    {
        SDL_Event event{};
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
                event.window.windowID == SDL_GetWindowID(gpu.GetWindow())) {
                running = false;
            }
        }

        // 3. Build immediate-mode Editor UI on the CPU
        ImGui_ImplSDLGPU3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

        const float frameMs = (io.Framerate > 0.0f) ? (1000.0f / io.Framerate) : 0.0f;

        ImGui::Begin("Viewport");
        ImGui::Text("3D Offscreen Render Target arrives in Quest 1.4!");
        ImGui::Text("GPU Backend: %s", gpu.GetDriverName());
        ImGui::Text("Frame Time: %.3f ms (%.1f FPS)", frameMs, io.Framerate);
        ImGui::End();

        ImGui::Begin("Scene Hierarchy");
        ImGui::TextDisabled("(Empty - Sparse-Set ECS arrives in Act 2)");
        ImGui::End();

        ImGui::Begin("Inspector");
        ImGui::TextDisabled("Select an entity to inspect its components.");
        ImGui::End();

        ImGui::Render();
        ImDrawData* drawData = ImGui::GetDrawData();
        const bool isMinimized = (drawData->DisplaySize.x <= 0.0f || drawData->DisplaySize.y <= 0.0f);

        // 4. Record GPU Command Buffer: Swapchain -> Copy Pass -> Render Pass -> Submit
        SDL_GPUCommandBuffer* cmdBuf = SDL_AcquireGPUCommandBuffer(gpu.GetDevice());
        if (!cmdBuf) {
            std::cerr << "[AlienEditor] SDL_AcquireGPUCommandBuffer failed: "
                << SDL_GetError() << "\n";
            break;
        }

        SDL_GPUTexture* swapchainTexture = nullptr;
        if (!SDL_WaitAndAcquireGPUSwapchainTexture(cmdBuf, gpu.GetWindow(), &swapchainTexture, nullptr, nullptr)) {
            std::cerr << "[AlienEditor] Swapchain acquire failed: " << SDL_GetError() << "\n";
            SDL_SubmitGPUCommandBuffer(cmdBuf);
            continue;
        }

        if (swapchainTexture != nullptr && !isMinimized) {
            // Mandatory Copy Pass BEFORE starting any Render Pass
            ImGui_ImplSDLGPU3_PrepareDrawData(drawData, cmdBuf);

            SDL_GPUColorTargetInfo colorTarget{};
            colorTarget.texture = swapchainTexture;
            colorTarget.clear_color = SDL_FColor{ 0.06f, 0.06f, 0.08f, 1.0f };
            colorTarget.load_op = SDL_GPU_LOADOP_CLEAR;
            colorTarget.store_op = SDL_GPU_STOREOP_STORE;

            SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(cmdBuf, &colorTarget, 1, nullptr);
            ImGui_ImplSDLGPU3_RenderDrawData(drawData, cmdBuf, renderPass);
            SDL_EndGPURenderPass(renderPass);
        }

        SDL_SubmitGPUCommandBuffer(cmdBuf);
    }

	gpu.WaitIdle();
	ImGui_ImplSDLGPU3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();

    return 0;
}
