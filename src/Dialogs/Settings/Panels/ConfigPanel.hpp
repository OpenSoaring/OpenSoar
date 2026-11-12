// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include "Renderer/SymbolRenderer.hpp"

#include <functional>

class Button;
class CheckBoxControl;

namespace ConfigPanel {
/**
 * True while Configuration is open. Landscape panels borrow actions
 * into its button column. A panel opened on its own has no column.
 */
[[gnu::pure]]
bool
HasExtraButtons() noexcept;

/**
 * @param i 1-based. Landscape stacks above Previous; portrait shows
 * only 1 and 2 beside Expert.
 */
Button &BorrowExtraButton(
  unsigned i,
  const char *caption,
  std::function<void()> callback,
  SymbolRenderer::Icon icon = SymbolRenderer::Icon::NONE) noexcept;
void ReturnExtraButton(unsigned i);

CheckBoxControl &GetExpertCheckbox() noexcept;

/**
 * Close the configuration dialog and open it again at the current
 * page, once all pages have saved their values.  For a setting that
 * changes the texts of the dialog itself, such as the language, which
 * the pilot wants to see right away.
 */
void RequestReopen() noexcept;

/**
 * Close the configuration dialog once all pages have saved their
 * values to the profile, and then open the profile list.  Another
 * profile is only loaded by a restart, and what was set in the dialog
 * must be in the current profile before that.
 */
void RequestProfileList() noexcept;
};
