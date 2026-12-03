/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <d3d11.h>
#include <dxgi1_4.h>

namespace DX
{
constexpr bool ShouldTry10BitSwapChain(D3D_FEATURE_LEVEL featureLevel,
                                        bool hardwareStereo,
                                        bool hdr,
                                        bool use10BitSdr)
{
  return featureLevel >= D3D_FEATURE_LEVEL_10_0 && !hardwareStereo && (hdr || use10BitSdr);
}

constexpr bool Supports10BitSwapChain(UINT capabilities)
{
  constexpr UINT required = D3D11_FORMAT_SUPPORT_TEXTURE2D | D3D11_FORMAT_SUPPORT_DISPLAY |
                            D3D11_FORMAT_SUPPORT_RENDER_TARGET | D3D11_FORMAT_SUPPORT_SHADER_SAMPLE |
                            D3D11_FORMAT_SUPPORT_BLENDABLE;
  return (capabilities & required) == required;
}

constexpr DXGI_COLOR_SPACE_TYPE SwapChainColorSpace(bool hdr)
{
  return hdr ? DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020 : DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709;
}
} // namespace DX
