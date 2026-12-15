/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "settings/MediaSettings.h"
#include "utils/XMLUtils.h"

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
