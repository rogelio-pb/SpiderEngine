#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;
class Texture;

class 
DepthStencilView
{
public:
	DepthStencilView();
	~DepthStencilView();

	HRESULT
	init(Device& device, Texture& depthStencil, DXGI_FORMAT format);

	HRESULT
	init(Device& device,
			Texture& depthStencil,
			DXGI_FORMAT format,
			D3D11_DSV_DIMENSION viewDimension);

	void
	update() {};

	void
	render(DeviceContext& deviceContext);

	void
	destroy();

	ID3D11DepthStencilView*
	getDepthStencilView() const
	{
		return m_depthStencilView;}


public:
	ID3D11DepthStencilView* m_depthStencilView = nullptr;
};
