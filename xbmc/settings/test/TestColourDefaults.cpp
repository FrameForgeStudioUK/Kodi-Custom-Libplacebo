/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "settings/MediaSettings.h"
#include "utils/XMLUtils.h"

#include <utility>

#include <tinyxml.h>

#include <gtest/gtest.h>

namespace
{
class CTestMediaSettings : public CMediaSettings
{
};
} // namespace

TEST(TestColourDefaults, PersistsSeparateSdrAndHdrLevels)
{
  CTestMediaSettings settings;
  CVideoSettings current;
  current.m_PlaceboColorAdjustmentEnabled = true;
  current.m_PlaceboBrightnessSdrSdr = 54.0f;
  current.m_PlaceboContrastSdrSdr = 48.0f;
  settings.SetDefaultColourLevels(false, current);

  current.m_PlaceboBrightnessSdrSdr = 75.0f;
  current.m_PlaceboBrightnessHdrSdr = 58.0f;
  current.m_PlaceboContrastHdrSdr = 52.0f;
  current.m_PlaceboBrightnessHdrHdr = 51.0f;
  current.m_FFmpegSharpenEnabled = true;
  settings.SetDefaultColourLevels(true, current);

  TiXmlElement xml("settings");
  ASSERT_TRUE(settings.Save(&xml));
  const auto* saved = xml.FirstChildElement("defaultvideosettings");
  ASSERT_NE(saved, nullptr);
  bool enabled = false;
  ASSERT_TRUE(XMLUtils::GetBoolean(saved, "placebocoloradjustmentenabled", enabled));
  EXPECT_TRUE(enabled);
  float value = -1.0f;
  ASSERT_TRUE(XMLUtils::GetFloat(saved, "placebobrightnesssdrsdr", value));
  EXPECT_FLOAT_EQ(value, 54.0f);
  ASSERT_TRUE(XMLUtils::GetFloat(saved, "placebocontrastsdrsdr", value));
  EXPECT_FLOAT_EQ(value, 48.0f);
  ASSERT_TRUE(XMLUtils::GetFloat(saved, "placebobrightnesshdrsdr", value));
  EXPECT_FLOAT_EQ(value, 58.0f);
  ASSERT_TRUE(XMLUtils::GetFloat(saved, "placebocontrasthdrsdr", value));
  EXPECT_FLOAT_EQ(value, 52.0f);
  ASSERT_TRUE(XMLUtils::GetFloat(saved, "placebobrightnesshdrhdr", value));
  EXPECT_FLOAT_EQ(value, 51.0f);
  EXPECT_FALSE(settings.GetDefaultVideoSettings().m_FFmpegSharpenEnabled);
}

TEST(TestColourDefaults, DisabledAdjustmentsSaveNeutralValuesWithoutChangingOtherSource)
{
  CTestMediaSettings settings;
  auto& defaults = settings.GetDefaultVideoSettings();
  defaults.m_PlaceboColorAdjustmentEnabled = false;
  defaults.m_PlaceboBrightnessSdrSdr = 67.0f; // Disabled by a legacy profile.
  CVideoSettings current;
  current.m_PlaceboColorAdjustmentEnabled = true;
  current.m_PlaceboBrightnessHdrSdr = 59.0f;
  settings.SetDefaultColourLevels(true, current);
  EXPECT_FLOAT_EQ(defaults.m_PlaceboBrightnessSdrSdr, 50.0f);
  EXPECT_FLOAT_EQ(defaults.m_PlaceboBrightnessHdrSdr, 59.0f);

  current.m_PlaceboColorAdjustmentEnabled = false;
  current.m_PlaceboBrightnessSdrSdr = 69.0f;
  settings.SetDefaultColourLevels(false, current);
  EXPECT_FLOAT_EQ(defaults.m_PlaceboBrightnessSdrSdr, 50.0f);
  EXPECT_FLOAT_EQ(defaults.m_PlaceboBrightnessHdrSdr, 59.0f);
}

TEST(TestColourDefaults, SavesFiveControlsIndependentlyForFourSourceFormats)
{
  CTestMediaSettings settings;
  const SourceColourLevels sdr8{true, 51.0f, 49.0f, 20.1f, 52.0f, 4.0f};
  const SourceColourLevels sdr10{true, 52.0f, 50.0f, 20.2f, 53.0f, 5.0f};
  const SourceColourLevels hdr8{true, 53.0f, 51.0f, 20.3f, 54.0f, 6.0f};
  const SourceColourLevels hdr10{true, 54.0f, 52.0f, 20.4f, 55.0f, 7.0f};

  ASSERT_TRUE(settings.SetSourceColourDefault(false, 8, sdr8));
  ASSERT_TRUE(settings.SetSourceColourDefault(false, 10, sdr10));
  ASSERT_TRUE(settings.SetSourceColourDefault(true, 8, hdr8));
  ASSERT_TRUE(settings.SetSourceColourDefault(true, 10, hdr10));
  EXPECT_FALSE(settings.SetSourceColourDefault(false, 0, hdr10));
  EXPECT_FALSE(settings.SetSourceColourDefault(true, 12, sdr8));

  EXPECT_EQ(settings.GetSourceColourDefault(false, 8), sdr8);
  EXPECT_EQ(settings.GetSourceColourDefault(false, 10), sdr10);
  EXPECT_EQ(settings.GetSourceColourDefault(true, 8), hdr8);
  EXPECT_EQ(settings.GetSourceColourDefault(true, 10), hdr10);
  EXPECT_FALSE(settings.GetSourceColourDefault(true, 0));
  EXPECT_FALSE(settings.GetSourceColourDefault(true, 12));

  TiXmlElement xml("settings");
  ASSERT_TRUE(settings.Save(&xml));
  const auto* profiles = xml.FirstChildElement("sourcecolourdefaults");
  ASSERT_NE(profiles, nullptr);
  const auto* hdr10Xml = profiles->FirstChildElement("hdr10");
  ASSERT_NE(hdr10Xml, nullptr);
  for (const auto& [name, expected] : {std::pair{"brightness", hdr10.brightness},
                                       std::pair{"contrast", hdr10.contrast},
                                       std::pair{"gamma", hdr10.gamma},
                                       std::pair{"saturation", hdr10.saturation},
                                       std::pair{"hue", hdr10.hue}})
  {
    float value = -1.0f;
    ASSERT_TRUE(XMLUtils::GetFloat(hdr10Xml, name, value));
    EXPECT_FLOAT_EQ(value, expected);
  }
}

TEST(TestColourDefaults, UsesSourceProfileForHdrFilmOnSdrOutput)
{
  CVideoSettings active;
  const SourceColourLevels hdr10{true, 53.0f, 47.0f, 21.0f, 54.0f, 2.0f};
  active.ApplySourceColourLevels(true, false, hdr10);
  EXPECT_EQ(active.GetSourceColourLevels(true, false), hdr10);
  EXPECT_FLOAT_EQ(active.GetSourceColourLevels(false, false).brightness, 50.0f);
  EXPECT_FLOAT_EQ(active.GetSourceColourLevels(true, true).brightness, 50.0f);
  EXPECT_FALSE(active.m_FFmpegSharpenEnabled);
}
