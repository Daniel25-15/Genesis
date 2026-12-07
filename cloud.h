#pragma once
#include "raylib.h"

class Cloud{
public:
    Vector3 position;
    Vector3 size;
    Color color;
    Vector3 rotationAxis;
    float rotation;
    int id;
    float Cooldown = 0.0f;
    static constexpr float CooldownDuration = 1.0f;
    Cloud(Vector3 pos, Vector3 s, int identifier, Color c, Vector3 ra, float r);
    BoundingBox GetBoundingBox() const;
    void Draw(Model& model);
};