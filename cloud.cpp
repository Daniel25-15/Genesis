#include "cloud.h"

Cloud::Cloud(Vector3 pos, Vector3 s, int identifier, Color c, Vector3 ra, float r) {
    position = pos;
    size = s;
    id = identifier,
    color = c;
    rotationAxis = ra;
    rotation = r;
}

BoundingBox Cloud::GetBoundingBox() const {
    return {
        { position.x - (size.x / 2), position.y - (size.y / 1), position.z - (size.z / 2) },
        { position.x + (size.x / 2), position.y + (size.y / 1), position.z + (size.z / 2) }
    };
}

void Cloud::Draw(Model& model) {
    DrawModelEx(model, position, rotationAxis, rotation, size, color);
    // DrawCubeWires(position, size.x, size.y, size.z, BLACK);
}