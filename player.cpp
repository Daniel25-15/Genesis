#include "player.h"

Player::Player(Vector3 pos, Vector3 s, Color c) {
    position = pos;
    size = s;
    color = c;
}
BoundingBox Player::GetBoundingBox() const {
    return {
        { position.x - (size.x / 2), position.y - (size.y / 2), position.z - (size.z / 2) },
        { position.x + (size.x / 2), position.y + (size.y / 2), position.z + (size.z / 2) }
    };
}
void Player::Move(Vector3 deltaHorizontal, const std::vector<BoundingBox>& colliders, const std::vector<Block>& blocks, const std::vector<chunk>& worldChunks) {
    position.x += deltaHorizontal.x * speed * GetFrameTime();
    BoundingBox playerBox = GetBoundingBox();
    for (const auto& block : colliders) {
        if (CheckCollisionBoxes(playerBox, block)) {
            if (deltaHorizontal.x > 0.0f) {
                position.x = block.min.x - (size.x / 2.0f) - 0.001f;
            } else {
                position.x = block.max.x + (size.x / 2.0f) + 0.001f;
            }
            break;
        }
    }
    position.z += deltaHorizontal.z * speed * GetFrameTime();
    playerBox = GetBoundingBox();
    for (const auto& block : colliders) {
        if (CheckCollisionBoxes(playerBox, block)) {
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
        // float localX = position.x - chunk.originPosition.x;
        // float localZ = position.z - chunk.originPosition.z;

        // if (chunk.rotationAngle != 0) {
        //     float rad = -chunk.rotationAngle * DEG2RAD;
        //     float cosA = cosf(rad);
        //     float sinA = sinf(rad);
        //     float rx = localX * cosA - localZ * sinA;
        //     float rz = localX * sinA + localZ * cosA;
        //     localX = rx;
        //     localZ = rz;
        // }

        // float totalWidth = chunk.column * chunk.blockSize;
        // float totalDepth = chunk.row * chunk.blockSize;

        // float gridX = localX + (totalWidth / 2.0f);
        // float gridZ = localZ + (totalDepth / 2.0f);

        // if (gridX >= 0.0f && gridX <= totalWidth && gridZ >= 0.0f && gridZ <= totalDepth) {
        //     float marginX = fminf(gridX, totalWidth - gridX);
        //     float marginZ = fminf(gridZ, totalDepth - gridZ);
        //     float margin = fminf(marginX, marginZ);
        //     if (margin > bestMargin) {
        //         bestMargin = margin;
        //         groundHeight = chunk.GetHeightAt(position.x, position.z);
        //         isOnTerrain = true;
        //     }
        // }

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

    // for (const auto& block : colliders) {
    //     BoundingBox playerBox = GetBoundingBox();
    //     if (CheckCollisionBoxes(playerBox, block)) {
    //         if (velocityY <= 0.0f) {
    //             // float playerBottom = 
    //             float playerBottom = playerBox.min.y;
    //             if (playerBottom <= block.max.y && (playerBottom - velocityY * GetFrameTime()) >= block.max.y - 0.5f) {
    //                 // bool xBounds = (position.x + (size.x / 2.0f) > block.min.x) && (position.x - (size.x / 2.0f) < block.max.x);
    //                 // bool zBounds = (position.z + (size.z / 2.0f) > block.min.z) && (position.z - (size.x / 2.0f) < block.max.z);

    //                 // if (xBounds && zBounds) {
    //                 position.y = block.max.y + (size.y / 2) + 0.001f;
    //                 velocityY = 0.0f;
    //                 isOnGround = true;
    //                 break;
    //             }
    //         }
    //         else if (velocityY > 0.0f) {
    //             position.y = block.min.y - (size.y / 2.0f);
    //             velocityY = 0.0f;
    //             break;
    //         }
    //         playerBox = GetBoundingBox();
    //     }
    //     // break;
    // }
    // for (const auto& block : blocks) {
    //     if (block.id == 6) {
    //         float minX = block.position.x;
    //         float maxX = block.position.x + block.size;
    //         float minZ = block.position.z;
    //         float maxZ = block.position.z + block.size;

    //         if (position.x >= minX && position.x <= maxX && position.z >= minZ && position.z <= maxZ) {
    //             float t = (position.x - minX) / block.size;
    //             float rampHeight = block.position.y + (t * block.size);
    //             float playerFeetY = position.y - (size.y / 2.0f);

    //             if (playerFeetY <= rampHeight + 0.3f && velocityY <= 0.0f) {
    //                 position.y = rampHeight + (size.y / 2.0f);
    //                 velocityY = 0.0f;
    //                 isOnGround = true;
    //                 break;
    //             }
    //         }
    //     }
    // }
}
void Player::Draw(Model& model) {
    // DrawCube(position, size.x, size.y, size.z, color);
    Vector3 drawPosition = position;
    drawPosition.y -= 1.0f;
    DrawModel(model, drawPosition, 0.1f, WHITE);
}
void Player::Wireframe() {
    DrawCubeWires(position, size.x, size.y, size.z, BLACK);
}
void Player::Death() {
    position = playerSpawnPosition;
    healthBarAmount = 10;
}