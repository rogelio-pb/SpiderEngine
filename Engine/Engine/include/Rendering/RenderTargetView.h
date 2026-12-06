#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;
class Texture2D;
class DepthStencilView;

/**
 * @class RenderTargetView
 * @brief Encapsula una vista de destino de renderizado (ID3D11RenderTargetView) de DirectX 11.
 *
 * Esta clase administra la creación, el uso y la liberación de la vista que
 * permite al pipeline gráfico dibujar sobre una textura, por ejemplo el back
 * buffer de la cadena de intercambio (swap chain) o una textura auxiliar para
 * renderizado fuera de pantalla.
 */
class
    RenderTargetView {
public:
    RenderTargetView() = default;

    ~RenderTargetView() = default;

    /**
    * @brief Inicializa la vista de destino de renderizado a partir del back buffer.
    *
    * @param device     Dispositivo de DirectX 11 usado para crear la vista.
    * @param backBuffer Textura 2D del back buffer sobre la que se creará la vista.
    * @param Format     Formato DXGI de la vista (por ejemplo, DXGI_FORMAT_R8G8B8A8_UNORM).
    * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
    */
    HRESULT
        init(Device& device, Texture2D& backBuffer, DXGI_FORMAT Format);
    /**
    * @brief Inicializa la vista de destino de renderizado especificando la dimensión de la vista.
    *
    * @param device        Dispositivo de DirectX 11 usado para crear la vista.
    * @param inTex         Textura 2D sobre la que se creará la vista.
    * @param ViewDimension Dimensión de la vista (por ejemplo, D3D11_RTV_DIMENSION_TEXTURE2D
    *                      o D3D11_RTV_DIMENSION_TEXTURE2DMS para multimuestreo).
    * @param Format        Formato DXGI de la vista.
    * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
    */
    HRESULT
        init(Device& device,
            Texture2D& inTex,
            D3D11_RTV_DIMENSION ViewDimension,
            DXGI_FORMAT Format);

    /**
    * @brief Actualiza el estado de la vista.
    * @note Se conserva por consistencia con el ciclo de vida del resto de las clases del motor.
    */
    void
        update();

    /**
    * @brief Limpia el destino de renderizado y lo establece junto con el búfer de profundidad.
    *
    * Limpia la vista con el color indicado y la enlaza a la etapa de salida
    * (Output Merger) del pipeline, junto con la vista de profundidad y plantilla.
    *
    * @param deviceContext     Contexto de dispositivo sobre el que se realiza la operación.
    * @param depthStencilView  Vista de profundidad y plantilla que se enlaza junto al destino.
    * @param numViews          Número de destinos de renderizado a establecer.
    * @param ClearColor        Color RGBA (arreglo de 4 floats) con el que se limpia el destino.
    */
    void
        render(DeviceContext& deviceContext,
            DepthStencilView& depthStencilView,
            unsigned int numViews,
            const float ClearColor[4]);

    /**
    * @brief Establece el destino de renderizado sin búfer de profundidad.
    *
    * @param deviceContext Contexto de dispositivo sobre el que se realiza la operación.
    * @param numViews      Número de destinos de renderizado a establecer.
    */
    void
        render(DeviceContext& deviceContext,
            unsigned int numViews);


    void
        destroy();

    /**
    * @brief Obtiene el puntero a la vista de destino de renderizado nativa.
    *
    * @return Puntero a ID3D11RenderTargetView, o nullptr si aún no se ha inicializado.
    */
    ID3D11RenderTargetView*
        getRenderTargetView() const {
        return m_renderTargetView;
    }
private:
    ID3D11RenderTargetView* m_renderTargetView = nullptr;
};
