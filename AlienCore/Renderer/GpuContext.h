#pragma once

#include <SDL3/SDL.h>

namespace Alien {

	class GpuContext {

	public:
		GpuContext(const char* title, int width, int height, bool enableDebugValidation);
		~GpuContext();

		GpuContext(const GpuContext&) = delete;
		GpuContext& operator=(const GpuContext&) = delete;

		bool IsValid() const { return m_window != nullptr && m_device != nullptr; }

		SDL_Window* GetWindow() const { return m_window; }
		SDL_GPUDevice* GetDevice() const { return m_device; }
		SDL_GPUTextureFormat GetSwapchainFormat() const;
		const char* GetDriverName() const;

		void WaitIdle() const;

	private:
		bool m_sdlInitialized = false;
		SDL_Window* m_window = nullptr;
		SDL_GPUDevice* m_device = nullptr;
	};

} // namespace Alien