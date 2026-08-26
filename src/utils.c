#include "../includes/utils.h"

void DrawCenteredText(const char *text, Rectangle bounds, int fontSize,
                      Color color) {
  int textWidth = MeasureText(text, fontSize);
  int textX = (int)(bounds.x + (bounds.width - textWidth) / 2.0f);
  int textY = (int)(bounds.y + (bounds.height - fontSize) / 2.0f);

  DrawText(text, textX, textY, fontSize, color);
}
