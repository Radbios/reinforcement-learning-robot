#ifndef UTILS_H
#define UTILS_H

#include "raylib.h"

void DrawCenteredText(const char *text, Rectangle bounds, int fontSize,
                      Color color);

void PrintPosition(Vector2 pos, const char *type);

#endif
