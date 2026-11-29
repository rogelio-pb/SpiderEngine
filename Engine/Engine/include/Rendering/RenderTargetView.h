#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;
class Texture;
class DepthStencilView;

class 
RenderTargetView
{
public:
	RenderTargetView();
	~RenderTargetView();

	HRESULT
	init(Device& device, Texture& backBUffer, DXGI_FORMAT Format);

	HRESULT
	init(Device& device,
			Texture& inTex,
			D3D11_RTV_DIMENSION ViewDimension,
			DXGI_FORMAT Format);

	void
	update();

	void
	render(DeviceContext& deviceContext,
			DepthStencilView& depthStencilView,
			unsigned int numViews,
			const float ClearColor[4]);

	void
	render(DeviceContext& deviceContext,
			unsigned int numViews);

	void 
	destroy();

	ID3D11RenderTargetView*
		getRenderTargetView() const {
		return m_renderTargetView;
	}


private:
	ID3D11RenderTargetView* m_renderTargetView = nullptr;
};

