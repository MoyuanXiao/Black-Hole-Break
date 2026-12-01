#ifndef CATIME_BLACKHOLE_OVERLAY_SHADER_COMPILER_H
#define CATIME_BLACKHOLE_OVERLAY_SHADER_COMPILER_H

#include <d3d11.h>

BOOL BlackHoleOverlay_CreateShaders(ID3D11Device* device, BOOL traced,
                                    ID3D11VertexShader** vertexShader,
                                    ID3D11PixelShader** pixelShader);

#endif /* CATIME_BLACKHOLE_OVERLAY_SHADER_COMPILER_H */
