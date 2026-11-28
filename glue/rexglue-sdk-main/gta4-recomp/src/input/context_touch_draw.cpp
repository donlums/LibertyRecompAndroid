#include "input/context_touch_draw.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <string_view>

namespace gta4::input {
namespace {

bool DrawMobileAction(ImDrawList* draw, const ContextTouchControl& control,
                      ImVec2 c, float r, ImU32 ink) {
  using A = TouchAction;
  const auto pt = [&](float x, float y) { return ImVec2(c.x + x*r, c.y + y*r); };
  const float stroke = std::max(1.0f, r * 0.085f);
  switch (control.action) {
    case A::kAccelerate:
    case A::kBrake: {
      const bool gas = control.action == A::kAccelerate;
      const float half_width = gas ? 0.26f : 0.53f;
      const float half_height = gas ? 0.48f : 0.29f;
      draw->AddRect(pt(-half_width,-half_height),pt(half_width,half_height),
                    ink,r*0.09f,0,stroke);
      for (int row=0; row<(gas?3:2); ++row)
        for (int col=0; col<(gas?2:4); ++col)
          draw->AddCircleFilled(pt(-half_width*0.58f + col*(gas?0.30f:0.205f),
                                  -half_height*0.58f + row*(gas?0.27f:0.33f)),
                                r*0.052f,ink,8);
      return true;
    }
    case A::kHandbrake:
      draw->AddCircle(c,r*0.38f,ink,20,stroke);
      draw->AddLine(pt(-0.56f,-0.25f),pt(-0.56f,0.25f),ink,stroke);
      draw->AddLine(pt(0.56f,-0.25f),pt(0.56f,0.25f),ink,stroke);
      draw->AddLine(pt(0,-0.20f),pt(0,0.07f),ink,stroke);
      draw->AddCircleFilled(pt(0,0.22f),r*0.045f,ink,8);
      return true;
    case A::kHorn:
      draw->AddRectFilled(pt(-0.48f,-0.17f),pt(-0.12f,0.17f),ink,r*0.035f);
      draw->AddTriangleFilled(pt(-0.16f,0),pt(0.27f,-0.34f),pt(0.27f,0.34f),ink);
      draw->AddLine(pt(0.42f,-0.25f),pt(0.57f,-0.4f),ink,stroke);
      draw->AddLine(pt(0.42f,0.25f),pt(0.57f,0.4f),ink,stroke);
      return true;
    case A::kCameraCycle:
      draw->AddRect(pt(-0.50f,-0.30f),pt(0.20f,0.30f),ink,r*0.08f,0,stroke);
      draw->AddTriangleFilled(pt(0.20f,0),pt(0.55f,-0.26f),pt(0.55f,0.26f),ink);
      return true;
    case A::kAim:
    case A::kFreeAim:
      draw->AddCircle(c,r*0.34f,ink,20,stroke);
      draw->AddLine(pt(-0.53f,0),pt(-0.20f,0),ink,stroke);
      draw->AddLine(pt(0.20f,0),pt(0.53f,0),ink,stroke);
      draw->AddLine(pt(0,-0.53f),pt(0,-0.20f),ink,stroke);
      draw->AddLine(pt(0,0.20f),pt(0,0.53f),ink,stroke);
      return true;
    case A::kRunSprint:
    case A::kJumpClimb:
    case A::kCrouch: {
      const bool crouch = control.action == A::kCrouch;
      const bool jump = control.action == A::kJumpClimb;
      // Original vector pictograms, no external artwork required.
      draw->AddCircleFilled(pt(0.09f,-0.40f),r*0.115f,ink,12);
      draw->AddLine(pt(0.05f,-0.25f),pt(-0.13f,crouch?0.12f:0.04f),ink,stroke*1.35f);
      draw->AddLine(pt(0.02f,-0.19f),pt(jump?-0.32f:0.33f,jump?-0.43f:-0.05f),ink,stroke);
      draw->AddLine(pt(0.02f,-0.19f),pt(-0.30f,-0.08f),ink,stroke);
      draw->AddLine(pt(-0.13f,0.04f),pt(0.18f,crouch?0.17f:0.26f),ink,stroke*1.15f);
      draw->AddLine(pt(0.18f,crouch?0.17f:0.26f),pt(0.42f,crouch?0.35f:0.40f),ink,stroke);
      draw->AddLine(pt(-0.13f,0.04f),pt(-0.40f,jump?0.18f:0.39f),ink,stroke*1.15f);
      return true;
    }
    case A::kPhone:
      draw->AddRect(pt(-0.28f,-0.49f),pt(0.28f,0.49f),ink,r*0.10f,0,stroke);
      draw->AddLine(pt(-0.13f,-0.34f),pt(0.13f,-0.34f),ink,stroke);
      draw->AddCircleFilled(pt(0,0.32f),r*0.05f,ink,8);
      return true;
    case A::kContext:
      if (std::string_view(control.label.data()) == "ALT") return false;
      draw->AddRect(pt(-0.42f,-0.43f),pt(0.08f,0.43f),ink,r*0.025f,0,stroke);
      draw->AddLine(pt(-0.10f,0),pt(0.53f,0),ink,stroke);
      draw->AddLine(pt(0.53f,0),pt(0.30f,-0.23f),ink,stroke);
      draw->AddLine(pt(0.53f,0),pt(0.30f,0.23f),ink,stroke);
      return true;
    case A::kReload:
      draw->AddCircle(c,r*0.36f,ink,24,stroke);
      draw->AddTriangleFilled(pt(0.36f,-0.42f),pt(0.51f,-0.06f),pt(0.17f,-0.13f),ink);
      return true;
    case A::kCover:
      draw->AddRectFilled(pt(-0.43f,-0.44f),pt(-0.24f,0.44f),ink);
      draw->AddCircleFilled(pt(0.12f,-0.25f),r*0.13f,ink,12);
      draw->AddLine(pt(0.12f,-0.09f),pt(0.12f,0.35f),ink,stroke*1.5f);
      draw->AddLine(pt(0.12f,0.01f),pt(-0.19f,0.05f),ink,stroke);
      return true;
    case A::kRadioNext:
    case A::kRadioPrevious: {
      const float d=control.action==A::kRadioNext?1.0f:-1.0f;
      draw->AddTriangleFilled(pt(-0.38f*d,-0.28f),pt(0.19f*d,0),pt(-0.38f*d,0.28f),ink);
      draw->AddLine(pt(0.32f*d,-0.29f),pt(0.32f*d,0.29f),ink,stroke);
      return true;
    }
    default: return false;
  }
}

void DrawContextTouchLayer(ImDrawList* draw, ImFont* font, float font_size,
                             const ContextTouchLayout& layout, const ContextTouchOverlaySnapshot* input, float fade_alpha,
                             float logical_width, float logical_height,
                             ContextTouchIconResolver resolver, void* icon_context) {
  if (!draw || !font || !std::isfinite(font_size) || font_size <= 0.0f ||
      layout.mode == ContextTouchMode::kFrontend ||
      layout.mode == ContextTouchMode::kMap) return;
  const auto transform = BuildContextTouchOverlayTransform(layout.viewport,
                                                          logical_width, logical_height);
  if (!transform.valid) return;
  const float radius_scale = std::min(transform.scale_x, transform.scale_y);
  const float opacity = std::clamp(layout.opacity, 0.2f, 1.0f) *
                        std::clamp(fade_alpha, 0.0f, 1.0f);
  if (!std::isfinite(opacity) || opacity <= 0.0f) return;
  const auto color = [opacity](int r, int g, int b, float alpha) {
    return IM_COL32(r, g, b, static_cast<int>(std::clamp(alpha * opacity, 0.0f, 255.0f)));
  };
  const auto point = [&](float x, float y) {
    return ImVec2(transform.offset_x + x * transform.scale_x,
                  transform.offset_y + y * transform.scale_y);
  };
  for (size_t i = 0; i < layout.control_count; ++i) {
    const auto& control = layout.controls[i];
    if (!control.visible || control.native_hud || control.kind == ContextTouchControlKind::kLookSurface) continue;
    const ImVec2 center = control.kind == ContextTouchControlKind::kMovementStick && (input && input->movement_owned)
        ? point((input ? input->movement_origin_x : 0.0f), (input ? input->movement_origin_y : 0.0f))
        : point(control.center_x, control.center_y);
    const float radius = control.radius * radius_scale;
    if (!std::isfinite(radius) || radius <= 0.0f) continue;
    const bool active = (input ? input->active[i] : 0) != 0;
    if (control.kind == ContextTouchControlKind::kActivitySurface) {
      const auto lo = point(control.minimum_x, control.minimum_y);
      const auto hi = point(control.maximum_x, control.maximum_y);
      const float rounding = radius * 0.18f;
      draw->AddRectFilled(lo, hi, color(10, 10, 10, active ? 140.0f : 85.0f), rounding);
      draw->AddRect(lo, hi, color(255, 255, 255, active ? 225.0f : 105.0f), rounding);
      const float label_size = std::min(font_size, radius * 0.22f);
      const auto size = font->CalcTextSizeA(label_size, FLT_MAX, 0.0f, control.label.data());
      draw->AddText(font, label_size, ImVec2(center.x - size.x * 0.5f, lo.y + rounding),
                    color(255, 255, 255, 245.0f), control.label.data());
      using G = TouchActivityGesture;
      const auto gesture = control.activity_gesture;
      const bool circular = gesture == G::kCircleRight;
      const bool horizontal = gesture == G::kAlternatingHorizontal || gesture == G::kHorizontalLeft;
      const bool vertical = gesture == G::kStrokeRight || gesture == G::kAlternatingVertical;
      const float length = radius * 0.55f, tip = radius * 0.15f;
      if (circular) {
        draw->AddCircle(center, length, color(255,255,255,160.0f), 32, 2.0f);
        draw->AddTriangleFilled(ImVec2(center.x + length, center.y + tip),
            ImVec2(center.x + length - tip, center.y - tip),
            ImVec2(center.x + length + tip, center.y - tip), color(255,255,255,200.0f));
      } else if (horizontal || vertical) {
        const ImVec2 a(center.x - (horizontal ? length : 0.0f), center.y - (vertical ? length : 0.0f));
        const ImVec2 b(center.x + (horizontal ? length : 0.0f), center.y + (vertical ? length : 0.0f));
        draw->AddLine(a, b, color(255,255,255,150.0f), 2.0f);
        if (horizontal) {
          draw->AddTriangleFilled(a, ImVec2(a.x+tip,a.y-tip), ImVec2(a.x+tip,a.y+tip), color(255,255,255,190.0f));
          draw->AddTriangleFilled(b, ImVec2(b.x-tip,b.y-tip), ImVec2(b.x-tip,b.y+tip), color(255,255,255,190.0f));
        } else {
          draw->AddTriangleFilled(a, ImVec2(a.x-tip,a.y+tip), ImVec2(a.x+tip,a.y+tip), color(255,255,255,190.0f));
          draw->AddTriangleFilled(b, ImVec2(b.x-tip,b.y-tip), ImVec2(b.x+tip,b.y-tip), color(255,255,255,190.0f));
        }
      } else {
        draw->AddCircle(center, length, color(255,255,255,120.0f), 24, 1.0f);
        draw->AddCircleFilled(center, tip, color(255,255,255,180.0f), 16);
      }
      continue;
    }
    const bool stick = control.kind == ContextTouchControlKind::kMovementStick ||
                       control.kind == ContextTouchControlKind::kRightStick;
    const bool pedal = control.action == TouchAction::kAccelerate || control.action == TouchAction::kBrake;
    const auto fill = active ? color(225,225,225,165.0f) : color(8,12,16,100.0f);
    const auto outline = color(245,245,245,active ? 245.0f : 145.0f);
    if (pedal) {
      // Draw within the existing circular hit target, so the visual pedal
      // never advertises a region that cannot be pressed.
      const ImVec2 lo(center.x-radius*0.68f,center.y-radius*0.68f);
      const ImVec2 hi(center.x+radius*0.68f,center.y+radius*0.68f);
      draw->AddRectFilled(lo,hi,fill,radius*0.16f);
      draw->AddRect(lo,hi,outline,radius*0.16f,0,std::max(1.0f,radius*0.035f));
    } else {
      draw->AddCircleFilled(center,radius,fill,24);
      draw->AddCircle(center,radius,outline,24,std::max(1.0f,radius*0.035f));
      if (stick) draw->AddCircle(center,radius*0.72f,color(255,255,255,75.0f),24,1.0f);
    }
    if (control.kind == ContextTouchControlKind::kMovementStick || control.kind == ContextTouchControlKind::kRightStick) {
      const bool right = control.kind == ContextTouchControlKind::kRightStick;
      const float x = std::clamp(right ? (input ? input->right_x : 0.0f) : (input ? input->movement_x : 0.0f), -255.0f, 255.0f) / 255.0f;
      const float y = std::clamp(right ? (input ? input->right_y : 0.0f) : (input ? input->movement_y : 0.0f), -255.0f, 255.0f) / 255.0f;
      draw->AddCircleFilled(ImVec2(center.x + x * radius * 0.55f,
                                  center.y + y * radius * 0.55f),
                            radius * 0.34f, color(255, 255, 255, 155.0f), 24);
      // The thumbstick is already its own icon; keep the grip unobscured.
      if (control.action == TouchAction::kMove || control.action == TouchAction::kNativeRightStick) {
        const char* label = control.action == TouchAction::kNativeRightStick ? "LOOK" : control.label.data();
        const float size = std::min(font_size, radius * 0.27f);
        const ImVec2 extent = font->CalcTextSizeA(size, FLT_MAX, 0.0f, label);
        draw->AddText(font, size, ImVec2(center.x - extent.x * 0.5f,
            center.y + radius * 0.48f), color(255,255,255,230.0f), label);
        continue;
      }
    }
    if (DrawMobileAction(draw, control, center, radius, color(255,255,255,255.0f))) continue;
    ContextTouchIcon icon;
    bool has_icon = false;
    if (resolver && control.icon_id[0]) {
      has_icon = resolver(icon_context, control.icon_id.data(), &icon) && icon.texture &&
                 std::isfinite(icon.aspect) && icon.aspect > 0.0f;
    }
    if (has_icon) {
      const float bound = radius * 0.62f;
      const float half_width = icon.aspect >= 1.0f ? bound : bound * icon.aspect;
      const float half_height = icon.aspect >= 1.0f ? bound / icon.aspect : bound;
      draw->AddImage(icon.texture, ImVec2(center.x - half_width, center.y - half_height),
                     ImVec2(center.x + half_width, center.y + half_height), icon.uv_min,
                     icon.uv_max, color(255, 255, 255, 255.0f));
    } else if (control.label[0]) {
      const ImVec2 natural = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, control.label.data());
      const float fitted_size = natural.x > 0.0f
          ? std::min(font_size, font_size * radius * 1.55f / natural.x) : font_size;
      const ImVec2 size = font->CalcTextSizeA(fitted_size, FLT_MAX, 0.0f, control.label.data());
      draw->AddText(font, fitted_size, ImVec2(center.x - size.x * 0.5f, center.y - size.y * 0.5f),
                     color(255, 255, 255, 255.0f), control.label.data());
    }
  }
}

}  // namespace

void DrawContextTouchOverlay(ImDrawList* draw, ImFont* font, float font_size,
                             const ContextTouchOverlaySnapshot& snapshot,
                             float logical_width, float logical_height,
                             ContextTouchIconResolver resolver, void* icon_context) {
  if (!snapshot.visible) return;
  if (snapshot.outgoing_layout && snapshot.outgoing_alpha > 0.0f)
    DrawContextTouchLayer(draw, font, font_size, *snapshot.outgoing_layout, nullptr,
        snapshot.fade_alpha * snapshot.outgoing_alpha, logical_width, logical_height, resolver, icon_context);
  DrawContextTouchLayer(draw, font, font_size, snapshot.layout, &snapshot,
      snapshot.fade_alpha * snapshot.layout_alpha, logical_width, logical_height, resolver, icon_context);
}
}  // namespace gta4::input
