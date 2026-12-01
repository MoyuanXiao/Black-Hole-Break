/**
 * @file blackhole_overlay_shader_compiler.c
 * @brief Compile analytic fallback or bounded geodesic D3D11 shaders.
 */

#define COBJMACROS
#include <d3dcompiler.h>

#include "blackhole_overlay_shader_compiler.h"
#include "blackhole_overlay_shader.h"
#include "blackhole_geodesic_common.h"
#include "blackhole_geodesic_motion.h"
#include "blackhole_geodesic_disk.h"
#include "blackhole_geodesic_trace.h"
#include "blackhole_geodesic_main.h"

#include <stdlib.h>
#include <string.h>

static const char* const kAnalyticParts[] = {
    kBlackHoleShaderPart1, kBlackHoleShaderPart2, kBlackHoleShaderPart3
};
static const char* const kGeodesicParts[] = {
    kBlackHoleGeodesicCommon, kBlackHoleGeodesicMotion,
    kBlackHoleGeodesicDisk, kBlackHoleGeodesicTrace, kBlackHoleGeodesicMain
};

static char* JoinShader(const char* const* parts, size_t count, SIZE_T* length) {
    *length = 0;
    for (size_t i = 0; i < count; ++i) *length += strlen(parts[i]);
    char* source = (char*)malloc(*length + 1);
    if (!source) return NULL;
    size_t offset = 0;
    for (size_t i = 0; i < count; ++i) {
        size_t partLength = strlen(parts[i]);
        memcpy(source + offset, parts[i], partLength);
        offset += partLength;
    }
    source[offset] = '\0';
    return source;
}

static BOOL Compile(const char* entry, const char* target, const char* source,
                    SIZE_T length, ID3DBlob** blob) {
    ID3DBlob* errors = NULL;
    HRESULT result = D3DCompile(source, length, NULL, NULL, NULL, entry, target,
        D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, blob, &errors);
    if (errors) ID3D10Blob_Release(errors);
    return SUCCEEDED(result) && *blob;
}

BOOL BlackHoleOverlay_CreateShaders(ID3D11Device* device, BOOL traced,
                                    ID3D11VertexShader** vertexShader,
                                    ID3D11PixelShader** pixelShader) {
    if (!device || !vertexShader || !pixelShader) return FALSE;
    const char* const* parts = traced ? kGeodesicParts : kAnalyticParts;
    size_t count = traced ? _countof(kGeodesicParts) : _countof(kAnalyticParts);
    SIZE_T length = 0;
    char* source = JoinShader(parts, count, &length);
    ID3DBlob* vertex = NULL;
    ID3DBlob* pixel = NULL;
    BOOL success = source && Compile("VSMain", "vs_4_0", source, length, &vertex) &&
        Compile("PSMain", "ps_4_0", source, length, &pixel) &&
        SUCCEEDED(ID3D11Device_CreateVertexShader(device,
            ID3D10Blob_GetBufferPointer(vertex), ID3D10Blob_GetBufferSize(vertex),
            NULL, vertexShader)) &&
        SUCCEEDED(ID3D11Device_CreatePixelShader(device,
            ID3D10Blob_GetBufferPointer(pixel), ID3D10Blob_GetBufferSize(pixel),
            NULL, pixelShader));
    if (!success) {
        if (*pixelShader) ID3D11PixelShader_Release(*pixelShader);
        if (*vertexShader) ID3D11VertexShader_Release(*vertexShader);
        *pixelShader = NULL;
        *vertexShader = NULL;
    }
    if (vertex) ID3D10Blob_Release(vertex);
    if (pixel) ID3D10Blob_Release(pixel);
    free(source);
    return success;
}
