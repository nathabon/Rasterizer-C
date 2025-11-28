#include <vector>
#include <cmath>
#include <raylib.h>
#include <scene.h>
#include <vectors.h>
#include <matrice.h>
#include <omp.h>



int main(void) { 
    float ratio = 1.;
    int width = 1000;
    int height = (int)((float)width / ratio);

    Scene scene(width, height);
    

    // --- Chargement du modèle ---
    // std::vector<Triangle> triangles = Scene::loadObj("assets/dragon_8k.obj", float3(0.f, 0.f, 0.f));
    MeshInfo m1("assets/car.obj");

    int n = m1.triangles.size();
    std::cout << "Triangles loaded: " << n << "\n";
    std::cout << "Mesh: " << m1.name << m1.triangles.size() << "\n";

    // --- Initialisation fenêtre ---
    InitWindow(width, height, "Software Rasterizer");
    SetTargetFPS(500);
    // std::unordered_map<std::string, MaterialM> materials = loadMtl 


    // m1.img = LoadImage("assets/Gun.png");        // ou LoadImageFromTexture si safe
    // m1.pixels = LoadImageColors(m1.img);
    // m1.texW = m1.img.width;
    // m1.texH = m1.img.height;
    // m1.hasTexture = (m1.pixels != nullptr);
    m1.hasTexture = false;


    // --- Allocation du buffer couleur pour Raylib ---
    std::vector<Color> colorBuffer(width * height);
    Image img = {
        .data = colorBuffer.data(),
        .width = width,
        .height = height,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };
    Texture2D tex = LoadTextureFromImage(img);

    // --- Variables caméra ---
    float3 camPos = float3(0.f, 0.f, -300.f);
    float3 rotation = float3(0.f, 0.f, 1.f);
    float speed = 1.f;
    bool depth = false;

    bool useBuff = false;

    scene.forceChanges();
    HideCursor();

    // --- Boucle principale ---
    while (!WindowShouldClose()) {

        // --- Contrôles clavier ---
        if (IsKeyDown(KEY_W)) camPos += scene.forward * speed; // avant
        if (IsKeyDown(KEY_S)) camPos -= scene.forward * speed; // arrière
        if (IsKeyDown(KEY_A)) camPos -= scene.right * speed; // gauche
        if (IsKeyDown(KEY_D)) camPos += scene.right * speed; // droite
        if (IsKeyDown(KEY_E)) camPos += speed * scene.up; // haut
        if (IsKeyDown(KEY_LEFT_SHIFT)) camPos -= speed * scene.up; // bas
        if (IsKeyPressed(KEY_DOWN)) scene.transform.scale = scene.transform.scale / 2;
        if (IsKeyPressed(KEY_UP)) scene.transform.scale = scene.transform.scale * 2;
        // if (IsKeyDown(KEY_LEFT))  rotation.y -= 0.01;
        // if (IsKeyDown(KEY_RIGHT))  rotation.y += 0.01;
        if (IsKeyPressed(KEY_L)) depth = !depth;
        if(IsKeyPressed(KEY_T)) useBuff = !useBuff;

        Vector2 d = GetMouseDelta();
        rotation.y -= d.x / (float)width;
        rotation.x -= d.y / (float)height;
        SetMousePosition(width / 2, height / 2);


        scene.setPos(camPos);
        scene.setRotation(rotation);
        scene.updateMatrix();

        // --- Rendu logiciel ---
        scene.resetBuffer();
        // scene.renderAll(triangles);
        scene.renderMesh(m1, useBuff);


        // --- Conversion vers format Raylib ---
        if (depth) {
            for (int i = 0; i < width * height; i++) {
                float c = scene.depthBuffer[i];
                colorBuffer[i] = { 
                    (unsigned char)(255 - std::clamp((int)c, 0, 255)),
                    (unsigned char)(255 - std::clamp((int)c, 0, 255)),
                    (unsigned char)(255 - std::clamp((int)c, 0, 255)),
                    255
                };
            }
        } else {
            for (int i = 0; i < width * height; i++) {
                Color3 c = scene.imageBuffer[i];
                colorBuffer[i] = { 
                    (unsigned char)std::clamp(c.r, 0, 255),
                    (unsigned char)std::clamp(c.g, 0, 255),
                    (unsigned char)std::clamp(c.b, 0, 255),
                    255
                };
            }
        }
        

        UpdateTexture(tex, colorBuffer.data());

        BeginDrawing();
            ClearBackground(BLACK);
            DrawTexture(tex, 0, 0, WHITE);
            DrawText(TextFormat("Use buffer: %s", useBuff ? "True" : "False"), 10, 30, 20, WHITE);
            DrawFPS(10, 10);
        EndDrawing();
    }

    // --- Libération ---
    UnloadTexture(tex);
    CloseWindow();

    return 0;
}