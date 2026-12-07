#include "chunk.h"
#include <iostream>
#include <cmath>

chunk::chunk(Vector3 pos, float size, int r, int c, int ra, const char* heightmapPath) {
    originPosition = pos;
    blockSize = size;
    row = r;
    column = c;
    rotationAngle = ra;
    this->heightmapPath = (heightmapPath != nullptr) ? heightmapPath : "";
    Generate();
}
void chunk::Generate() {
    Unload();
    blocks.clear();
    if (row <= 0 || column <= 0 || blockSize <= 0.0f) {return;}
    if (heightmapPath.empty()) {return;}

    Image heightmap = LoadImage(heightmapPath.c_str());
    if (heightmap.data == nullptr) {std::cerr << "Failed to load heightmap: " << heightmapPath << std::endl; return;}
    // if (rotationAngle != 0) {ImageRotate(&heightmap, rotationAngle);}
    float maxTerrainHeight = 5.0f;
    Vector3 terrainSize = {(float)(column * blockSize), maxTerrainHeight, (float)(row * blockSize)};
    heightValues.resize(row * column);
    for (int rIndex = 0; rIndex < row; rIndex++) {
        for (int cIndex = 0; cIndex < column; cIndex++) {
            int imgX = (column > 1) ? static_cast<int>((static_cast<float>(cIndex) / (column - 1)) * (heightmap.width - 1)) : 0;
            int imgY = (row > 1) ? static_cast<int>((static_cast<float>(rIndex) / (row - 1)) * (heightmap.height - 1)) : 0;
            Color pixelColor = GetImageColor(heightmap, imgX, imgY);
            float normalizedHeight = pixelColor.r / 255.0f;
            heightValues[rIndex * column + cIndex] = normalizedHeight * maxTerrainHeight;
        }
    }

    terrainMesh = GenMeshHeightmap(heightmap, terrainSize);
    UnloadImage(heightmap);
    UploadMesh(&terrainMesh, false);
    terrainModel = LoadModelFromMesh(terrainMesh);
}
float chunk::GetHeightAt(float worldX, float worldZ) const {
    float localX = worldX - originPosition.x;
    float localZ = worldZ - originPosition.z;

    if (rotationAngle != 0) {
        float rad = rotationAngle * DEG2RAD;
        float cosA = cosf(rad);
        float sinA = sinf(rad);
        float rx = localX * cosA - localZ * sinA;
        float rz = localX * sinA + localZ * cosA;
        localX = rx;
        localZ = rz;
    }

    float totalWidth = column * blockSize;
    float totalDepth = row * blockSize;

    float gridX = localX + (totalWidth / 2.0f);
    float gridZ = localZ + (totalDepth / 2.0f);

    if (gridX < 0.0f || gridX > totalWidth || gridZ < 0.0f || gridZ > totalDepth) {
        return -9999.0f;
    }
    // float cFloat = gridX / blockSize;
    // float rFloat = gridZ / blockSize;

    // float cFloat, rFloat;
    // if (rotationAngle == -90 || rotationAngle == 270) {
    //     cFloat = gridZ / blockSize;
    //     rFloat = (totalWidth - gridX) / blockSize;
    // } else if (rotationAngle == 90 || rotationAngle == -270) {
    //     cFloat = (totalDepth - gridZ) / blockSize;
    //     rFloat = gridX / blockSize;
    // } else {
    //     cFloat = gridX / blockSize;
    //     rFloat = gridZ / blockSize;
    // }

    float cFloat = gridX / blockSize;
    float rFloat = gridZ / blockSize;

    // if (abs(rotationAngle) == 90 || abs(rotationAngle) == 270) {
    //     float temp = cFloat;
    //     cFloat = rFloat;
    //     rFloat = temp;
    // }

    int c0 = static_cast<int>(floorf(cFloat));
    int r0 = static_cast<int>(floorf(rFloat));
    int c1 = c0 + 1;
    int r1 = r0 + 1;

    if (c0 < 0 || c1 >= column || r0 < 0 || r1 >= row) {
        return originPosition.y;
    }

    float tx = cFloat - c0;
    float tz = rFloat - r0;

    float h00 = heightValues[r0 * column + c0];
    float h10 = heightValues[r0 * column + c1];
    float h01 = heightValues[r1 * column + c0];
    float h11 = heightValues[r1 * column + c1];

    float h0 = h00 * (1.0f - tx) + h10 * tx;
    float h1 = h01 * (1.0f - tx) + h11 * tx;

    return originPosition.y + (h0 * (1.0f - tz) + h1 * tz);
}
void chunk::GenerateMesh() {

}
void chunk::Draw(Model& cubeModel, Model& metalModel, Model& metalGrate, Model& wallModel, Model& windowModel, Model& slopeModel) {
    if (terrainModel.meshCount > 0 && terrainModel.materialCount > 0) {
        terrainModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = blockTextures[0];
        Vector3 displayPosition = originPosition;
        displayPosition.y -= 0.1f;
        displayPosition.z -= (row * blockSize) / 2.0f;
        displayPosition.x -= (column * blockSize) / 2.0f;
        DrawModelEx(terrainModel, displayPosition, (Vector3){0.0f, 1.0f, 0.0f}, (float)rotationAngle, (Vector3){1.0f, 1.0f, 1.0f}, WHITE);
        if (debugMesh) {DrawModelWires(terrainModel, displayPosition, blockSize, BLACK);}
        // DrawModel(terrainModel, originPosition, blockSize, WHITE);
    }
    for (Block& block : blocks) {
        if (block.id != 0) {
            block.Draw(cubeModel, metalModel, metalGrate, wallModel, windowModel, slopeModel);
        }
    }
}
void chunk::Unload() {
    if (terrainModel.meshes != nullptr) {
        UnloadModel(terrainModel);
    }
    terrainModel = { 0 };
    terrainMesh = { 0 };
}