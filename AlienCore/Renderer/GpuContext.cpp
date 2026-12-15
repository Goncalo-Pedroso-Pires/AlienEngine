#include "Renderer/GpuContext.h"
#include <iostream>

namespace Alien {

	Alien::GpuContext::GpuContext(const char* title, int width, int height, bool enableDebugValidation)
	{
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			std::cerr << "[Alien Core] SDL_Init failed: " << SDL_GetError() << "\n";
			return;
		}
		m_sdlInitialized = true;

		const SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
		m_window = SDL_CreateWindow(title, width, height, flags);
		if (!m_window) {
			std::cerr << "[Alien Core] SDL_CreateWindow failed: " << SDL_GetError() << "\n";
			return;
		}

		const SDL_GPUShaderFormat supportedShaders =
			SDL_GPU_SHADERFORMAT_SPIRV |
			SDL_GPU_SHADERFORMAT_DXIL |
			SDL_GPU_SHADERFORMAT_MSL;

		m_device = SDL_CreateGPUDevice(supportedShaders, enableDebugValidation, nullptr);
		if (!m_device) {
			std::cerr << "[Alien Core] SDL_CreateGPUDevice failed: " << SDL_GetError() << "\n";
			return;
		}

		if(!SDL_ClaimWindowForGPUDevice(m_device, m_window))
		{
			std::cerr << "[Alien Core] SDL_ClaimWindowForGPUDevice failed: " << SDL_GetError() << "\n";
			SDL_DestroyGPUDevice(m_device);
			m_device = nullptr;
			return;
		}

		SDL_SetGPUSwapchainParameters(
			m_device,
			m_window,
			SDL_GPU_SWAPCHAINCOMPOSITION_SDR,
			SDL_GPU_PRESENTMODE_VSYNC);

		std::cout << "[Alien Core] GPU Device initialized using backend : " << GetDriverName() << "\n";

	}

	Alien::GpuContext::~GpuContext() {
		if (m_device) {
			SDL_WaitForGPUIdle(m_device);
			if (m_window) {
				SDL_ReleaseWindowFromGPUDevice(m_device, m_window);
			}
			SDL_DestroyGPUDevice(m_device);
			m_device = nullptr;
		}

		if (m_window) {
			SDL_DestroyWindow(m_window);
			m_window = nullptr;
		}

		if (m_sdlInitialized){
			SDL_Quit();
		}
	}

	SDL_GPUTextureFormat Alien::GpuContext::GetSwapchainFormat() const
	{
		return SDL_GetGPUSwapchainTextureFormat(m_device, m_window);
	}

	const char* Alien::GpuContext::GetDriverName() const
	{
		const char* driverName = SDL_GetGPUDeviceDriver(m_device);
		return driverName ? driverName : "Unknown";
	}

	void Alien::GpuContext::WaitIdle() const
	{
		if (m_device) {
			SDL_WaitForGPUIdle(m_device);
		}
	}

} // namespace Alien