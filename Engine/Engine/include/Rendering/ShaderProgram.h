#pragma once
#include "Engine/Prerequisites.h"
#include "Rendering/InputLayout.h"


class Device;
class DeviceContext;
class LayoutBuilder;

/**
 * @class ShaderProgram
 * @brief Administra un programa de shaders (vertex y pixel shader) de DirectX 11.
 *
 * Esta clase se encarga de compilar los shaders a partir de un archivo HLSL,
 * crear los objetos ID3D11VertexShader e ID3D11PixelShader, construir el
 * diseño de entrada (InputLayout) asociado al vertex shader y establecerlos
 * en el pipeline gráfico durante el renderizado.
 */
class
    ShaderProgram {
public:

    ShaderProgram() = default;

    ~ShaderProgram() = default;

    /**
    * @brief Inicializa el programa de shaders a partir de un archivo.
    *
    * Compila y crea los shaders del archivo indicado y construye el
    * diseño de entrada con el LayoutBuilder recibido.
    *
    * @param device        Dispositivo de DirectX 11 usado para crear los recursos.
    * @param fileName      Ruta del archivo HLSL que contiene los shaders.
    * @param layoutBuilder Constructor que define el diseño de entrada de los vértices.
    * @return S_OK si la inicialización fue exitosa; en caso contrario, un código HRESULT de error.
    */
    HRESULT
        init(Device& device, const std::string& fileName, LayoutBuilder layoutBuilder);

    /**
    * @brief Actualiza el estado del programa de shaders.
    * @note Se conserva por consistencia con el ciclo de vida del resto de las clases del motor.
    */
    void
        update();

    /**
    * @brief Establece el vertex shader, el pixel shader y el input layout en el pipeline.
    *
    * @param deviceContext Contexto de dispositivo sobre el que se realiza la operación.
    */
    void
        render(DeviceContext& deviceContext);

    /**
    * @brief Establece en el pipeline únicamente el shader del tipo indicado.
    *
    * @param deviceContext Contexto de dispositivo sobre el que se realiza la operación.
    * @param type          Tipo de shader a establecer (vertex o pixel).
    */
    void
        render(DeviceContext& deviceContext, ShaderType type);


    void
        destroy();

    /**
    * @brief Crea el diseño de entrada (input layout) del vertex shader.
    *
    * @param device        Dispositivo de DirectX 11 usado para crear el input layout.
    * @param layoutBuilder Constructor que define los elementos del diseño de entrada.
    * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
    */
    HRESULT
        CreateInputLayout(Device& device, LayoutBuilder);

    /**
    * @brief Crea un shader del tipo indicado usando el archivo almacenado en la clase.
    *
    * @param device Dispositivo de DirectX 11 usado para crear el shader.
    * @param type   Tipo de shader a crear (vertex o pixel).
    * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
    */
    HRESULT
        CreateShader(Device& device, ShaderType type);

    /**
    * @brief Crea un shader del tipo indicado a partir de un archivo específico.
    *
    * @param device   Dispositivo de DirectX 11 usado para crear el shader.
    * @param type     Tipo de shader a crear (vertex o pixel).
    * @param fileName Ruta del archivo HLSL que contiene el shader.
    * @return S_OK si la creación fue exitosa; en caso contrario, un código HRESULT de error.
    */
    HRESULT
        CreateShader(Device& device, ShaderType type, const std::string& fileName);

    /**
    * @brief Compila un shader HLSL desde un archivo.
    *
    * @param szFileName    Ruta del archivo HLSL a compilar.
    * @param szEntryPoint  Nombre de la función de entrada del shader (por ejemplo, "VS" o "PS").
    * @param szShaderModel Modelo de shader a utilizar (por ejemplo, "vs_4_0" o "ps_4_0").
    * @param ppBlobOut     Salida: búfer con el código compilado del shader.
    * @return S_OK si la compilación fue exitosa; en caso contrario, un código HRESULT de error.
    */
    HRESULT
        CompileShaderFromFile(char* szFileName,
            LPCSTR szEntryPoint,
            LPCSTR szShaderModel,
            ID3DBlob** ppBlobOut);

public:
	// Punteros a los shaders y al input layout
    ID3D11VertexShader* m_VertexShader = nullptr;
    // Puntero al pixel shader de DirectX 11
    ID3D11PixelShader* m_PixelShader = nullptr;
    // Diseño de entrada asociado al vertex shader
    InputLayout m_inputLayout;

private:

	// Nombre del archivo HLSL que contiene los shaders
    std::string m_shaderFileName;
	// Búferes que almacenan el código compilado de los shaders
    ID3DBlob* m_vertexShaderData = nullptr;
	// Búfer que almacena el código compilado del pixel shader
    ID3DBlob* m_pixelShaderData = nullptr;
};