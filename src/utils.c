#include "../includes/utils.h"
#include <stdio.h>

void DrawCenteredText(const char *text, Rectangle bounds, int fontSize,
                      Color color) {
  int textWidth = MeasureText(text, fontSize);
  int textX = (int)(bounds.x + (bounds.width - textWidth) / 2.0f);
  int textY = (int)(bounds.y + (bounds.height - fontSize) / 2.0f);

  DrawText(text, textX, textY, fontSize, color);
}

void PrintPosition(Vector2 pos, const char *type) {
  printf("[%s] x: %f\ty: %f\n", type, pos.x, pos.y);
}
