#pragma once
#include "raylib.h"
#include <vector>
#include "block.h"
#include "chunk.h"
#include "item.h"

class Player {
public:
    Vector3 position;
    Vector3 size;
    Color color;
    float velocityY = 0.0f;
    bool isOnGround = false;
    Item currentItem;
    int currentItemId = 0;
    int currentWeaponAmmo;
    bool hasItem = false;
    float speed = 2.0;
    int currentAmmoAmount = 15;
    inline static Vector3 playerSpawnPosition = { 0.0f, 16.5f, 0.0f };
    float slidingCooldown = 0.0f;
    static constexpr float slidingCooldownDuration = 1.0f;
    int healthBarAmount = 10;
    Player(Vector3 pos, Vector3 s, Color c);
    BoundingBox GetBoundingBox() const;
    void Move (Vector3 deltaHorizontal, const std::vector<BoundingBox>& colliders, const std::vector<Block>& blocks, const std::vector<chunk>& worldChunks);
    void Draw(Model& model);
    void Wireframe();
    void Death();
};