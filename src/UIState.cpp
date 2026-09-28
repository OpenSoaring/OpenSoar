// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "UIState.hpp"

void
UIState::Clear()
{
  screen_blanked = false;
  force_display_mode = DisplayMode::NONE;
  display_mode = DisplayMode::NONE;
  auxiliary_enabled = false;
  panel_index = 0;
  panel_name.clear();
  map_page_label.clear();
  map_overlay_label.clear();
  map_bottom_label.clear();
  page_overlay = PageLayout::Overlay::NONE;
  page_base_map = PageLayout::BaseMap::TERRAIN_TOPOGRAPHY;
  pages.Clear();
  page_indicator_time = {};
  page_indicator_count = 0;
  weather.Clear();
}
