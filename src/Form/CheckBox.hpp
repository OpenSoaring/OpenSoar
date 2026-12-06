// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include "ui/window/PaintWindow.hpp"

#include <string>
#include <cassert>
#include <functional>

struct DialogLook;
class ContainerWindow;
class Canvas;
struct PixelRect;

/**
 * Draw the checkbox box and optional check mark into the given rectangle.
 * Reusable helper used by `CheckBoxControl::OnPaint` and list renderers.
 */
void DrawCheckBox(Canvas &canvas, const DialogLook &look,
                  const PixelRect &box_rc,
                  bool checked, bool focused, bool pressed,
                  bool enabled) noexcept;

/**
 * This class is used for creating buttons.
 */
class CheckBoxControl : public PaintWindow {
  bool checked, dragging, pressed;

  /**
   * Draw the box at the right edge and the caption left aligned in
   * front of it, instead of the box first?  See SetBoxAtEnd().
   */
  bool box_at_end = false;

  const DialogLook *look;
  std::string caption;

  using Callback = std::function<void(bool)>;
  Callback callback;

public:
  void Create(ContainerWindow &parent, const DialogLook &look,
              std::string::const_pointer caption,
              const PixelRect &rc,
              const WindowStyle style,
              Callback _callback) noexcept;

  /**
   * Same as @ref Create, but with the @c WindowStyle that dialog bottom
   * bars and configuration panels use (@c Hide + @c TabStop) — the pattern
   * used for the configuration dialog "Expert" check box and the quick
   * guide.
   */
  void CreateInDialogForm(ContainerWindow &parent, const DialogLook &look,
                          std::string::const_pointer caption, const PixelRect &rc,
                          Callback callback) noexcept;

  [[gnu::pure]]
  static unsigned GetMinimumWidth(const DialogLook &look, unsigned height,
                                  std::string::const_pointer caption) noexcept;

  /**
   * Set the function that will receive click events.
   */
  void SetCallback(Callback _callback) noexcept {
    assert(!_callback);

    callback = std::move(_callback);
  }

  /**
   * Draw the box at the right edge of the control and the caption in
   * front of it.  A row of a settings form uses this: the caption
   * starts where the captions of the other rows start and may take
   * the whole width up to the box, and the boxes of several rows line
   * up at the edge, where a finger finds them.
   */
  void SetBoxAtEnd(bool value=true) noexcept {
    box_at_end = value;
    Invalidate();
  }

  bool GetState() const {
    return checked;
  }

  void SetState(bool value);

protected:
  void SetPressed(bool value);

  virtual bool OnClicked() noexcept;

  /* virtual methods from class Window */
  bool OnKeyCheck(unsigned key_code) const noexcept override;
  bool OnKeyDown(unsigned key_code) noexcept override;
  bool OnMouseMove(PixelPoint p, unsigned keys) noexcept override;
  bool OnMouseDown(PixelPoint p) noexcept override;
  bool OnMouseUp(PixelPoint p) noexcept override;
  void OnSetFocus() noexcept override;
  void OnKillFocus() noexcept override;
  void OnCancelMode() noexcept override;
  void OnPaint(Canvas &canvas) noexcept override;
};
