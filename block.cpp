#include "block.h"
#include "rlgl.h"

Block::Block(Vector3 pos, float s, int identifier, Color c) {
    position = pos;
    size = s;
    id = identifier;
    color = c;
}
BoundingBox Block::GetBoundingBox() const {
    if (id == 2) {
        return {
            { position.x - (size / 2), position.y - (size / 1), position.z - (size / 2) },
            { position.x + (size / 2), position.y + (size / 1), position.z + (size / 2) }
        };
    } else if (id == 6) {
        return {
            {position.x - (size / 2), position.y - (size / 2), position.z - (size / 2)},
            {position.x + (size / 2), position.y, position.z + (size / 2)}
        };
    } else
    {
        return {
            { position.x - (size / 2), position.y - (size / 2), position.z - (size / 2) },
            { position.x + (size / 2), position.y + (size / 2), position.z + (size / 2) }
        };
    }
    
}
Model Block::GenMeshSlope(float width, float height, float length) {
    Mesh mesh = { 0 };
    mesh.vertexCount = 24;
    mesh.triangleCount = 8;
    mesh.vertices = (float *)MemAlloc(mesh.vertexCount * 3 * sizeof(float));
    mesh.normals = (float *)MemAlloc(mesh.vertexCount * 3 * sizeof(float));
    mesh.texcoords = (float *)MemAlloc(mesh.vertexCount * 2 * sizeof(float));

    float l = length;
    float h = height;
    float w = width;

    float ox = -l / 2.0f;
    float oy = -h / 2.0f;
    float oz = -w / 2.0f;

    float verts[] = {
        ox + 0.0f, oy + 0.0f, oz + 0.0f, ox + l, oy + 0.0f, oz + 0.0f, ox + l, oy + 0.0f, oz + w,
        ox + 0.0f, oy + 0.0f, oz + 0.0f, ox + l, oy + 0.0f, oz + w, ox + 0.0f, oy + 0.0f, oz + w,

        ox + 0.0f, oy + 0.0f, oz + 0.0f, ox + 0.0f, oy + h, oz + 0.0f, ox + 0.0f, oy + h, oz + w,
        ox + 0.0f, oy + 0.0f, oz + 0.0f, ox + 0.0f, oy + h, oz + w, ox + 0.0f, oy + 0.0f, oz + w,
        
        ox + 0.0f, oy + h, oz + 0.0f, ox + l, oy + 0.0f, oz + 0.0f, ox + l, oy + 0.0f, oz + w,
        ox + 0.0f, oy + h, oz + 0.0f, ox + l, oy + 0.0f, oz + w, ox + 0.0f, oy + h, oz + w,

        ox + 0.0f, oy + 0.0f, oz + 0.0f, ox + 0.0f, oy + h, oz + 0.0f, ox + l, oy + 0.0f, oz + 0.0f,

        ox + 0.0f, oy + 0.0f, oz + w, ox + l, oy + 0.0f, oz + w, ox + 0.0f, oy + h, oz + w
    };
    for (int i = 0; i < mesh.vertexCount * 3; i++) {
        mesh.vertices[i] = verts[i];
        mesh.normals[i] = 0.0f;
    }
    for (int i = 0; i < mesh.vertexCount * 2; i++) {
        mesh.texcoords[i] = 0.0f;
    }
    UploadMesh(&mesh, false);
    return LoadModelFromMesh(mesh);
}
void Block::Draw(Model& model, Model& metalModel, Model& metalGrate, Model& wallModel, Model& windowModel, Model& slopeModel) {
        // Texture2D blockTexture = LoadTexture("assets/grass.png");
        // Texture2D stoneTexture = LoadTexture("assets/blocks.png");
        // model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = stoneTexture;

        Vector3 cubePos = { position.x, position.y, position.z};
        // DrawCubeTexture(texture, cubePos, size, size, size, color);
        // if (texture.id > 0) {
        //     model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texture;
        //     DrawModel(model, cubePos, size, WHITE);
        // } 
        // else {
        //     DrawCube(cubePos, size, size, size, color);
        // }
        // DrawCube(cubePos, size, size, size, color);
        if (id == 2) {
            DrawModel(metalModel, position, 0.175f, WHITE);
            // DrawCubeWires(cubePos, size, size, size, BLACK);
        } else if (id == 3) {
            DrawModel(metalGrate, position, 0.175f, { 0, 0, 0, 0});
            DrawCubeWires(position, size, size, size, BLACK);
        } else if (id == 4) {
            wallModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = WHITE;
            DrawModel(wallModel, position, 0.175f, BROWN);
        } else if (id == 5) {
            DrawModel(windowModel, position, 0.175f, WHITE);
        } else if (id == 6) {
            rlDisableBackfaceCulling();
            DrawModelEx(slopeModel, position, (Vector3) { 0.0f, 1.0f, 0.0f }, 180.0f, (Vector3) { 1.0f, 1.0f, 1.0f }, WHITE);
            rlEnableBackfaceCulling();
        }
        else {
            // if (blockTextures[id].id > 0) {
            model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = blockTextures[id];
            // }
            DrawModel(model, cubePos, size, WHITE);
            // DrawCubeWires(cubePos, size, size, size, BLACK);
        }
        // if (id != 2) {DrawCubeWires(cubePos, size, size, size, BLACK);}
    
}