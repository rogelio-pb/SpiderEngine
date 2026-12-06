#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;

/**
 * @class RasterizerState
 * @brief Encapsula el estado del rasterizador (ID3D11RasterizerState) de DirectX 11.
 *
 * Esta clase administra la creación, el uso y la liberación del estado del
 * rasterizador, que controla cómo se convierten las primitivas geométricas en
 * píxeles: modo de relleno (sólido o alambre), descarte de caras (culling),
 * orientación de los triángulos frontales y recorte por profundidad.
 */
class
    RasterizerState {
public:
    RasterizerState() = default;

    ~RasterizerState() = default;

    /**
    * @brief Inicializa el estado del rasterizador con una configuración predeterminada.
    *
    * @param device Dispositivo de DirectX 11 usado para crear el estado.
    * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
    */
    HRESULT
        init(Device device);

    /**
  * @brief Inicializa el estado del rasterizador con parámetros personalizados.
  *
  * @param device     Dispositivo de DirectX 11 usado para crear el estado.
  * @param fill       Modo de relleno (D3D11_FILL_SOLID o D3D11_FILL_WIREFRAME).
  * @param cull       Modo de descarte de caras (D3D11_CULL_NONE, D3D11_CULL_FRONT o D3D11_CULL_BACK).
  * @param frontCCW   Si es true, los triángulos con orden antihorario se consideran frontales.
  * @param depthClip  Si es true, habilita el recorte (clipping) según la distancia de profundidad.
  * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
  */
    HRESULT
        init(Device& device,
            D3D11_FILL_MODE fill,
            D3D11_CULL_MODE cull,
            bool frontCCW,
            bool depthClip);

    /**
    * @brief Actualiza el estado del rasterizador.
    * @note Se conserva por consistencia con el ciclo de vida del resto de las clases del motor.
    */
    void
        update();

    /**
    * @brief Establece este estado del rasterizador en la etapa de rasterización del pipeline.
    *
    * @param deviceContext Contexto de dispositivo sobre el que se realiza la operación.
    */
    void
        render(DeviceContext& deviceContext);

    /**
    * @brief Libera el recurso ID3D11RasterizerState y lo deja en nullptr.
    */
    void
        destroy();

    /**
    * @brief Obtiene el puntero al estado del rasterizador nativo.
    *
    * @return Puntero a ID3D11RasterizerState, o nullptr si aún no se ha inicializado.
    */
    ID3D11RasterizerState*
        getRasterizerState() const {
        return m_rasterizerState;
    }

private:
    ID3D11RasterizerState* m_rasterizerState = nullptr;
};

