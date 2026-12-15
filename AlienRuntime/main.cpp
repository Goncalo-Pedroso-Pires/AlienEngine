#include "Core/Engine.h"
#include "Renderer/GpuContext.h"
#include <iostream>

int main() {
    const auto info = Alien::GetEngineInfo();
    std::cout << "[AlienRuntime] Linked " << info.name
              << " v" << info.majorVersion << "." << info.minorVersion << "\n";

#ifndef NDEBUG
    constexpr bool enableDebugGpu = true;
#else
    constexpr bool enableDebugGpu = false;
#endif

    Alien::GpuContext gpu("AlienRuntime", 1280, 720, enableDebugGpu);
    if(!gpu.IsValid()) {
        return 1;
	}

	bool running = true;
    while(running) {
		SDL_Event event{};
		while(SDL_PollEvent(&event)) {
			if(event.type == SDL_EVENT_QUIT) {
				running = false;
			}
            if(event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
                running = false;
            }
		}

        SDL_GPUCommandBuffer* cmdBuf = SDL_AcquireGPUCommandBuffer(gpu.GetDevice());
        if(!cmdBuf) {
			std::cerr << "[AlienRuntime] SDL_AcquireGPUCommandBuffer failed: " << SDL_GetError() << "\n";
			break;
		}

        SDL_GPUTexture* swapchainTexture = nullptr;
        if (!SDL_WaitAndAcquireGPUSwapchainTexture(cmdBuf, gpu.GetWindow(), &swapchainTexture, nullptr, nullptr)) {
			std::cerr << "[AlienRuntime] Swapchain acquire failed: " << SDL_GetError() << "\n";
            continue;
        }

        if(swapchainTexture != nullptr) {
            SDL_GPUColorTargetInfo colorTarget{};
			colorTarget.texture = swapchainTexture;
			colorTarget.clear_color = SDL_FColor{ 0.08f, 0.11f, 0.17f, 1.0f };
			colorTarget.load_op = SDL_GPU_LOADOP_CLEAR;
			colorTarget.store_op = SDL_GPU_STOREOP_STORE;

            SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(cmdBuf, &colorTarget, 1, nullptr);
			SDL_EndGPURenderPass(renderPass);
        }

		SDL_SubmitGPUCommandBuffer(cmdBuf);
    }

    return 0;
}
