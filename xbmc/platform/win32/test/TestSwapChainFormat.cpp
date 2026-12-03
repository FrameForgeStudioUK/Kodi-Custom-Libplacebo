/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "rendering/dx/SwapChainFormat.h"

#include <gtest/gtest.h>

TEST(TestSwapChainFormat, Selects10BitOnlyWhenRequestedAndEligible)
{
  EXPECT_FALSE(DX::ShouldTry10BitSwapChain(D3D_FEATURE_LEVEL_11_0, false, false, false));
  EXPECT_TRUE(DX::ShouldTry10BitSwapChain(D3D_FEATURE_LEVEL_11_0, false, false, true));
  EXPECT_TRUE(DX::ShouldTry10BitSwapChain(D3D_FEATURE_LEVEL_11_0, false, true, false));
  EXPECT_FALSE(DX::ShouldTry10BitSwapChain(D3D_FEATURE_LEVEL_11_0, true, false, true));
  EXPECT_FALSE(DX::ShouldTry10BitSwapChain(D3D_FEATURE_LEVEL_9_3, false, false, true));
}

TEST(TestSwapChainFormat, RejectsUnsupported10BitTargets)
{
  constexpr UINT supported = D3D11_FORMAT_SUPPORT_TEXTURE2D | D3D11_FORMAT_SUPPORT_DISPLAY |
                             D3D11_FORMAT_SUPPORT_RENDER_TARGET | D3D11_FORMAT_SUPPORT_SHADER_SAMPLE |
                             D3D11_FORMAT_SUPPORT_BLENDABLE;
  EXPECT_TRUE(DX::Supports10BitSwapChain(supported));
  EXPECT_FALSE(DX::Supports10BitSwapChain(supported & ~D3D11_FORMAT_SUPPORT_DISPLAY));
  EXPECT_FALSE(DX::Supports10BitSwapChain(supported & ~D3D11_FORMAT_SUPPORT_SHADER_SAMPLE));
  EXPECT_FALSE(DX::Supports10BitSwapChain(0));
}

TEST(TestSwapChainFormat, KeepsSdrSignalingIndependentOfBitDepth)
{
  EXPECT_EQ(DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709, DX::SwapChainColorSpace(false));
  EXPECT_EQ(DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020, DX::SwapChainColorSpace(true));
}
