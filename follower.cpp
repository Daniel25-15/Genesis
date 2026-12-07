#include "follower.h"
#include "raymath.h"
#include <algorithm>

Follower::Follower(Vector3 pos, Vector3 s, int h) {
    position = pos;
    size = s;
    healthAmount = h;
}
BoundingBox Follower::GetBoundingBox() const {
    return {
        { position.x - (size.x / 2), position.y - (size.y / 2), position.z - (size.z / 2) },
        { position.x + (size.x / 2), position.y + (size.y / 2), position.z + (size.z / 2) }
    };
}
void Follower::Move(Vector3 deltaHorizontal, const std::vector<BoundingBox>& blocks, const std::vector<chunk>& worldChunks) {
    position.x += deltaHorizontal.x * speed * GetFrameTime();
    BoundingBox followerBox = GetBoundingBox();
    for (const auto& block : blocks) {
        if (CheckCollisionBoxes(followerBox, block)) {
            if (deltaHorizontal.x > 0.0f) {
                position.x = block.min.x - (size.x / 2.0f) - 0.001f;
            } else {
                position.x = block.max.x + (size.x / 2.0f) + 0.001f;
            }
            break;
        }
    }
    position.z += deltaHorizontal.z * speed * GetFrameTime();
    followerBox = GetBoundingBox();
    for (const auto& block : blocks) {
        if(CheckCollisionBoxes(followerBox, block)) {
            if (deltaHorizontal.z > 0.0f) {
                position.z = block.min.z - (size.z / 2.0f) - 0.001f;
            } else {
                position.z = block.max.z + (size.z / 2.0f) + 0.001f;
            }
            break;
        }
    }
        float gravity = 25.0f;
    float groundHeight = 0.0f;
    bool isOnTerrain = false;
    float bestMargin = -1.0f;

    // isOnGround = false;

    for (const auto& chunk : worldChunks) {

        float h = chunk.GetHeightAt(position.x, position.z);
        if (h != -9999.0f) {
            groundHeight = h;
            isOnTerrain = true;
            break;
        }
    }
    velocityY -= gravity * GetFrameTime();
    position.y += velocityY * GetFrameTime();


    float playerFeetY = position.y - (size.y / 2.0f);
    if (isOnTerrain && playerFeetY <= groundHeight + 0.1f && velocityY <= 0.0f) {
        position.y = groundHeight + (size.y / 2.0f);
        velocityY = 0.0f;
        isOnGround = true;
    } else {
        isOnGround = false;
    }

}
void Follower::DrawHealthBar(Camera3D camera, int maxHealth) const {
    if (healthAmount <= 0 || maxHealth <= 0) return;
    float topY = std::max(position.y + (size.y * 0.5f), position.y + 1.2f);
    Vector3 worldAnchor = {
        position.x,
        topY + 0.5f,
        position.z
    };
    Vector3 toAnchor = Vector3Subtract(worldAnchor, camera.position);
    Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    if (Vector3DotProduct(toAnchor, forward) <= 0.0f) return;
    Vector2 screenPos = GetWorldToScreen(worldAnchor, camera);
    float rawRatio = static_cast<float>(healthAmount) / static_cast<float>(maxHealth);
    float ratio = std::max(0.0f, std::min(1.0f, rawRatio));
    int barWidth = 64;
    int barHeight = 8;
    int x = static_cast<int>(screenPos.x) - barWidth / 2;
    int y = static_cast<int>(screenPos.y) - barHeight / 2;
    DrawRectangle(x, y, barWidth, barHeight, Color{20, 20, 20, 210});
    DrawRectangle(x, y, static_cast<int>(barWidth * ratio), barHeight, RED);
    DrawRectangleLines(x, y, barWidth, barHeight, RAYWHITE);
}
void Follower::Draw(Model& model, Vector3 playerPosition) {
    float deltaX = playerPosition.x - position.x;
    float deltaZ = playerPosition.z - position.z;
    float angle = atan2f(deltaX, deltaZ) * (180.0f / PI);
    // float angle = 0.0f;
    // angle -= 90.0f;
    float yOffset = 1.2f;
    Vector3 drawPosition = {position.x, position.y + yOffset, position.z};
    DrawModelEx(model, drawPosition, (Vector3) { 0.0f, 1.0f, 0.0f }, angle, (Vector3) { 0.2f, 0.2f, 0.2f }, WHITE);
    DrawCubeWires(position, size.x, size.y, size.z, outlineColor);

}