#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;
class Texture2D;

/**
 * @class DepthStencilView
 * @brief Encapsula una vista de profundidad y plantilla (ID3D11DepthStencilView) de DirectX 11.
 *
 * Esta clase administra la creación, el uso y la liberación de la vista de
 * depth/stencil que se asocia a una textura de profundidad. Dicha vista se
 * utiliza durante el renderizado para realizar la prueba de profundidad
 * (depth test) y de plantilla (stencil test).
 */
class 
DepthStencilView
{
public:
	DepthStencilView() = default;
	~DepthStencilView() = default;

	/**
 * @brief Inicializa la vista de profundidad y plantilla con la dimensión por defecto.
 *
 * @param device       Dispositivo de DirectX 11 usado para crear la vista.
 * @param depthStencil Textura 2D que servirá como búfer de profundidad.
 * @param format       Formato DXGI de la vista (por ejemplo, DXGI_FORMAT_D24_UNORM_S8_UINT).
 * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
 */
	HRESULT
	init(Device& device, Texture2D& depthStencil, DXGI_FORMAT format);

	/**
 * @brief Inicializa la vista de profundidad y plantilla especificando la dimensión de la vista.
 *
 * @param device        Dispositivo de DirectX 11 usado para crear la vista.
 * @param depthStencil  Textura 2D que servirá como búfer de profundidad.
 * @param format        Formato DXGI de la vista.
 * @param viewDimension Dimensión de la vista (por ejemplo, D3D11_DSV_DIMENSION_TEXTURE2D
 *                      o D3D11_DSV_DIMENSION_TEXTURE2DMS para multimuestreo).
 * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
 */
	HRESULT
	init(Device& device,
			Texture2D& depthStencil,
			DXGI_FORMAT format,
			D3D11_DSV_DIMENSION viewDimension);
	/**
	 * @brief Actualiza el estado de la vista.
	 * @note Actualmente no realiza ninguna operación; se conserva por consistencia
	 *       con el ciclo de vida del resto de las clases del motor.
	 */
	void
	update() {};

	/**
 * @brief Limpia el búfer de profundidad y plantilla en el contexto de dispositivo.
 *
 * @param deviceContext Contexto de dispositivo sobre el que se realiza la operación.
 */
	void
	render(DeviceContext& deviceContext);

	/**
 * @brief Libera el recurso ID3D11DepthStencilView y lo deja en nullptr.
 */
	void
	destroy();

	/**
	 * @brief Obtiene el puntero a la vista de profundidad y plantilla nativa.
	 * @return Puntero a ID3D11DepthStencilView, o nullptr si aún no se ha inicializado.
	 */
	ID3D11DepthStencilView*
	getDepthStencilView() const
	{
		return m_depthStencilView;}


public:
	ID3D11DepthStencilView* m_depthStencilView = nullptr;
};
