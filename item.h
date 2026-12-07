#pragma once
#include "raylib.h"

class Item{
public:
    Vector3 position;
    float size;
    Color color;
    Model model;
    int magazine;
    int id;
    Item() = default;
    Item(Vector3 pos, float s, Color c, Model mo, int m, int identifier) {
        position = pos;
        size = s;
        color = c;
        model = mo;
        magazine = m;
        id = identifier;
    };
    void Draw(Vector3 rotationAxis, float rotationAngle) {
        DrawModelEx(model, position, rotationAxis, rotationAngle, (Vector3) {size, size, size}, color);
    };
};